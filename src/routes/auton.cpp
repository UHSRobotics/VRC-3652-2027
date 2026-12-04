#include "../../include/robot/auton.hpp"
#include "../../include/globals.hpp"
#include "../../include/robot/intake.hpp"

// Default Starting Route
Autonomous::ROUTINE Autonomous::auton = SAWP;
std::string Autonomous::autonName = "Solo - AWP";

Intake intakemotors;

void auton_l(){
    chassis.setPose(-51.22, 11.63, 61);
    descore.set_value(true);
    pros::delay(100);
    descore.set_value(false);
    intakemotors.moveForward(127);
    // go to blocks in middle
    chassis.moveToPoint(-24, 24, 1050, {.maxSpeed = 80});
    pros::delay(600);
    match_loader.set_value(true);
    // go to in between long goal and loader
    // also note the y value in the below two lines are absurdly large but it works somehow
    //chassis.turnToPoint(-40, -49, 400);
    chassis.moveToPoint(-40, 46.7, 650, {.maxSpeed = 120});
    // face loader and go to it        
    //chassis.turnToHeading(270, 500, {}, false);
    chassis.moveToPoint(-52, 46.5, 200, {.maxSpeed = 120, .earlyExitRange = 2.0});
    chassis.moveToPoint(-65, 46, 1350,{.maxSpeed = 70},false);
    match_loader.set_value(true);
    // score in long goal
    intakemotors.moveForward(127);
    chassis.moveToPoint(-23, 46.5, 3000, {.forwards=false, .minSpeed = 80});
    pros::delay(400);
    match_loader.set_value(false);
    // funny alignment for setting up wing push
    chassis.turnToHeading(330, 500);
    chassis.moveToPoint(-40, 59, 700, {.maxSpeed = 120});
    chassis.turnToHeading(270, 500); 
    // push le blocks in
    while(true){
        chassis.moveToPoint(-14, 60, 1500, {.forwards = false, .maxSpeed = 80});
    }
}

void auton_r(){
    chassis.setPose(-51.22, -11.63, 119);
    descore.set_value(true);
    pros::delay(100);
    descore.set_value(false);
    intakemotors.moveForward(127);
    // go to blocks in middle
    chassis.moveToPoint(-24, -24, 1050, {.maxSpeed = 80});
    pros::delay(500);
    match_loader.set_value(true);
    // go to in between long goal and loader
    // also note the y value in the below two lines are absurdly large but it works somehow
    //chassis.turnToPoint(-40, -49, 400);
    chassis.moveToPoint(-45, -47, 650, {.maxSpeed = 120});
    // face loader and go to it        
    //chassis.turnToHeading(270, 500, {}, false);
    chassis.moveToPoint(-52, -47.8, 200, {.maxSpeed = 120, .earlyExitRange = 2.0});
    chassis.moveToPoint(-65, -48, 1250,{.maxSpeed = 80},false);
    match_loader.set_value(true);
    // score in long goal
    intakemotors.moveForward(127);
    chassis.moveToPoint(-24, -46, 3000, {.forwards=false, .minSpeed = 80});
    pros::delay(400);
    // funny alignment for setting up wing push
    chassis.turnToHeading(330, 1000);
    chassis.moveToPoint(-33, -35, 1000, {.maxSpeed = 120});
    chassis.turnToHeading(270, 1000); 
    // push le blocks in
    while(true){
        chassis.moveToPoint(-10, -37, 1500, {.forwards = false, .maxSpeed = 70});
    }
}

int squareTimeout = 1250;
void square_auto(){
  chassis.setPose(0, 0, 0);
  chassis.moveToPoint(0,48,squareTimeout, {.maxSpeed=120});
  //chassis.turnToPoint(-48,48,squareTimeout, {.maxSpeed=120});
  chassis.moveToPoint(-48,48,squareTimeout, {.maxSpeed=120});
  //chassis.turnToPoint(-48,0,squareTimeout, {.maxSpeed=120});
  chassis.moveToPoint(-48,0,squareTimeout, {.maxSpeed=120});
  //chassis.turnToPoint(0,0,squareTimeout, {.maxSpeed=120});
  chassis.moveToPoint(0,0,squareTimeout, {.maxSpeed=120});
  chassis.turnToHeading(0,squareTimeout);
}

