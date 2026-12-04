#pragma once
#include "particle.hpp"
#include <array>
#include <random>
#include <vector>

namespace mcl_config {
    constexpr double PI            = 3.14159265358979323846;
    constexpr int    N_PARTICLES   = 200;
    constexpr double WALL          = 70.2;  //centre to inner wall
    constexpr double ROBOT_HALF    = 7.0;   // robot center can't get closer than this to a wall

    constexpr double K_FWD         = 0.05;  // per inch driven
    constexpr double K_SIDE        = 0.02;  // per inch driven, sideways
    constexpr double K_TURN        = 0.30;  // per radian turned
    constexpr double K_IDLE        = 0.02;  // per second, always
    constexpr double HEADING_SD    = 0.01;  // IMU HEADING ERROR

    // Sensor model
    constexpr double SENSOR_SD_MIN = 0.75;  // inches
    constexpr double SENSOR_SD_PCT = 0.05;  // +5% of the expected distance
    constexpr double OUTLIER_FLOOR = 0.05;  // chance a beam hit a robot or game element
}

inline std::mt19937& rng() { static std::mt19937 engine(3652); return engine; }

inline double randn(double sd) {
    if (sd <= 0) return 0;
    std::normal_distribution<double> d(0.0, sd);
    return d(rng());
}

inline double randu(double lo, double hi) {
    std::uniform_real_distribution<double> d(lo, hi);
    return d(rng());
}

class Mcl {
public:
    void set_pose(double x, double y, double spread = 1.5);
    void predict(double dFwd, double dTheta, double headingMid, double dt);
    bool correct(const std::vector<Beam>& beams, double heading);

    std::array<double, 2> estimate() const { return est; }
    double spread() const { return sd; }
    void start_mcl();

private:
    std::vector<Particle> particles = std::vector<Particle>(mcl_config::N_PARTICLES);
    std::array<double, 2> est{0, 0};
    double sd = 0;

    void normalize_and_estimate();
    void resample();
};