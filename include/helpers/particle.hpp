#pragma once
#include <vector>
#include <array>

class Beam {
    public:
        double angle;
        double distance;
};

class Particle {
    public:
        Particle(double x = 0, double y = 0, double theta = 0, double weight = -1)
            : x(x), y(y), theta(theta), weight(weight) {}
        double x;
        double y;
        double theta;
        double weight;

        Particle copy() const;
        void update_delta_noise(double delta[3]);
        std::array<double, 3> expected_point(const Beam& beam);
        static double distance_to_wall(std::array<double, 3> point);
        static double gaussian(double x);
        void update_weight(const std::vector<Beam>& beams);

    private:
        double gx;
        double gy;
        double gtheta;
        double gweight;
};
