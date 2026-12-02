#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

double setpoint;
double previous_change;
double change;
double speed;

Elevator::Elevator() {
    setpoint = 0.0;
    previous_change=0.0;
    change = 0.0;
    speed = 0.0;
    elevator.set_brake_modes(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position();
}

void Elevator::elevator_control(bool UP, bool DOWN) {
    if (UP && DOWN){
			change = 0;
			speed = 0;
    }
    else if (UP)
    {
        if (change <= 0){
            speed = 30;
        }
        else{
            speed = speed + 2;
        }

        change = 1.1;
    }
    else if (DOWN)
    {
        if (change >= 0){
            speed = 30;
        }
        else{
            speed = speed + 2;
        }

        change = -1.1;
    }
    else{
        change = 0;
        speed = 0;
    }

    if (speed > 100){
        speed = 100;
    }

    elevator_movement(change, speed);
}

double Elevator::get_elevator_position(){
    return elevator_right.get_position();
}

void Elevator::set_voltage(double voltage){
    elevator.move_voltage(voltage);
}

void Elevator::elevator_movement(float change, float speed){
    if (change == 0)
    {
        elevator.move_velocity(0);
        previous_change = 0;
        return;
    }

    float elevator_position = get_elevator_position();
    float elevator_height = height_conversion_factor * elevator_position;

    if (previous_change == 0 || 
        (previous_change > 0 && change < 0) || 
        (previous_change < 0 && change > 0))
    {
        setpoint = elevator_height + change;
    }

     previous_change = change;

    if (setpoint > maximum_height)
    {
         setpoint = maximum_height;
    }
    else if (setpoint < minimum_height)
    {
        setpoint = minimum_height;
    }

    if (change > 0 &&
         elevator_height < setpoint * (1 - margin_of_error))
    {
        elevator.move_velocity(speed);
    }
    else if (change < 0 &&
         elevator_height > setpoint * (1 + margin_of_error))
    {
        elevator.move_velocity(-speed);
    }
    else
    {
        elevator.move_velocity(0);
        previous_change = 0;
    }
}
