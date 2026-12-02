#pragma once
#pragma once

class Elevator {
  public:
    Elevator();
    void elevator_movement(float change, float speed);
    void elevator_control(bool UP, bool DOWN);
  private:
      float setpoint;
      float previous_change;
};