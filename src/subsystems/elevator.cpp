#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"
#include <cmath>

Elevator::Elevator() {
    setpoint.store(0.0);
    speed = 0.0;
}

void Elevator::init() {
    elevator.set_brake_modes(HOLD);
    elevator.brake();

    elevator_devices::rotation_sensor.reset_position();
    set_setpoint(get_elevator_height());
    static pros::Task elevatorTask([this]() {
        while (true) {
            elevator_movement();
            pros::delay(20);
        }
    });
}

void Elevator::set_setpoint(double new_setpoint) {
    if (new_setpoint > elevator_config::maximum_height)
    {
        new_setpoint = elevator_config::maximum_height;
    }
    else if (new_setpoint < elevator_config::minimum_height)
    {
        new_setpoint = elevator_config::minimum_height;
    }

    setpoint.store(new_setpoint);
}

void Elevator::elevator_control(bool UP, bool DOWN) {
    if (UP)
    {
        set_setpoint(setpoint.load() + 1.0);
    }
    else if (DOWN)
    {
        set_setpoint(setpoint.load() - 1.0);
    }
}

double Elevator::get_elevator_position() {
    return elevator_devices::rotation_sensor.get_position() / 100.0;
}

double Elevator::get_elevator_height() {
    return get_elevator_position() * elevator_config::height_conversion_factor;
}

void Elevator::set_voltage(double voltage) {
    elevator.move_voltage(voltage);
}

void Elevator::elevator_movement() {
    double target = setpoint.load();
    double elevator_height = get_elevator_height();
    double error = target - elevator_height;
    if (std::abs(error) <= elevator_config::margin_of_error)
    {
        elevator.brake();
        return;
    }
    double kP = 15.0;
    double min_power = 20.0;
    double calculated_speed = std::abs(error) * kP;
    if (calculated_speed < min_power)
    {
        calculated_speed = min_power;
    }

    if (calculated_speed > 127)
    {
        calculated_speed = 127;
    }

    speed = (error < 0) ? -calculated_speed : calculated_speed;

    elevator.move(speed);
}