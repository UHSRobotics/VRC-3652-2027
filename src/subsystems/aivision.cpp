#include "robot/aivision.hpp"
#include "globals.hpp"
#include "robot/elevator.hpp"
#include <algorithm>
#include <cmath>
#include "mvlib/api.hpp"

AiVision::AiVision(Elevator& elevator) : m_elevator(elevator), phase(waiting) {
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
        //keep selected ID instead of detecting another one and replacing that ID
        if (!pros::AIVision::is_type(object, pros::AivisionDetectType::tag)
            || (selected_tag_id >= 0 && object.id != selected_tag_id))
            continue;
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
    if (m_elevator.get_control_mode() == Elevator::vision)
        m_elevator.set_control_mode(Elevator::driver);
    selected_tag_id = -1;
    phase = waiting;
    approach_started = 0;
}
void AiVision::abort_alignment() {
    phase = stopped;
    stop_drive();
    double height = m_elevator.get_elevator_height();
    if (std::isfinite(height))
        m_elevator.set_setpoint(height);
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
        forward = 0;

    return forward;
}

void AiVision::back_up(double width) {
    //back straight; hold the elevator from raising until there is clearance to raise it
    if (width > BACKUP_CLEAR_WIDTH)
        chassis.tank(BACKUP_POWER, BACKUP_POWER, true);
    else
    {
        stop_drive();
        phase = approaching;
    }
}

void AiVision::scoring_drive() {
    if (phase == stopped)
    {
        stop_drive();
        return;
    }
    double center_x = 0.0;
    double width = 0.0;

    //usable tag is required throughout automatic motion not just beginning
    if (!read_tag(center_x, width))
    {
        if (phase == waiting)
            stop_drive();
        else
            abort_alignment();

        return;
    }

    //prevent automatic movement if scoring values haven't been set
    if (scoring_width <= 0 || ELEVATOR_SCORING_HEIGHT <= ELEVATOR_TOLERANCE)
    {
        abort_alignment();
        return;
    }

    //steering comes from the camera
    const double error = center_x - CAMERA_CENTER_X;
    const double elevator_height = m_elevator.get_elevator_height();
    const bool elevator_ready = elevator_height >= ELEVATOR_SCORING_HEIGHT - ELEVATOR_TOLERANCE;
    switch (phase)
    {
        case waiting:
            if (width < AUTO_START_WIDTH)
            {
                stop_drive();
                return;
            }
            //too close to lift or turn comfortably: create clearance first
            if (width > MIN_WIDTH
                || (width >= ELEVATOR_READY_WIDTH
                && (!elevator_ready || std::abs(error) > TURN_TOLERANCE)))
                phase = backing_up;
            else
                phase = approaching;

            stop_drive();
            return;

        case backing_up:
            back_up(width);
            return;

        case approaching:
            //after clearance the elevator raises concurrently with the approach
            if (!elevator_ready)
                m_elevator.set_setpoint(ELEVATOR_SCORING_HEIGHT);

            //this means the bot is close enough to the goal
            if (width >= scoring_width && elevator_ready && std::abs(error) <= TURN_TOLERANCE)
            {
                phase = stopped;
                stop_drive();
                return;
            }

            //if the lift is still low near the goal, stop the drive but keep raising elevator
            if (width >= ELEVATOR_READY_WIDTH && !elevator_ready)
            {
                stop_drive();
                return;
            }
            chassis.arcade(calculate_forward(error, width), TURN_DIRECTION * calculate_turn(error), true);
            return;
        case stopped:
            stop_drive();
            return;
    }
}
void AiVision::auto_align_control(bool a_pressed){
    if (a_pressed)
    {
        //vision control steering and stopping within the distance of scoring, now automatic
        if (m_elevator.get_control_mode() == Elevator::auton)
            return;
        m_elevator.set_control_mode(Elevator::vision);
        scoring_drive();
    }
    else
    {
        //release A = release stop latch and you can drive normally
        release_alignment();
    }
}