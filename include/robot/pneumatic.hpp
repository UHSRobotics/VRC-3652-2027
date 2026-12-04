#pragma once
class Pneumatic {
  public:
    Pneumatic();
    void claw_extension(bool extension);
    void toggle();
  private:
    bool is_closed;
};