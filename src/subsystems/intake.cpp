#include <include/robot/intake.hpp>
#include <include/globals.hpp>
    
Intake::Intake() {
}
void Intake::holdControl(bool in) {
    if (in) {
        intakeMotor.move_velocity(100);
    } else {
        stop();
    }
}
void Intake::stop() {
    intakeMotor.move_velocity(0);
}
