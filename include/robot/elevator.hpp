#pragma once
class Elevator {
  public:
    Elevator();
    void elevator_control(bool UP, bool DOWN);
    void elevator_movement(float change, float speed);
    double get_elevator_position();
    void set_voltage(double voltage);
  private:
    double setpoint;
    double previous_change;
    double change;
    double speed;
};
