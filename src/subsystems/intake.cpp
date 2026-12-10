#include "../../include/robot/intake.hpp"
#include "../../include/globals.hpp"

Intake::Intake() {
    intakeMotor.set_brake_mode(COAST);
    deactivate();
}

void Intake::moveForward(int velocity) {
    velocity = (velocity > 127) ? 127 : velocity;
    velocity = (velocity < 0) ? 0 : velocity;
    intakeMotor.move(velocity);
    activate();
}

void Intake::moveBackward(int velocity) {
    velocity = (velocity > 127) ? 127 : velocity;
    velocity = (velocity < 0) ? 0 : velocity;
    intakeMotor.move(-velocity);
    activate();
}

void Intake::holdControl(bool in, bool out) {
    if (in) {
        moveForward(127);
    } else if (out) {
        moveBackward(127);
    } else {
        stop();
    }
}

void Intake::stop() {
    intakeMotor.brake();
    deactivate();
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
