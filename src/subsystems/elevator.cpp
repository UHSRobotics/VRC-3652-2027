#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {
    setpoint = 0.0;
    previous_change=0.0;
    change = 0.0;
    speed = 0.0;
    elevator.set_brake_modes(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position();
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
    return elevator_right.get_position();
}

double Elevator::get_elevator_height(){
    return get_elevator_position() / elevator_config::height_conversion_factor;
}

void Elevator::move_to_height(double new_setpoint){
    if (get_elevator_height() < new_setpoint - elevator_config::margin_of_error ||
        get_elevator_height() > new_setpoint + elevator_config::margin_of_error){
        elevator_movement(new_setpoint - get_elevator_height(), 100);
    }
}

void Elevator::set_voltage(double voltage){
    elevator.move_voltage(voltage*1000);
}

void Elevator::elevator_movement(float change, float speed){
    if (change == 0)
    {
        elevator.brake();
        return;
    }

    float elevator_height = get_elevator_position() / elevator_config::height_conversion_factor;

    if ((change > 0 && elevator_height >= elevator_config::maximum_height) ||
        (change < 0 && elevator_height <= elevator_config::minimum_height))
    {
        elevator.brake();
        return;
    }

    if (change > 0)
    {
        elevator.move(speed);
    }
    else
    {
        elevator.move(-speed);
    }
}