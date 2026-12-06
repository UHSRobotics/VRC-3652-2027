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
  //sets initial pose
  chassis.setPose(-1.171,-65.417, 180);
  chassis.tank(-50, -50);
  pros::delay(1000);
  chassis.tank(0,0);
  //first toggle prep
  chassis.moveToPose(-1.171,-40.417, 0, 1500, {.maxSpeed = 33});
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 1750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  //move backwards
  chassis.moveToPose(-1.71, -60, 0, 800, {.maxSpeed=60});
  m_elevator.set_setpoint(9);
  chassis.waitUntilDone();
  //move towards goal
  chassis.moveToPose( -20,-55.17, 80, 1250, {.maxSpeed= 75});
  chassis.waitUntilDone();
  chassis.tank(20, 70);
  pros::delay(575);
  chassis.waitUntilDone();
  chassis.tank(0, 0);
  pros::delay(20);
  chassis.tank(-20, -20);
  pros::delay(350);
  chassis.waitUntilDone();
  chassis.tank(0, 0);
  pros::delay(1500);
  m_claw.open();
}

void auton_2(){
  //sets initial pose
  chassis.setPose(-1.171,-65.417, 180);
  chassis.tank(-50, -50);
  pros::delay(1000);
  chassis.tank(0,0);
  //first toggle prep
  chassis.moveToPose(-1.171,-40.417, 0, 1500, {.maxSpeed = 33});
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 1750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  m_elevator.set_setpoint(5.0);
  pros::delay(1000);
  m_elevator.set_setpoint(0.0);
  pros::delay(500);
  //second toggle prep
  chassis.moveToPose(-1.171,-40.417, 0, 1500);
  chassis.waitUntilDone();
  chassis.moveToPose(-1.171, -90, 0, 1750, {.forwards = false, .maxSpeed = 60});
  chassis.waitUntilDone();
  //move backwards
  chassis.moveToPose(-1.71, -60, 0, 800, {.maxSpeed=60});
  m_elevator.set_setpoint(9);
  chassis.waitUntilDone(); 
  //move towards goal
  chassis.moveToPose( -20,-55.17, 80, 1250, {.maxSpeed= 75});
  chassis.waitUntilDone();
  chassis.tank(20, 70);
  pros::delay(575);
  chassis.waitUntilDone();
  chassis.tank(0, 0);
  pros::delay(20);
  chassis.tank(-20, -20);
  pros::delay(350);
  chassis.waitUntilDone();
  chassis.tank(0, 0);
  pros::delay(1500);
  m_claw.open();
}

void auton_3(){
 
}

void Autonomous::AutoDrive() {
  // Compare the current auton value to run the autonomous routine
 switch (Autonomous::auton) {
   case AUTON_1:
      auton_1();
      break;
   case AUTON_2:
      auton_2();
      break;
   case AUTON_3:
    auton_3();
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
    case 3:
      Autonomous::autonName = "AUTON_3";
      Autonomous::auton = AUTON_3;
  }
  mvlib::Logger::getInstance().info("Current auton: %s", Autonomous::autonName.c_str());
}