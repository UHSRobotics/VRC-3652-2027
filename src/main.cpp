#include "main.h"
#include <cmath>
#include <cstdlib>
#include "lemlib/api.hpp"
#include "mvlib/api.hpp"
#include "mvlib/Optional/lemlib.hpp"
#include "../include/globals.hpp"
#include "../include/robot/auton.hpp"
#include "../include/screen/autonSelector.hpp"
#include "../include/robot/drivetrain.hpp"
#include "../include/robot/elevator.hpp"
#include "../include/robot/claw.hpp"


// Robot Instances
AutonSelector autonSelector(5);
Autonomous auton;
Drivetrain drive;
Elevator m_elevator;
Claw m_claw;
//ColorSorter colorSorter(intake);

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	chassis.calibrate();
    chassis.setPose(0,0,0);
    leftMotors.set_brake_mode_all(BRAKE);
	rightMotors.set_brake_mode_all(BRAKE);

	auto& logger = mvlib::Logger::getInstance();
	logger.setBuildDate(__DATE__);
	mvlib::setOdom(&chassis);
	logger.setRobot({
		.leftDrivetrain = &leftMotors,
		.rightDrivetrain = &rightMotors
	});
	logger.watch("Elevator Height", LogLevel::INFO, WatchMode::onChange, 250_mvMs,[&]() { return m_elevator.get_elevator_height(); });
	logger.start();

	// DEBUG: MVLib silently drops non-finite poses. An unplugged drive motor makes LemLib's pose inf/NaN.
	for (pros::MotorGroup* group : {&leftMotors, &rightMotors}) {
		for (std::int8_t port : group->get_port_all()) {
			if (!pros::Device(static_cast<std::uint8_t>(std::abs(port))).is_installed())
				logger.warn("Drive motor on port %d is NOT connected - odom will be NaN", std::abs(port));
		}
	}
	logger.info("Pose at start: x=%.2f y=%.2f th=%.2f", chassis.getPose().x, chassis.getPose().y, chassis.getPose().theta);

    pros::lcd::initialize();          // first, before anything prints
    static pros::Task screenTask([]() {
		while (true) {
			lemlib::Pose pose = chassis.getPose();
			static std::uint32_t lastPoseWarn = 0;
			if ((!std::isfinite(pose.x) || !std::isfinite(pose.y) || !std::isfinite(pose.theta)) &&
			    pros::millis() - lastPoseWarn > 2000) {
				lastPoseWarn = pros::millis();
				mvlib::Logger::getInstance().warn("LemLib pose is not finite (x=%.2f y=%.2f th=%.2f), MotionView drops it",
				                                  pose.x, pose.y, pose.theta);
			}

			pros::lcd::print(0, "X: %.2f", pose.x);
			pros::lcd::print(1, "Y: %.2f", pose.y);
			pros::lcd::print(2, "Theta: %.2f", pose.theta);
			pros::lcd::print(3, "Elev: %.1f deg", m_elevator.get_elevator_position());
			pros::lcd::print(4, "Elev height: %.1f", m_elevator.get_elevator_height());
			pros::lcd::print(5, "claw: %d R1:%d R2:%d",
                 (int)clawMotor.get_position(),
                 controller.get_digital(DIGITAL_R1),
                 controller.get_digital(DIGITAL_R2));
			pros::delay(50);
		}
	});
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {
	controller.print(1, 1, "Starting Selector");
	autonSelector.run();
}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	// pros::lcd::initialize();
	controller.print(1, 1, "Starting Auton");
  	auton.AutoDrive();
}//

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

void opcontrol() {
	// pros::lcd::initialize();
	// loop forever
	ai_vision::aivision.reset();
    ai_vision::aivision.enable_detection_types(pros::AivisionModeType::tags);
    ai_vision::aivision.set_tag_family(pros::AivisionTagFamily::tag_16H5);
	while (true) {
		drive.run(0);
		auto objects = ai_vision::aivision.get_all_objects();
        for (auto &object : objects) {
            if (pros::AIVision::is_type(object, pros::AivisionDetectType::tag)) {
                printf("tag\n");
                printf("id %d\n", object.id);
                printf("%d %d %d %d %d %d %d %d\n", object.object.tag.x0, object.object.tag.y0, object.object.tag.x1, object.object.tag.y1, object.object.tag.x2, object.object.tag.y2, object.object.tag.x3, object.object.tag.y3);
            }
        }
		m_elevator.elevator_control(controller.get_digital(DIGITAL_UP),
									controller.get_digital(DIGITAL_DOWN));
		m_claw.claw_control(controller.get_digital(DIGITAL_R2), controller.get_digital(DIGITAL_R1));
		pros::delay(20);
	}
}