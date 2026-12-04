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
#include "../include/robot/claw.hpp"
#include "../include/helpers/mcl_task.hpp"

// Robot Instances
AutonSelector autonSelector(5);
Autonomous auton;
Drivetrain drive;
Match_load match_ldr;
Wing wing_descore;
Intake intake;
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
    pros::lcd::initialize();          
    chassis.calibrate();
    setRobotPose(0, 0, 0); 
    startMcl();
    leftMotors.set_brake_modes(BRAKE);
    rightMotors.set_brake_modes(BRAKE);

    static pros::Task screenTask([]() {
		while (true) {
			
			lemlib::Pose pose = chassis.getPose();
			auto est = mcl.estimate();
			double elevPos = m_elevator.get_elevator_position();

			pros::lcd::print(0, "Odom X: %.2f  Y: %.2f", pose.x, pose.y);
            pros::lcd::print(1, "MCL  X: %.2f  Y: %.2f", est[0], est[1]);
            pros::lcd::print(2, "Theta: %.2f  Spread: %.2f", pose.theta, mcl.spread());
			pros::lcd::print(3, "X: %.2f", pose.x);
			pros::lcd::print(4, "Y: %.2f", pose.y);
			pros::lcd::print(5, "Theta: %.2f", pose.theta);
			pros::lcd::print(6, "Elev: %.1f deg", elevPos);
			pros::lcd::print(7, "Elev height: %.1f", elevPos / elevator_config::height_conversion_factor);
			pros::lcd::print(8, "claw: %d R1:%d R2:%d",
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
	// pros::lcd::initialize();
	// loop forever
	while (true) {
    drive.run(0);   // the argument is ignored; it uses Drivetrain::driveMode
    // intake.holdControl(controller.get_digital(DIGITAL_L1),
    //                    controller.get_digital(DIGITAL_L2));
    m_elevator.elevator_control(controller.get_digital(DIGITAL_UP),
                                controller.get_digital(DIGITAL_DOWN));
    m_claw.claw_control(controller.get_digital(DIGITAL_R1), controller.get_digital(DIGITAL_R2));
    // match_ldr.run(DIGITAL_A);
    // wing_descore.run(DIGITAL_B);
    pros::delay(20);
}
}