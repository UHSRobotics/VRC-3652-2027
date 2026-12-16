#include "../../include/robot/elevator.hpp"
#include "../../include/globals.hpp"

Elevator::Elevator() {
    setpoint = 0.0;
    speed = 0.0;
    elevator.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position_all();
    dir = 0.0;

    pros::Task elevatorTask([this]() {
        while (true) {
            elevator_movement();
            pros::delay(20);
        }
    });
}

void Elevator::set_setpoint(double new_setpoint) {
    setpoint.store(new_setpoint); // Store the new setpoint atomically
}


void Elevator::elevator_control(bool UP, bool DOWN) {
    if (UP) {
        if(dir == -1){
            set_setpoint(get_elevator_height());
        }
        dir = 1;
        set_setpoint(setpoint.load() + 0.75); // Load the current setpoint, increment by 1, and store it back atomically
    } else if (DOWN) {
        if(dir == 1){
            set_setpoint(get_elevator_height());
        }
        dir=-1;
        set_setpoint(setpoint.load() - 0.75); // Load the current setpoint, decrement by 1, and store it back atomically
    }
}

double Elevator::get_elevator_position(){
    return elevator.get_position(0);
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
    double kP = 17.0;

    //minimum power to overcome gravity and friction, so the elevator doesn't stall when close to the target
    double min_power = 10.0;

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

void Elevator::set_control_mode(ControlMode mode) {
    if (control_mode == mode)
        return;
    if (mode == driver || mode == vision)
    {
        double height = get_elevator_height();

        if (std::isfinite(height))
            set_setpoint(height);
    }
    dir = 0;
    control_mode = mode;
}

Elevator::ControlMode Elevator::get_control_mode() const {
    return control_mode;
}