#pragma once

class Intake {
public:
    Intake();
    void moveForward(int velocity);
    void moveBackward(int velocity);
    void holdControl(bool in, bool out);
    void stop();
    bool isActive() const;
    void activate();
    void deactivate();
};