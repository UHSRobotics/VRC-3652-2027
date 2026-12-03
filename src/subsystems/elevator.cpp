#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {
    setpoint = 0.0;
    previous_change=0.0;
    change = 0.0;
    speed = 0.0;
    rotation_sensor.reset_position();
}

void Elevator::elevator_control(bool UP, bool DOWN) {
    int direction = (int)UP - (int)DOWN;

    if (direction == 0){
        speed = 0;
    }
    else if (direction * change > 0){
        speed += 2;
        if (speed > 100){
            speed = 100;
        }
    }
    else{
        speed = 30;
    }

    change = direction;
    elevator_movement(change, speed);
}

double Elevator::get_elevator_position(){
    return rotation_sensor.get_position();
}

void Elevator::set_voltage(double voltage){
    elevator.move_voltage(voltage);
}

void Elevator::elevator_movement(float change, float speed){
    if (change == 0)
    {
        elevator.move_velocity(0);
        return;
    }

    float elevator_position = get_elevator_position();
    float elevator_height = height_conversion_factor * elevator_position;

    if ((change > 0 && elevator_height >= maximum_height) ||
        (change < 0 && elevator_height <= minimum_height))
    {
        elevator.move_velocity(0);
        return;
    }

    if (change > 0)
    {
        elevator.move_velocity(speed);
    }
    else
    {
        elevator.move_velocity(-speed);
    }
}