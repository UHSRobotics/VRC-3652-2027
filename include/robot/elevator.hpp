#pragma once
#include <atomic>
class Elevator {
  public:
    Elevator();
    void init();
    void elevator_control(bool UP, bool DOWN);
    void set_setpoint(double new_setpoint);
    double get_elevator_position();
    double get_elevator_height();
    void set_voltage(double voltage);
  private:
    void elevator_movement();
    std::atomic<double> setpoint;
    double speed;
};