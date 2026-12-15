#include "robot/aivision.hpp"
#include "globals.hpp"
#include "robot/elevator.hpp"
#include "robot/drivetrain.hpp"
#include <algorithm>
#include <cmath>
#include "mvlib/api.hpp"

AiVision::AiVision(Elevator& elevator, Drivetrain& drivetrain) : m_elevator(elevator), drive(drivetrain) {
    ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
    ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
}

void AiVision::stop_drive() {
    leftMotors.brake();
    rightMotors.brake();
}

bool AiVision::read_tag(double& center_x, double& width) {
    const auto objects = ai_vision::aivision.get_all_objects();
    int best_id = -1;
    width = 0.0;
    for (const auto& object : objects) {
        if (!pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
            continue;
        }
        //keep selected ID instead of detecting another one and replacing that ID
        if (selected_tag_id >= 0 && object.id != selected_tag_id) {
            continue;
        }
        const auto& tag = object.object.tag;
        const double x0 = tag.x0;
        const double x1 = tag.x1;
        const double x2 = tag.x2;
        const double x3 = tag.x3;
        const double left = std::min({x0, x1, x2, x3});
        const double right = std::max({x0, x1, x2, x3});
        const double candidate_width = right - left;
        if (candidate_width < 5.0 || left <= 0.0 || right >= 319.0) {
            continue;
        }
        //prefer the widest visible tag since it is generally closer
        if (candidate_width > width) {
            width = candidate_width;
            center_x = (x0 + x1 + x2 + x3) / 4.0;
            best_id = object.id;
        }
    }

    if (best_id == -1) {
        return false;
    }
    selected_tag_id = best_id;
    /*
    logs the detected AprilTag ID, horizontal centre in pixels (160 = centred),
    current tag width in pixels (larger generally means closer), and the
    configured stopping width. Prints on each successful tag read.
    */
    mvlib::Logger::getInstance().info("AprilTag ID: %d | X: %.1f px | Width: %.1f px | Stop width: %.1f px", selected_tag_id, center_x, width, scoring_width);
    return true;
}

void AiVision::release_alignment() {
    selected_tag_id = -1;
    phase = Phase::waiting;
}

void AiVision::abort_alignment() {
    phase = Phase::stopped;
    stop_drive();
    m_elevator.elevator_control(false, false);
    elevator.brake();
}

double AiVision::calculate_turn(double error) {
    //turning toward goal logic
    double turn = 0.0;

    if (std::abs(error) > TURN_TOLERANCE) 
    {
        //turn harder where error is larger
        turn = TURN_KP * error;

        //limit turn power
        turn = std::max(-MAX_TURN, std::min(MAX_TURN, turn));

        //minimum turning power to overcome friction
        if (std::abs(turn) < MIN_TURN) 
        {
            if (turn > 0) 
            {
                turn = MIN_TURN;
            } 
            else 
            {
                turn = -MIN_TURN;
            }
        }
    }

    return turn;
}

int AiVision::calculate_forward(double error, double width) {
    //forward is automatic while A is held
    int forward = std::min(MAX_FORWARD, AUTO_FORWARD);

    //make automatic approach slow down as goal is closer
    const double remaining = (scoring_width - width) / scoring_width;
    const int approach_limit = std::max(MIN_FORWARD, remaining * APPROACH_KP);
    forward = std::min(forward, approach_limit);

    //turn first when badly misaligned, and never command forward past the stop width
    if (std::abs(error) > MAX_DRIVE_ERROR || width >= scoring_width) 
    {
        forward = 0;
    }

    return forward;
}

void AiVision::back_up(double width) {
    //back straight; hold the elevator from raising until there is clearance to raise it
    if (width > BACKUP_CLEAR_WIDTH) 
    {
        chassis.tank(-BACKUP_POWER, -BACKUP_POWER, true);
    } 
    else 
    {
        stop_drive();
        phase = Phase::approaching;
    }
}

void AiVision::scoring_drive() {
    if (phase == Phase::stopped) 
    {
        stop_drive();
        elevator.brake();
        return;
    }
    double center_x = 0.0;
    double width = 0.0;
    //usable tag is required throughout automatic motion not just beginning
    if (!read_tag(center_x, width)) 
    {
        if (phase == Phase::waiting) 
        {
            stop_drive();
            m_elevator.elevator_control(false, false);
            elevator.brake();
        } 
        else 
        {
            abort_alignment();
        }
        return;
    }

    //prevent automatic movement if scoring values haven't been set
    // if (scoring_width <= 0 || ELEVATOR_SCORING_POSITION <= ELEVATOR_TOLERANCE) 
    // {
    //     abort_alignment();
    //     return;
    // }

    //steering comes from the camera
    const double error = center_x - CAMERA_CENTER_X;
    const double elevator_position = m_elevator.get_elevator_position();

    if (!std::isfinite(elevator_position) || elevator_position == PROS_ERR) 
    {
        abort_alignment();
        return;
    }

    const bool elevator_ready = elevator_position >= ELEVATOR_SCORING_POSITION - ELEVATOR_TOLERANCE;

    if (phase == Phase::waiting) 
    {
        if (width < AUTO_START_WIDTH) 
        {
            stop_drive();
            m_elevator.elevator_control(false, false);
            elevator.brake();
            return;
        }

        //too close to lift or turn comfortably: create clearance first
        if (width > MIN_WIDTH 
            || (width >= ELEVATOR_READY_WIDTH 
            && (!elevator_ready || std::abs(error) > TURN_TOLERANCE))) 
        {
            phase = Phase::backing_up;
        }
        else 
        {
            phase = Phase::approaching;
        }
    }

    if (phase == Phase::backing_up) 
    {
        m_elevator.elevator_control(false, false);
        elevator.brake();
        back_up(width);
        return;
    }

    //after clearance the elevator raises concurrently with the approach
    m_elevator.elevator_control(!elevator_ready, false);
    if (elevator_ready) 
    {
        elevator.brake();
    }

    //this means the bot is close enough to the goal
    if (width >= scoring_width && elevator_ready && std::abs(error) <= TURN_TOLERANCE) 
    {
        phase = Phase::stopped;
        stop_drive();
        return;
    }

    //if the lift is still low near the goal, this if statement stops the drive but keeps raising elevator
    if (width >= ELEVATOR_READY_WIDTH && !elevator_ready) 
    {
        stop_drive();
        return;
    }
    double turn = calculate_turn(error);
    int forward = calculate_forward(error, width);
    chassis.arcade(forward, TURN_DIRECTION * turn, true); //turn toward the goal
}

void AiVision::auto_align_control(bool a_pressed){
    if (a_pressed) 
    {
        //vision control steering and stopping within the distance of scoring, now automatic
        scoring_drive();
    } 
    else 
    {
        //release A = release stop latch and you can drive normally
        release_alignment();
        drive.run(0);
        m_elevator.elevator_control(controller.get_digital(DIGITAL_UP), controller.get_digital(DIGITAL_DOWN));
    }
}