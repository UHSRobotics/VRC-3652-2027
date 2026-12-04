#pragma once
class Elevator {
  public:
    Elevator();
    void init();
    void elevator_control(bool UP, bool DOWN);
    void elevator_movement(float change, float speed);
    double get_elevator_position();
    void set_voltage(double voltage);
  private:
    bool movement_allowed(double direction);
    double change;
    double speed;
    bool initialized;
};