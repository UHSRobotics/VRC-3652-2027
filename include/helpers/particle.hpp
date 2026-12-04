#pragma once
#include <vector>

struct Beam {
    double offX = 0;
    double offY = 0;
    double angle = 0;
    double distance = 0;
    bool   valid = false;
};

struct Particle {
    double x = 0;
    double y = 0;
    double weight = 1;

    void predict(double dFwd, double dTheta, double headingMid, double dt);
    double likelihood(const std::vector<Beam>& beams, double heading) const;
};