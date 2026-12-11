#include "../include/globals.hpp"

// Global Variables
int intake_state = 0;
bool isIntakeActive = false;
bool trapdoorb_state = false;
bool trapdoorm_state = false;
bool loader_state = false;
bool descore_state = false;
bool switch_elevator_up = false;

namespace ai_vision{
    pros::AIVision aivision(aivision_port);
}

// !TODO MOTOR GROUP GOES HERE
// pros::Motor_Group leftMotors({leftFrontMotor, leftMiddleMotor, leftBackMotor});
// pros::Motor_Group rightMotors({rightFrontMotor, rightMiddleMotor, rightBackMotor});
pros::MotorGroup leftMotors({LEFT_FRONT_MOTOR_PORT, LEFT_BACK_MOTOR_PORT}, BLUE);
pros::MotorGroup rightMotors({RIGHT_FRONT_MOTOR_PORT, RIGHT_BACK_MOTOR_PORT}, BLUE);
// pros::Motor leftMotor(LEFT_MOTOR_PORT, BLUE);
// pros::Motor rightMotor(RIGHT_MOTOR_PORT, BLUE);
// pros::Motor cascade_motor(CASCADE_MOTOR, BLUE);
// pros::Motor_Group leftMotors({leftMotor});
// pros::Motor_Group rightMotors({rightMotor});
pros::MotorGroup elevator({ELEVATOR_RIGHT, ELEVATOR_LEFT}, BLUE);
// SUBSYSTEMS
pros::Motor intakeMotor(INTAKE_MOTOR1_PORT, BLUE);

pros::Motor clawMotor(CLAW_PORT, GREEN);
// TODO CLAW MOTOR GOES HERE
// SENSORS
//pros::Optical optical(VERTICAL_ROTATION);
pros::Imu inertial(INERTIAL);
// pros::Rotation horizontalRotation(HORIZONTAL_ROTATION);

// CONTROLLER
pros::Controller controller(CONTROLLER);

// LEMLIB
lemlib::Drivetrain drivetrain(&leftMotors,
                              &rightMotors,
                              TRACK_WIDTH, //TODO
                              SIZE_275,//TODO
                              RPM,//TODO
                              2);//TODO

// Odometry Setup
// lemlib::TrackingWheel verticalTracking(&verticalRotation, SIZE_275, VERTICAL_DISPLACEMENT);
// lemlib::TrackingWheel horizontalTracking(&horizontalRotation, SIZE_2, HORIZONTAL_DISPLACEMENT);

lemlib::OdomSensors odomSensors(nullptr,  
                            nullptr,
                            nullptr,
                            nullptr,
                            &inertial);

lemlib::ControllerSettings lateralPID( 5,   // 7: kP — proportional gain //TODO
                                        0,    // 0: kI — integral gain  //TODO
                                        5,    // 6: kD — derivative gain //TODO
                                        4, // 3: anti windup  //TODO
                                        0.2, // 1: small error range, in inches //TODO
                                        200, // 100: small error range timeout, in milliseconds //TODO
                                        5, // 3: large error range, in inches //TODO
                                        1000, // 500: large error range timeout, in milliseconds //TODO
                                        100 // 200: maximum acceleration (slew) //TODO
);

// angular PID controller
lemlib::ControllerSettings angularPID(  2,    // 2: kP — proportional gain //TODO
                                        0.00, // 0.00: kI — integral gain //TODO
                                        10,    // 11: kD — derivative gain //TODO
                                        3, // 3: anti windup //TODO
                                        0.2, // 1: small error range, in inches //TODO
                                        100, // 100: small error range timeout, in milliseconds //TODO
                                        3, // 3: large error range, in inches //TODO
                                        500, // 500: large error range timeout, in milliseconds //TODO
                                        200 // 200: maximum acceleration (slew) //TODO
);

lemlib::Chassis chassis(drivetrain, // drivetrain settings
                        lateralPID, // lateral PID settings
                        angularPID, // angular PID settings
                        odomSensors // odometry
);

