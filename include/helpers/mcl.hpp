#pragma once

#include "./particle.hpp"
#include <random>
#include <vector>
#include <array>

constexpr int    N_Particles = 100;
constexpr double GAUSSIAN_STDEV = 1;
constexpr double GAUSSIAN_FACTOR = 1;
constexpr double THETA_NOISE = 2.0;
constexpr double XY_NOISE = 1.0;
constexpr double pi = 3.14159265358979323846;

inline std::mt19937& getEngine() {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 engine(rd());
    return engine;
}

inline double getDouble(double min, double max) {
    std::uniform_real_distribution<double> dist(min, max);
    return dist(getEngine());
}

class Mcl {
    public:
        Mcl();
        Mcl(double start_x, double start_y, double start_theta, 
            double pos_spread = XY_NOISE, double theta_spread = THETA_NOISE);
        void set_pose(double start_x, double start_y, double start_theta, 
                      double pos_spread = XY_NOISE, double theta_spread = THETA_NOISE);
        std::array<double, 3> run(const std::vector<Beam>& beams, double delta[3]);
        void update_step(double delta[3]);
        void resample_step(const std::vector<Beam>& beams);
    private:
        std::vector<Particle> particles;
        std::array<double, 3> average_pose; 
        double sum;
        std::vector<double> sum_weights;
        double random_offset;
};
