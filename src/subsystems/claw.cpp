#include "../../include/robot/claw.hpp"
#include "../../include/globals.hpp"

Claw::Claw() {
    clawMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    clawMotor.tare_position();
}
void Claw::catches() {
     clawMotor.move(127); 
}
void Claw::open()    {
     clawMotor.move(-127); 
}
void Claw::claw_control(bool OPEN, bool CLOSE) {
    if (OPEN) {
        open();
    } else if (CLOSE) {
        catches();
    }else{
        clawMotor.brake();
    }
}