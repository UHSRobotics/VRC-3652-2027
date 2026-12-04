#include "../../include/helpers/mcl.hpp"
#include "../../include/helpers/particle.hpp"
#include <vector>
#include <array>
#include <cmath>

// Default constructor delegates to the parameterized one at (0, 0, 0) with 0 spread
Mcl::Mcl() : Mcl(0.0, 0.0, 0.0, 0.0, 0.0) {}

Mcl::Mcl(double start_x, double start_y, double start_theta, 
         double pos_spread, double theta_spread) {
    particles.resize(N_Particles);
    sum = 0.0;
    random_offset = 0.0;
    set_pose(start_x, start_y, start_theta, pos_spread, theta_spread);
}

void Mcl::set_pose(double start_x, double start_y, double start_theta, 
                   double pos_spread, double theta_spread) {
    for (auto& particle : particles) {
        particle.x = start_x + getDouble(-pos_spread, pos_spread);
        particle.y = start_y + getDouble(-pos_spread, pos_spread);
        particle.theta = start_theta + getDouble(-theta_spread, theta_spread);
        particle.weight = 1.0 / N_Particles;
    }
    average_pose = {start_x, start_y, start_theta};
}



std::array<double, 3> Mcl::run(const std::vector<Beam>& beams, double delta[3]) {
    update_step(delta);
    resample_step(beams);
    return average_pose;
}

void Mcl::update_step(double delta[3]) {
    for (auto& particle : particles) {
        particle.update_delta_noise(delta);
    }
}

void Mcl::resample_step(const std::vector<Beam>& beams) {
    for (auto& particle : particles) {
        particle.update_weight(beams);
    }

    sum = 0.0;
    sum_weights.clear();
    sum_weights.reserve(N_Particles);

    for (const auto& particle : particles) {
        sum += particle.weight;
        sum_weights.push_back(sum);
    }

    if (sum > 1e-12) {
        random_offset = getDouble(0.0, 1.0) / N_Particles;
        std::vector<Particle> new_particles;
        new_particles.reserve(N_Particles);

        int idx = 0;
        for (int i = 0; i < N_Particles; i++) {
            double target = (random_offset + static_cast<double>(i) / N_Particles) * sum;
            while (idx < N_Particles - 1 && sum_weights[idx] < target) {
                idx++;
            }
            new_particles.push_back(particles[idx]);
        }
        particles = std::move(new_particles);
    }

    double sum_x = 0.0;
    double sum_y = 0.0;
    double sum_sin = 0.0;
    double sum_cos = 0.0;

    for (const auto& particle : particles) {
        sum_x += particle.x;
        sum_y += particle.y;
        sum_sin += std::sin(particle.theta);
        sum_cos += std::cos(particle.theta);
    }

    average_pose = {
        sum_x / N_Particles,
        sum_y / N_Particles,
        std::atan2(sum_sin, sum_cos)
    };
}
