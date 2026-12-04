#include "../../include/helpers/particle.hpp"
#include "../../include/helpers/mcl.hpp"
#include <cmath>
#include <algorithm>

Particle Particle::copy() const {
    return *this;
}

void Particle::update_delta_noise(double delta[3]) {
    x += XY_NOISE * getDouble(-1, 1) + delta[0];
    y += XY_NOISE * getDouble(-1, 1) + delta[1];
    theta += THETA_NOISE * getDouble(-1, 1) + delta[2];
}

std::array<double, 3> Particle::expected_point(const Beam& beam) {
    gtheta = theta + beam.angle;
    return {x + beam.distance * std::cos(gtheta),
            y + beam.distance * std::sin(gtheta),
            gtheta};
}

double Particle::distance_to_wall(std::array<double, 3> point) {
    double c = std::cos(point[2]);
    double s = std::sin(point[2]);

    // Prevent division by zero when angle aligns with an axis
    if (std::abs(c) < 1e-9) c = (c < 0) ? -1e-9 : 1e-9;
    if (std::abs(s) < 1e-9) s = (s < 0) ? -1e-9 : 1e-9;

    return std::min({
        std::abs((point[0] - 72.0) / c),
        std::abs((point[0] + 72.0) / c),
        std::abs((point[1] - 72.0) / s),
        std::abs((point[1] + 72.0) / s)
    });
}

double Particle::gaussian(double x) {
    return GAUSSIAN_FACTOR * 
           std::exp(-0.5 * (x / GAUSSIAN_STDEV) * (x / GAUSSIAN_STDEV)) / 
           (GAUSSIAN_STDEV * std::sqrt(2.0 * pi));
}

void Particle::update_weight(const std::vector<Beam>& beams) {
    double sum = 0.0;
    for (const auto& beam : beams) {
        sum += gaussian(distance_to_wall(expected_point(beam)));
    }
    weight = sum;
}
