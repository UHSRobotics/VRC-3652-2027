#include "../../include/robot/claw.hpp"
#include "../../include/globals.hpp"

Claw::Claw() {
    clawMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    clawMotor.tare_position();
}
void Claw::catches() {
     clawMotor.move_velocity(127); 
}
void Claw::open()    {
     clawMotor.move_velocity(-127); 
}
void Claw::tick() {
    if (controller.get_digital(DIGITAL_R2)) catches();
    else if (controller.get_digital(DIGITAL_R1)) open();
    else clawMotor.move_velocity(0);
}