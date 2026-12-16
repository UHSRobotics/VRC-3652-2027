#pragma once
#include <atomic>

class Elevator {
  public:
    Elevator();
    enum ControlMode { driver, vision, auton };
    void set_control_mode(ControlMode mode);
    ControlMode get_control_mode() const;
    void elevator_control(bool UP, bool DOWN);
    void set_setpoint(double new_setpoint);
    double get_elevator_position();
    double get_elevator_height();
    void set_voltage(double voltage);
  private:
    ControlMode control_mode = driver;
    void elevator_movement();
    std::atomic<double> setpoint;
    double speed;
    int dir;
};

