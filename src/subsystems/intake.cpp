#include <include/robot/intake.hpp>
#include <include/globals.hpp>
    
Intake::Intake() {
    intakeMotor.set_brake_mode(BRAKE);
}
void Intake::holdControl(bool in) {
    if (in) {
        intakeMotor.move_velocity(100);
    } else {
        stop();
    }
}
void Intake::stop() {
    intakeMotor.brake();
}
