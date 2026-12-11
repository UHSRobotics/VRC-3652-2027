#include "robot/aivision.hpp"
#include "globals.hpp"
#include <algorithm>
#include <cmath>
#include "mvlib/api.hpp"

AiVision::AiVision() {
    ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
    ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
}

void AiVision::stop_drive() {
    leftMotors.brake();
    rightMotors.brake();
}

bool AiVision::read_tag(double& center_x, double& width) {
    const auto objects = ai_vision::aivision.get_all_objects();
    for (const auto& object : objects) {
        if (!pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
            continue;
        }
        // keep sleected ID instead of it detecting another one and replacing that id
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
        width = right - left;
        center_x = (x0 + x1 + x2 + x3) / 4.0;
        if (width < 5.0 || left <= 0.0 || right >= 319.0) {
            continue;
        }
        selected_tag_id = object.id;
        /*
        logs the detected AprilTag ID, horizontal centre in pixels (160 = centred),
        current tag width in pixels (larger generally means closer), and the
        configured stopping width. Prints on each successful tag read.
        */
        mvlib::Logger::getInstance().info("AprilTag ID: %d | X: %.1f px | Width: %.1f px | Stop width: %.1f px", object.id, center_x, width, scoring_width);
        return true;
    }
    return false;
}

void AiVision::release_alignment() {
    raise_elevator = false;
    selected_tag_id = -1;
    phase = "waiting";
    approach_started = 0;
}

void AiVision::abort_alignment() {
    raise_elevator = false;
    phase = "stopped";
    stop_drive();
}

void AiVision::scoring_drive(double elevator_position) {
    raise_elevator = false;
    if (phase == "stopped") 
    {
        stop_drive();
        return;
    }
    double center_x = 0.0;
    double width = 0.0;

    //usable tag is required throughout automatic motion, not just at the beginning.
    if (!read_tag(center_x, width)) 
    {
        if (phase == "waiting") 
        {
            stop_drive();
        } 
        else 
        {
            abort_alignment();
        }
        return;
    }

    //steering comes from the camera
    const double error = center_x - CAMERA_CENTER_X;
    const bool elevator_ready = elevator_position >= ELEVATOR_SCORING_POSITION - ELEVATOR_TOLERANCE;

    if (phase == "waiting") {
        if (width < AUTO_START_WIDTH) {
            stop_drive();
            return;
        }

        approach_started = pros::millis();
        //too close to lift or turn comfortably: create clearance first
        if (width > TOO_CLOSE_WIDTH || (width >= ELEVATOR_READY_WIDTH && (!elevator_ready || std::abs(error) > TURN_TOLERANCE))) 
        {
            phase = "backing_up";
        } 
        else 
        {
            phase = "approaching";
        }
    }

    if (phase == "backing_up") 
    {
        //back straight; hold the elevator from raising until there is clearance to raise it
        if (width > BACKUP_CLEAR_WIDTH) 
        {
            chassis.arcade(-BACKUP_POWER, 0, true);
        } 
        else 
        {
            stop_drive();
            phase = "approaching";
        }
        return;
    }

    //after clearance the elevator raises concurrently with the approach
    raise_elevator = !elevator_ready;

    //this means the bot is close enough to bot
    if (width >= scoring_width && elevator_ready && std::abs(error) <= TURN_TOLERANCE) 
    {
        phase = "stopped";
        stop_drive();
        return;
    }

    //turning toward goal logic
    double turn = 0.0;
    if (std::abs(error) > TURN_TOLERANCE) 
    {
        //turn harder where error is larger
        turn = TURN_KP * error;
        //limit turn power
        turn = std::max(-MAX_TURN, std::min(MAX_TURN, turn));
        //stop correcting when close enoguh
        if (std::abs(turn) < MIN_TURN) 
        {
            if (turn > 0) 
            {
                turn = MIN_TURN;
            } else 
            {
                turn = -MIN_TURN;
            }
        }
    }

    //forward is automatic while A is held
    int forward = std::min(MAX_FORWARD, AUTO_FORWARD);

    //make automatic approach slow down as goal is closer
    const double remaining = (scoring_width - width) / scoring_width;
    const int approach_limit = std::max(MIN_FORWARD, remaining * APPROACH_KP);
    forward = std::min(forward, approach_limit);

    //turn first when badly misaligned, and ever command forward past the stop width
    if (std::abs(error) > MAX_DRIVE_ERROR || width >= scoring_width) 
    {
        forward = 0;
    }

    //if the lift is still low near the goal, this if statement stops the drive but keeps raising elevator
    if (width >= ELEVATOR_READY_WIDTH && !elevator_ready) 
    {
        stop_drive();
        return;
    }

    chassis.arcade(forward, TURN_DIRECTION * turn, true); //turn toward the goal
}
