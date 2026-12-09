#include <include/robot/intake.hpp>
#include <include/globals.hpp>
    
Intake::Intake() {
}
void Intake::moveForward(int velocity) {
    intakeMotor.move_velocity(velocity);
}
void Intake::holdControl(bool in) {
    if (in) {
        moveForward(100);
    } else {
        stop();
    }
}
void Intake::stop() {
    intakeMotor.move_velocity(0);
}
