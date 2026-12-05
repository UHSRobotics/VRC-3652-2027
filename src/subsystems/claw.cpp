#include "../../include/robot/claw.hpp"
#include "../../include/globals.hpp"
Claw::Claw() {
    is_closed = false;
}
void Claw::claw_extension(bool extension){
    is_closed = extension;
    if (is_closed){
        piston1_claw.extend();
        piston2_claw.extend();
    }
    else{
        piston1_claw.retract();
        piston2_claw.retract();
    }
}
void Claw::toggle(){
    claw_extension(!is_closed);
}