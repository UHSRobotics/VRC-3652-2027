#include "../../include/robot/intake.hpp"
#include "../../include/globals.hpp"
    
Intake::Intake() {
    intakeMotor.set_brake_mode(COAST);
}
void Intake::move(int velocity){
    intakeMotor.move_velocity(velocity);
}
void Intake::holdControl(bool in) {
    if (in) {
        move(100);
    } else {
        stop();
    }
}
void Intake::stop() {
    intakeMotor.brake();
}
