#include "helpers/mcl.hpp"
#include <cmath>

void Mcl::set_pose(double x, double y, double spread) {
    for (auto& p : particles) {
        p.x = x + randu(-spread, spread);
        p.y = y + randu(-spread, spread);
        p.weight = 1.0 / particles.size();
    }
    est = {x, y};
    sd = spread;
}

void Mcl::predict(double dFwd, double dTheta, double hMid, double dt) {
    for (auto& p : particles) p.predict(dFwd, dTheta, hMid, dt);
    normalize_and_estimate();
}

bool Mcl::correct(const std::vector<Beam>& beams, double heading) {
    bool any = false;
    for (const auto& b : beams) any = any || b.valid;
    if (!any) return false;

    double total = 0;
    for (auto& p : particles) {
        p.weight *= p.likelihood(beams, heading);
        total += p.weight;
    }
    if (!(total > 1e-300)) {
        for (auto& p : particles) p.weight = 1.0 / particles.size();
        return false;
    }

    normalize_and_estimate();

    double sumSq = 0;
    for (const auto& p : particles) sumSq += p.weight * p.weight;
    if (1.0 / sumSq < particles.size() / 2.0) resample();
    return true;
}

void Mcl::normalize_and_estimate() {
    double total = 0;
    for (const auto& p : particles) total += p.weight;

    double mx = 0, my = 0;
    for (auto& p : particles) {
        p.weight /= total;
        mx += p.weight * p.x;
        my += p.weight * p.y;
    }

    double var = 0;
    for (const auto& p : particles)
        var += p.weight * ((p.x - mx) * (p.x - mx) + (p.y - my) * (p.y - my));

    est = {mx, my};
    sd = std::sqrt(var);
}

void Mcl::resample() {
    const int n = particles.size();
    const double step = 1.0 / n;
    std::vector<Particle> out;
    out.reserve(n);

    double target = randu(0.0, step);
    double cumulative = particles[0].weight;
    int i = 0;
    for (int m = 0; m < n; m++) {
        while (target > cumulative && i < n - 1) cumulative += particles[++i].weight;
        out.push_back(particles[i]);
        out.back().weight = step;
        target += step;
    }
    particles = std::move(out);
}