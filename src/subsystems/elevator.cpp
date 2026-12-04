#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {
    change = 0.0;
    speed = 0.0;
}

void Elevator::init() {
    elevator.brake();
    change = 0.0;
    speed = 0.0;
    elevator_devices::rotation_sensor.reset_position();
}

void Elevator::elevator_control(bool UP, bool DOWN) {
    int direction = (int)UP - (int)DOWN;
    if (direction == 0)
    {
        speed = 0;
    }
    else if (direction * change > 0)
    {
        speed += 2;
        if (speed > 100)
        {
            speed = 100;
        }
    }
    else
    {
        speed = 30;
    }
    change = direction;
    elevator_movement(change, speed);
}

double Elevator::get_elevator_position() {
    double position = elevator_devices::rotation_sensor.get_position();
    return position / 100.0;
}

bool Elevator::movement_allowed(double direction) {
    const double elevator_position = get_elevator_position();
    const double elevator_height = elevator_config::height_conversion_factor * elevator_position;
    if (direction > 0 && elevator_height >= elevator_config::maximum_height)
    {
        return false;
    }
    if (direction < 0 && elevator_height <= elevator_config::minimum_height)
    {
        return false;
    }
    return true;
}

void Elevator::elevator_movement(float change, float speed) {
    if (change == 0 || speed <= 0)
    {
        elevator.brake();
        return;
    }
    if (!movement_allowed(change))
    {
        elevator.brake();
        return;
    }
    if (speed > 127)
    {
        speed = 127;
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

void Elevator::set_voltage(double voltage) {
    if (voltage == 0)
    {
        elevator.move_voltage(0);
        return;
    }
    if (!movement_allowed(voltage))
    {
        elevator.move_voltage(0);
        return;
    }
    if (voltage > 12000)
    {
        voltage = 12000;
    }
    else if (voltage < -12000)
    {
        voltage = -12000;
    }
    elevator.move_voltage(voltage);
}