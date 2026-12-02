#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {}

void Elevator::elevator_movement(int direction){
    elevator.move(90 * direction);
}
