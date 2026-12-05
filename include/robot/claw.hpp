#pragma once
class Claw {
  public:
    Claw();
    void claw_extension(bool extension);
    void toggle();
  private:
    bool is_closed;
};