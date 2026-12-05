#include "mvlib/api.hpp"
#include "../../include/robot/auton.hpp"
#include "../../include/globals.hpp"

// Default Starting Route
Autonomous::ROUTINE Autonomous::auton = AUTON_1;
std::string Autonomous::autonName = "auton1";

void auton_1(){
  return;
}

void Autonomous::AutoDrive() {
  // Compare the current auton value to run the autonomous routine
 switch (Autonomous::auton) {
   case AUTON_1:
      auton_1();
      break;
   }
}

void Autonomous::AutonSwitcher(int autonNum) {
  switch (autonNum) {
  case 1:
    Autonomous::autonName = "AUTON_1";
    Autonomous::auton = AUTON_1;
    break;
  }
  mvlib::Logger::getInstance().info("Current auton: %s", Autonomous::autonName.c_str());
}