void sawp(){
    chassis.setPose(-51.22, -11.63, 119);
    descore.set_value(true);
    pros::delay(100);
    descore.set_value(false);
    intakemotors.moveForward(127);
    // go to blocks in middle
    chassis.moveToPoint(-24, -24, 1050, {.maxSpeed = 80});
    pros::delay(550);
    match_loader.set_value(true);
    // go to in between long goal and loader
    // also note the y value in the below two lines are absurdly large but it works somehow
    //chassis.turnToPoint(-40, -49, 400);
    chassis.moveToPoint(-45, -47, 650, {.maxSpeed = 120});
    chassis.moveToPoint(-52, -47, 200, {.maxSpeed = 120, .earlyExitRange = 2.0});
    // face loader and go to it        
    //chassis.turnToHeading(270, 500, {}, false);
    chassis.moveToPoint(-64, -46.5, 1200,{.maxSpeed = 80}, false);
    match_loader.set_value(true);
    // score in long goal
    intakemotors.moveForward(127);
    chassis.moveToPoint(-24, -47, 2400, {.forwards=false, .minSpeed = 80});
    pros::delay(400);
    pros::delay(1700);
    //Turn to face heading 0;
    chassis.turnToHeading(0, 500, {.minSpeed = 127});
    chassis.setPose(-25.34, -41.42, chassis.getPose().theta);
    pros::delay(10);
    match_loader.set_value(false);
    chassis.moveToPoint(-25, 0, 600, {.maxSpeed = 120, .earlyExitRange = 2.0});
    chassis.moveToPoint(-25, 24, 1500, {.maxSpeed = 80});
    pros::delay(500);
    match_loader.set_value(true);
    //Reach middle goal
    chassis.turnToHeading(-45, 400);
    intakemotors.moveForward(127);
    chassis.moveToPoint(-9, 9, 1600, {.forwards = false, .maxSpeed = 120});
    pros::delay(900);
    pros::delay(800);
    pros::delay(100);
    pros::delay(10);
    //Continue remaining of Left Rush Auton
    // go to in between long goal and loader
    // also note the y value in the below two lines are absurdly large but it works somehow
    
    //half awp comment out
    chassis.moveToPoint(-40, 50, 650, {.maxSpeed = 120});
    chassis.moveToPoint(-52, 50, 200, {.maxSpeed = 120, .earlyExitRange = 0.5});
    match_loader.set_value(true);
    // face loader and go to it        
    //chassis.turnToHeading(270, 500, {}, false);
    chassis.moveToPoint(-67, 49.5, 1350,{.maxSpeed = 70},false);
    // score in long goal
    intakemotors.moveForward(127);
    chassis.moveToPoint(-24, 47.75, 3000, {.forwards=false, .maxSpeed = 100});
    pros::delay(500);
    match_loader.set_value(false);
}

