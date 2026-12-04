#include "helpers/particle.hpp"
#include "helpers/mcl.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

using namespace mcl_config;

void Particle::predict(double dFwd, double dTheta, double hMid, double dt) {
    const double dist = std::abs(dFwd);
    const double turn = std::abs(dTheta);

    double fwd  = dFwd + randn(std::sqrt(K_FWD  * dist + K_TURN * turn + K_IDLE * dt));
    double side =        randn(std::sqrt(K_SIDE * dist + K_TURN * turn + K_IDLE * dt));
    double h    = hMid + randn(HEADING_SD);

    x += fwd * std::sin(h) + side * std::cos(h);
    y += fwd * std::cos(h) - side * std::sin(h);

    const double lim = WALL - ROBOT_HALF;
    x = std::clamp(x, -lim, lim);
    y = std::clamp(y, -lim, lim);
}

static double rayToWall(double px, double py, double dx, double dy) {
    double best = std::numeric_limits<double>::infinity();
    if (dx >  1e-9) best = std::min(best, ( WALL - px) / dx);
    if (dx < -1e-9) best = std::min(best, (-WALL - px) / dx);
    if (dy >  1e-9) best = std::min(best, ( WALL - py) / dy);
    if (dy < -1e-9) best = std::min(best, (-WALL - py) / dy);
    return best;
}

double Particle::likelihood(const std::vector<Beam>& beams, double h) const {
    const double s = std::sin(h), c = std::cos(h);
    double w = 1.0;

    for (const Beam& b : beams) {
        if (!b.valid) continue;

        double sx = x + b.offX * c + b.offY * s;
        double sy = y - b.offX * s + b.offY * c;

        double a = h + b.angle;
        double expected = rayToWall(sx, sy, std::sin(a), std::cos(a));

        double sd  = SENSOR_SD_MIN + SENSOR_SD_PCT * expected;
        double err = (b.distance - expected) / sd;
        w *= std::exp(-0.5 * err * err) + OUTLIER_FLOOR;
    }
    return w;
}