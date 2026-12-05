#include "mvlib/api.hpp"
#include "../../include/robot/auton.hpp"
#include "../../include/globals.hpp"
#include "../include/robot/elevator.hpp"
#include "../include/robot/claw.hpp"

// Default Starting Route
Autonomous::ROUTINE Autonomous::auton = AUTON_2;
std::string Autonomous::autonName = "auton2";

extern Elevator m_elevator;
extern Claw m_claw;

void auton_1(){
  chassis.setPose(-1.171,-65.417, 0);
  chassis.moveToPose(-1.171,-40.417, 0, 1500);
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 2750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  chassis.moveToPose(-1.71, -60, 0, 800, {.maxSpeed=60});
  m_elevator.set_setpoint(6.5);
  chassis.waitUntilDone();
  chassis.moveToPose( -20,-55.17, 75, 1350, {.maxSpeed= 75});
  chassis.waitUntilDone();
  pros::delay(1000);
  m_claw.open();
}

void auton_2(){
  chassis.setPose(-1.171,-65.417, 0);
  chassis.moveToPose(-1.171,-40.417, 0, 1500);
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 2750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171,-40.417, 0, 1500);
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 2750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  chassis.moveToPose(-1.71, -60, 0, 800, {.maxSpeed=60});
  m_elevator.set_setpoint(6.5);
  chassis.waitUntilDone();
  chassis.moveToPose( -20,-55.17, 75, 1350, {.maxSpeed= 75});
  chassis.waitUntilDone();
  pros::delay(1000);
  m_claw.open();
}

void Autonomous::AutoDrive() {
  // Compare the current auton value to run the autonomous routine
 switch (Autonomous::auton) {
   case AUTON_1:
      auton_1();
      break;
   }
   case AUTON_2:
      auton_2();
      break;
   }
}

void Autonomous::AutonSwitcher(int autonNum) {
  switch (autonNum) {
    case 1:
      Autonomous::autonName = "AUTON_1";
      Autonomous::auton = AUTON_1;
      break;
    case 2:
      Autonomous::autonName = "AUTON_2";
      Autonomous::auton = AUTON_2;
      break;
  }
  mvlib::Logger::getInstance().info("Current auton: %s", Autonomous::autonName.c_str());
}