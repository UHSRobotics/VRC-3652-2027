#pragma once

#include "globals.hpp"

class Claw {
    public:
        Claw();
        void catches();
        void open();
        void claw_control(bool OPEN, bool CLOSE);
};
