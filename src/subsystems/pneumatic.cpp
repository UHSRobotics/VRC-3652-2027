#include "../../include/robot/pneumatic.hpp"
#include "../../include/globals.hpp"
Pneumatic::Pneumatic() {
    is_closed = false;
}
void Pneumatic::claw_extension(bool extension){
    is_closed = extension;
    piston1_claw.set_value(is_closed);
    piston2_claw.set_value(is_closed);
}
void Pneumatic::toggle(){
    claw_extension(!is_closed);
}