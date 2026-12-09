#include "robot/aivision.hpp"
#include "globals.hpp"
#include <algorithm>
#include <cmath>
#include "mvlib/api.hpp"
namespace {
    constexpr double CAMERA_CENTER_X = 160.0;
    constexpr double TURN_KP = 0.30; //for steering toward the tag; different from angular KP. TODO: Tune it
    constexpr double TURN_TOLERANCE = 6.0; //TODO: Set the tolerance
    constexpr double MIN_TURN = 8.0; //TODO: TUNE
    constexpr double MAX_TURN = 35.0; //TODO: TUNE
    constexpr int MAX_FORWARD = 40; //TODO: Choose a controlled speed to move when close to goal
    constexpr int TURN_DIRECTION = 1;
}

void AiVision::stop_drive() {
    leftMotors.move(0);
    rightMotors.move(0);
}

bool AiVision::read_tag(double& center_x, double& width) {
    if (!configured) {
        const auto family_result = ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
        const auto detection_result = ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
        configured = family_result == 1 && detection_result == 1;
        if (!configured) {
            return false;
        }
    }
    const auto objects = ai_vision::aivision.get_all_objects();
    for (const auto& object : objects) {
        if (!pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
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
    stopped_at_goal = false;
}

void AiVision::scoring_drive(int forward) {
    if (stopped_at_goal) {
        stop_drive();
        return;
    }
    double center_x = 0.0;
    double width = 0.0;
    //make sure a tag is detectable at the beginning; can delete later
    if (!read_tag(center_x, width)) {
        stop_drive(); //when we're holding A, it will stop because node april tags can be detected. Release A to drive normally
        return;
    }
    //this means the bot is close enough to bot; release A to have normal driving again
    if (width >= scoring_width) {
        stopped_at_goal = true;
        stop_drive();
        return;
    }

    // steering comes from the camera
    const double error = center_x - CAMERA_CENTER_X;
    double turn = 0.0;

    if (std::abs(error) > TURN_TOLERANCE) {
        turn = TURN_KP * error;
        turn = std::max(-MAX_TURN, std::min(MAX_TURN, turn));

        if (std::abs(turn) < MIN_TURN) {
            if (turn > 0) {
                turn = MIN_TURN;
            } else {
                turn = -MIN_TURN;
            }
        }
    }

    // forward/backward movement comes from the joystick.
    if (std::abs(forward) < 5) {
        forward = 0;
    }

    forward = std::max(-MAX_FORWARD, std::min(MAX_FORWARD, forward));

    // reduce maximum forward power near the scoring distance so that it can help the driver stop optimally when the goal is close
    if (forward > 0) {
        const double remaining = (scoring_width - width) / scoring_width;
        const int approach_limit = static_cast<int>(std::max(8.0, std::min(static_cast<double>(MAX_FORWARD),remaining * 160.0)));
        forward = std::min(forward, approach_limit);
    }
    chassis.arcade(forward, TURN_DIRECTION * turn, true); //turn toward the goal

}