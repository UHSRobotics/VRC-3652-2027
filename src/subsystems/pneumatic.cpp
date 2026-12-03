#include "../../include/robot/pneumatic.hpp"
#include "../../include/globals.hpp"
Pneumatic::Pneumatic() {}

void Pneumatic::claw_extension(bool extension){
    if (extension)
    {
        piston1.set_value(true);
        piston2.set_value(true);
    }
    else{
        piston1.set_value(false);
        piston2.set_value(false);
    }
}