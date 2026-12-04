#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {
    setpoint = 0.0;
    speed = 0.0;
    elevator.set_brake_modes(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position();

    pros::Task elevatorTask([this]() {
        while (true) {
            elevator_movement();
            pros::delay(20);
        }
    });
}

void Elevator::elevator_control(bool UP, bool DOWN) {
    if (UP) {
        double current = setpoint.load(); // Get the current setpoint via atomic load
        setpoint.store(current + 1.0); // Store the new setpoint via atomic store, 
                                       //increasing by 1 unit since last load
    } else if (DOWN) {
        double current = setpoint.load(); // Get the current setpoint via atomic load
        setpoint.store(current - 1.0); // Store the new setpoint via atomic store, 
                                       // decreasing by 1 unit since last load
    }
}

double Elevator::get_elevator_position(){
    return elevator_right.get_position();
}

double Elevator::get_elevator_height(){
    return get_elevator_position() / elevator_config::height_conversion_factor;
}

void Elevator::set_voltage(double voltage){
    elevator.move_voltage(voltage*1000);
}

void Elevator::elevator_movement(){
    double target = setpoint.load(); // Load the current setpoint atomically

    //clamp `target`
    if (target > elevator_config::maximum_height){
        target = elevator_config::maximum_height;
        setpoint.store(target); // Store the clamped value back to setpoint
    }
    else if (target < elevator_config::minimum_height){
        target = elevator_config::minimum_height;
        setpoint.store(target); // Store the clamped value back to setpoint
    }

    //get elevator real height in inches
    double elevator_height = get_elevator_height();

    //measures error(delta)
    double error = target - elevator_height;

    //sees if elevator is within margin of error of target, if so, brake and return
    if (std::abs(error) < elevator_config::margin_of_error) {
        elevator.brake();
        return;
    }

    //kP for initial power, so the elevator moves faster when further away from the target, and slower when closer to the target
    double kP = 15.0; //TODO: tune kP for optimal movement curve

    //minimum power to overcome gravity and friction, so the elevator doesn't stall when close to the target
    double min_power = 20.0; //TODO: tune min_power for necessary power to overcome gravity and friction

    //tells elevator to move with factor of `speed` based on direction
    double calculated_speed = (std::abs(error) * kP);

    //clamp speed between 127 and -127, accepted range for .move()
    if (calculated_speed < min_power) calculated_speed = min_power;
    if (calculated_speed > 127) calculated_speed = 127;

    //set speed based on direction of error
    speed = (error < 0) ? -calculated_speed : calculated_speed;

    //moves elevator based on speed
    elevator.move(speed);
}