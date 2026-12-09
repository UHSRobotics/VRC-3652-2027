#include <include/robot/intake.hpp>
#include <include/globals.hpp>
    
Intake::Intake() {
    // isIntakeActive = false;
}
void Intake::moveForward(int velocity) {
    intakeMotor.move_velocity(velocity);
}
void Intake::moveBackward(int velocity) {
    intakeMotor.move_velocity(-velocity);
}
void Intake::holdControl(bool in, bool out) {
    if (in) {
        moveForward(100);
    } else if (out) {
        moveBackward(100);
    } else {
        stop();
    }
}
void Intake::stop() {
    intakeMotor.move_velocity(0);
}
bool Intake::isActive() const {
    return isIntakeActive;
}
void Intake::activate() {
    isIntakeActive = true;
}
void Intake::deactivate() {
    isIntakeActive = false;
}