// JerryIO path (auton.txt) converted to moveToPoint waypoints.
// Coordinates are the path's end points in inches; the three bezier loops at the
// end are replaced by their turn-around points. Timeouts are first guesses - tune them.
void override_path(){
    chassis.setPose(0, 0, 100);   // <- use the robot's REAL starting heading
    chassis.turnToPoint(-0.71, 8.53, 600);
    chassis.moveToPoint(-0.71, 8.53, 700, {.maxSpeed = 100});
    chassis.moveToPoint(3.50, 15.55, 700, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(7.11, 19.16, 600, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(13.80, 25.47, 700, {.maxSpeed = 100});
    chassis.moveToPoint(8.12, 22.37, 650, {.forwards = false, .maxSpeed = 100});
    chassis.moveToPoint(-0.31, 21.97, 700, {.forwards = false, .maxSpeed = 100});
    chassis.turnToPoint(-0.91, 25.37, 600);
    chassis.moveToPoint(-0.91, 25.37, 500, {.maxSpeed = 100});
    chassis.moveToPoint(2.14, 30.56, 600, {.maxSpeed = 100});
    chassis.turnToPoint(14.33, 29.39, 600);
    chassis.moveToPoint(14.33, 29.39, 850, {.maxSpeed = 100});
    chassis.turnToPoint(10.92, 40.22, 600);
    chassis.moveToPoint(10.92, 40.22, 800, {.maxSpeed = 100});
    chassis.moveToPoint(3.90, 46.03, 700, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(-0.11, 49.24, 600, {.maxSpeed = 100});
    chassis.moveToPoint(-2.11, 71.71, 1200, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(0.49, 85.34, 900, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(5.71, 91.36, 700, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(11.33, 93.17, 600, {.maxSpeed = 100});
    chassis.turnToPoint(15.34, 86.75, 600);
    chassis.moveToPoint(15.34, 86.75, 650, {.maxSpeed = 100});
    chassis.moveToPoint(16.34, 78.12, 700, {.maxSpeed = 100, .earlyExitRange = 2.0});
    chassis.moveToPoint(14.30, 72.14, 600, {.maxSpeed = 100});
    chassis.turnToPoint(33.79, 71.71, 600);
    chassis.moveToPoint(33.79, 71.71, 1100, {.maxSpeed = 100});
    chassis.moveToPoint(41.47, 70.11, 650, {.maxSpeed = 100});
    chassis.moveToPoint(20.83, 64.70, 1150, {.forwards = false, .maxSpeed = 100});
    chassis.moveToPoint(24.75, 66.71, 550, {.maxSpeed = 100});
    chassis.moveToPoint(15.74, 68.70, 700, {.forwards = false, .maxSpeed = 100}, false);

}

// 0 blocking
// 1 middle goal
// 2 long goal

void skills() {
  chassis.setPose(-48.68, 17.50, 90);
  descore.set_value(true);
  intakemotors.moveForward(127);
  
  // MIDDLE 2 BLOCKS
  // grab block from middle and score two red in high middle goal
  chassis.moveToPoint(-32.29, 20.675, 5000);
  chassis.moveToPoint(-11, 12, 5000,{.forwards=false},false);
  pros::delay(500);
  intakemotors.moveForward(127);
  pros::delay(100);
  chassis.setPose(-9, 9, chassis.getPose().theta);

  // LONG GOAL 1
  // go to loader
  intakemotors.moveForward(127); // random moveforward command to prevent intake stopping
  chassis.moveToPoint(-36, 48, 5000);
  chassis.turnToPoint(-58.202, 48, 5000,{},false);
  match_loader.set_value(true);
  pros::delay(100);
  chassis.moveToPoint(-58.202, 47.6, 3000,{.maxSpeed=70},false);
  // go to opposite side of field
  chassis.moveToPoint(-48.185, 47.6, 2000,{.forwards=false},false);
  intakemotors.stop();
  match_loader.set_value(false);
  chassis.moveToPoint(-28, 64, 2000);
  chassis.turnToPoint(43, 64, 5000);
  match_loader.set_value(true);
  chassis.moveToPoint(43, 64, 5000);
  chassis.moveToPoint(46, 48,1000);
  intakemotors.moveForward(127);
  // score on long goal
  chassis.turnToPoint(27, 48, 1000, {.forwards=false});
  chassis.moveToPoint(26, 48, 5000, {.forwards=false});
  pros::delay(1000);
  intakemotors.moveBackward(120);
  pros::delay(100);
  intakemotors.moveForward(127);
  pros::delay(2200);
  // go to loader
  intakemotors.moveForward(127); // random moveforward command to prevent intake stopping
  chassis.moveToPoint(63, 48, 4000,{.maxSpeed = 70},false);
  // score on long goal again
  chassis.moveToPoint(26, 48.5, 5000,{.forwards=false,.maxSpeed=70},false);
  pros::delay(2100);
  
  chassis.setPose(28.1, 48, 90); // for testing leave it here but during skills delete
  match_loader.set_value(false);

  // BLUE PARK ZONE CLEAR
  chassis.moveToPoint(53, 30, 1000, {.minSpeed = 127, .earlyExitRange = 1.0});
  chassis.turnToHeading(167, 500, {.earlyExitRange = 1.0});
  intakemotors.moveForward(127); 
  // go through front and get blocks out of zone
  chassis.moveToPoint(60, -18, 6000, {.minSpeed = 127});
  pros::delay(650);
  match_loader.set_value(true);
  pros::delay(900);
  match_loader.set_value(false);
  chassis.moveToPoint(64, -35, 2000, {.maxSpeed = 120});
  // try to reset odom
  pros::delay(2000);
  chassis.setPose(62, chassis.getPose().y, chassis.getPose().theta);
  chassis.turnToHeading(100, 5000);
  // FINISHING MIDDLE GOAL
  // go to middle and score remaining blocks
  chassis.moveToPoint(23, -23, 2000, {.forwards = false}, false);
  pros::delay(1000);
  chassis.turnToHeading(135, 500);
  intakemotors.moveForward(120);
  chassis.moveToPoint(13, -8, 7000,{.forwards=false});
  pros::delay(1000);
  chassis.turnToHeading(130, 500);
  pros::delay(2000);

  //Reset 
  chassis.setPose(11, -11, 135);
  pros::delay(100);
  match_loader.set_value(true);
  intakemotors.moveForward(127);
  // LONG GOAL 2
  // go to loader
  chassis.moveToPoint(48, -47, 5000);
  chassis.turnToPoint(62, -46, 5000,{},false);
  chassis.moveToPoint(62, -46, 3500,{.maxSpeed = 80},false);
  intakemotors.stop();

  // go to opposite side of field
  chassis.moveToPoint(43.983, -49, 5000,{.forwards=false},false);
  match_loader.set_value(false);
  chassis.moveToPoint(38.784, -63, 5000);
  chassis.turnToPoint(-41.464, -64, 5000);
  chassis.moveToPoint(-41.464, -64, 5000);
  chassis.moveToPoint(-45.149, -49.5, 5000);
  // score on long goal
  chassis.turnToPoint(-25, -49.5, 5000,{.forwards=false},false);
  chassis.moveToPoint(-25, -49.5, 5000,{.forwards=false},false);
  intakemotors.moveForward(127);
  pros::delay(2500);
  match_loader.set_value(true);
  // go to loader
  intakemotors.moveForward(127); // random moveforward command to prevent intake stopping
  chassis.moveToPoint(-60, -49.5, 3500,{.maxSpeed = 70},false);
  // score on long goal again
  chassis.moveToPoint(-25, -49.5, 5000,{.forwards=false},false);
  pros::delay(1500);
  pros::delay(2000);
  match_loader.set_value(false);
  //Reset Odom
  chassis.setPose(-28.1, -48, 270);

  // PARK
  chassis.moveToPoint(-53, -30, 1000, {.minSpeed = 127, .earlyExitRange = 1.0});
  chassis.turnToHeading(345, 500, {.earlyExitRange = 1.0});
  intakemotors.moveForward(127); 
  // go through front and get blocks out of zone
  chassis.moveToPoint(-65, 0, 6000, {.minSpeed = 127});
  pros::delay(650);
  
}

// // Red Left
void Autonomous::Auton1() {
//   chassis.setPose(0, 0, 0);
//   chassis.moveToPoint(0, 24, 5000, {.maxSpeed = 50});
//   chassis.turnToHeading(180, 1000);

}

// // Red Side | Mogo Rush | 5 Rings | AWP
void Autonomous::Auton2() { 

//   chassis.setPose(58.706, -29.938, 90);
//   // chassis.setPose(56.585, -57, 135);

//   //Get First Mogo + Score Preload
//   chassis.moveToPoint(13, -42, 5000, {.forwards = false, .maxSpeed = 127});
//   pros::delay(500);
//   mogoClamp.set_value(true);
//   pros::delay(500);
//   IntakeMotor.move_velocity(600);
//   IndexerMotor.move_velocity(600);
//   pros::delay(1000);
//   IntakeMotor.move_velocity(0);
//   IndexerMotor.move_velocity(0);

//   //Collect Ring Stack
//   chassis.turnToHeading(135, 2000, {.maxSpeed = 127});
//   mogoClamp.set_value(false);
//   chassis.moveToPoint(18, -53, 5000, {.maxSpeed = 127});
//   IntakeMotor.move_velocity(600);
//   IndexerMotor.move_velocity(600);
//   pros::delay(1000);
//   IntakeMotor.move_velocity(0);
//   IndexerMotor.move_velocity(0);
  
//   //Get Second Mogo + Score Collected Ring
//   chassis.moveToPoint(27.914, -23.578, 5000, {.forwards = false, .maxSpeed = 127});
//   pros::delay(500);
//   mogoClamp.set_value(true);
//   pros::delay(500);
//   IntakeMotor.move_velocity(600);
//   IndexerMotor.move_velocity(600);
//   pros::delay(1000);
//   IntakeMotor.move_velocity(0);
//   IndexerMotor.move_velocity(0);

//   //Move To Corner
//   chassis.moveToPoint(55.419, -37, 5000, {.maxSpeed = 127});
//   chassis.moveToPoint(56.585, -57, 2000, {.maxSpeed = 127});
//   chassis.turnToHeading(135, 2000, {.maxSpeed = 127});

//   //Collect Corner Rings
//   IntakeMotor.move_velocity(600);
//   IndexerMotor.move_velocity(600);
//   chassis.moveToPoint(66, -66, 2000, {.maxSpeed = 127});
//   pros::delay(250);
//   chassis.moveToPoint(56.585, -57, 2000, {.forwards = false, .maxSpeed = 127});

//   chassis.moveToPoint(66, -66, 2000, {.maxSpeed = 127});
//   pros::delay(250);
//   chassis.moveToPoint(56.585, -57, 2000, {.forwards = false, .maxSpeed = 127});
//   IntakeMotor.move_velocity(0);
//   IndexerMotor.move_velocity(0);

//   //Collect Second Ring Stack
//       // intakePiston.set_value(true);
//   chassis.moveToPoint(48, 0, 2000, {.maxSpeed = 127});
//       // intakePiston.set_value(false);
//   chassis.moveToPoint(48, -8, 2000, {.forwards = false, .maxSpeed = 127});

//   //Touch Ladder
//   chassis.moveToPoint(11.073, -12.725, 2000, {.forwards = false, .maxSpeed = 127});
}

// // Blue Left
void Autonomous::Auton3() {
}

// // Blue Right Mogo Side(2 Mogos, 1 Rings/Goal, Corner Clear)
void Autonomous::Auton4() {
//   //intake in
//   chassis.setPose(180, -60, 0, false);
//   chassis.turnToHeading(-20, 500);
//   chassis.moveToPose(5, -120, 20, 2000, {.maxSpeed = 80});
//   //clamp clamp
//   chassis.turnToHeading(-70, 1000);
//   chassis.moveToPose(60, -60, -70, 2000, {.maxSpeed = 127});
//   //clamp clamp
//   chassis.turnToHeading(-90, 1000);
//   chassis.moveToPoint(60, -60, 1000, {.maxSpeed = 127});
//   chassis.moveToPose(180, -180, -155, 2000, {.maxSpeed = 127});
//   //doinker is.turnToHeading(-300, 500);
//   chassis.moveToPose(60, 0, -300, 3000, {.maxSpeed = 127});
}

// // Skills
void Autonomous::Auton5() {
//   // intakeMotors.move(127);
}

void Autonomous::AutoDrive() {
  // Compare the current auton value to run the autonomous routine
 switch (Autonomous::auton) {
   case LEFT_RUSH:
      auton_l();
      break;
   case RIGHT_RUSH:
      auton_r();
      break;
   case SAWP:
      override_path();
      break;
   case BLUE_LEFT:
      chassis.setPose(0,0,0);
      chassis.moveToPoint(0, 5, 5000);
      break;
   case BLUE_RIGHT:
      square_auto();
      break;
   case SKILLS:
      skills();
      break;
   }
}

void Autonomous::AutonSwitcher(int autonNum) {
  switch (autonNum) {
  case 1:
    Autonomous::autonName = "LEFT_RUSH";
    Autonomous::auton = LEFT_RUSH;
    break;
  case 2:
    Autonomous::autonName = "RIGHT_RUSH";
    Autonomous::auton = RIGHT_RUSH;
    break;
  case 3:
    Autonomous::autonName = "Solo - AWP";
    Autonomous::auton = SAWP;
    break;
  case -1:
    Autonomous::autonName = "Blue Left";
    Autonomous::auton = BLUE_LEFT;
    break;
  case -2:
    Autonomous::autonName = "Blue Right";
    Autonomous::auton = BLUE_RIGHT;
    break;
  case 0:
    Autonomous::autonName = "Skills";
    Autonomous::auton = SKILLS;
    break;
  }
  printf("Current auton: %s\n", Autonomous::autonName.c_str());
}