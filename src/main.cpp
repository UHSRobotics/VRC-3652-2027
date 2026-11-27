#include "main.h"
#include "lemlib/api.hpp"
#include "../include/globals.hpp"
#include "../include/robot/auton.hpp"
#include "../include/screen/autonSelector.hpp"
#include "../include/robot/drivetrain.hpp"
#include "../include/robot/match_load.hpp"
#include "../include/robot/wing.hpp"
#include "../include/robot/intake.hpp"
#include "../include/robot/colorSorter.hpp"
#include "../include/robot/elevator.hpp"
// Robot Instances
AutonSelector autonSelector(5);
Autonomous auton;
Drivetrain drive;
Match_load match_ldr;
Wing wing_descore;
Intake intake;
Elevator m_elevator;
//ColorSorter colorSorter(intake);

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	chassis.calibrate(); // calibrate sensors
	chassis.setPose(0, 0, 0);
	pros::lcd::initialize();
	leftMotors.set_brake_modes(BRAKE);
	rightMotors.set_brake_modes(BRAKE);
	elevator.set_brake_modes(BRAKE);
	// print position to brain screen
	pros::Task screen_task([&]() {
		while (true) {
			// print robot location to the brain screen
			lemlib::Pose p = chassis.getPose();
			pros::lcd::print(0, "X: %f", p.x); // x
			pros::lcd::print(1, "Y: %f", p.y); // y
			pros::lcd::print(2, "Theta: %f", p.theta); // heading
			// pros::lcd::print(3, "LR: %f", verticalRotation.get_position());
			// pros::lcd::print(4, "RR: %f", horizontalRotation.get_position());
			// delay to save resources
			pros::delay(20);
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
	controller.print(1, 1, "Starting Auton");
	auton.AutoDrive();
}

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
	int tick = 0;
	double change = 0;
	double speed = 0;
	// loop forever
	while (true) {
		if (tick % 4 == 0){
			lemlib::Pose p = chassis.getPose();
			controller.print(0, 0, "X:%.2f Y:%.2f Z:%.2f", p.x, p.y, p.theta);
		}
		tick++; // Delay some tick so screen don't flicker

		m_elevator.elevator_movement(controller.get_digital(DIGITAL_UP) - controller.get_digital(DIGITAL_DOWN));
		// print robot location to the brain screen
		lemlib::Pose p = chassis.getPose();
		controller.print(0, 0, "X:%.2f Y:%.2f Z:%.2f", p.x, p.y, p.theta);
		pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
		pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
		pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
		// pros::lcd::print(3, "LR: %f", verticalRotation.get_position());
		// pros::lcd::print(4, "RR: %f", horizontalRotation.get_position());
		// delay to save resources
		
		if (controller.get_digital(DIGITAL_UP) && controller.get_digital(DIGITAL_DOWN)){
			change = 0;
			speed = 0;
		}
		else if (controller.get_digital(DIGITAL_UP))
		{
			if (change <= 0){
				speed = 30;
			}
			else{
				speed = speed + 2;
			}

			change = 1.1;
		}
		else if (controller.get_digital(DIGITAL_DOWN))
		{
			if (change >= 0){
				speed = 30;
			}
			else{
				speed = speed + 2;
			}

			change = -1.1;
		}
		else{
			change = 0;
			speed = 0;
		}

		if (speed > 100){
			speed = 100;
		}

		m_elevator.elevator_movement(change, speed);
		pros::delay(20);

		// Run driver control based on mode selected
		drive.run(drive.CURVATURE_DRIVE);

		//match_ldr.run(DIGITAL_A);

		//wing_descore.run(DIGITAL_L2);
		
		// armM.controlByAmount(DIGITAL_B, customArmMove, armVelocity);

		//intake.holdControl(controller.get_digital(DIGITAL_R1), controller.get_digital(DIGITAL_R2));

		// Run color sorter
		// colorSorter.setTargetColor(DONUT_COLOR::BLUE_RING);
		// colorSorter.sortColor();

		// delay to save resources
		pros::delay(25);
	}
}