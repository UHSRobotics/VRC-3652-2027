#pragma once

#include "pros/misc.hpp"

class Intake {
public:
    Intake();
    void moveForward(int velocity);
    void holdControl(bool in);
    void stop();
};
