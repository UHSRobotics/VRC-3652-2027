#include "helpers/mcl_task.hpp"
#include "globals.hpp"
#include <cmath>
#include <vector>

struct SensorMount { pros::Distance* sensor; double offX, offY, angleDeg; };

static SensorMount mounts[] = {
    {&distLeft,  -6.0,  0.0, -90},
    {&distRight,  6.0,  0.0,  90},
    {&distBack,   0.0, -6.5, 180},
};

static std::vector<Beam> readBeams() {
    std::vector<Beam> beams;
    for (auto& m : mounts) {
        Beam b;
        b.offX = m.offX;
        b.offY = m.offY;
        b.angle = m.angleDeg * mcl_config::PI / 180.0;

        int32_t mm = m.sensor->get();
        bool ok = mm != PROS_ERR && mm > 20 && mm < 2000;
        if (ok && mm > 200) ok = m.sensor->get_confidence() > 30;
        if (ok) { b.distance = mm / 25.4; b.valid = true; }
        beams.push_back(b);
    }
    return beams;
}

Mcl mcl;
bool mclApplyCorrections = false;
static pros::Mutex mclMutex;
static bool resyncMcl = false;


void startMcl() {
    static pros::Task task([] {
        lemlib::Pose last = chassis.getPose(true);
        uint32_t lastTime = pros::millis();
        uint32_t lastSense = lastTime;
        double moved = 0, turned = 0;

        while (true) {
            pros::delay(20);
            mclMutex.take();

            lemlib::Pose now = chassis.getPose(true);
            uint32_t t = pros::millis();

            if (resyncMcl) {
                resyncMcl = false;
                last = now; lastTime = t;
                mclMutex.give();
                continue;
            }

            double dx = now.x - last.x, dy = now.y - last.y;
            double dTheta = now.theta - last.theta;
            double hMid = last.theta + dTheta / 2.0;
            double dFwd = dx * std::sin(hMid) + dy * std::cos(hMid);
            double dt = (t - lastTime) / 1000.0;

            mcl.predict(dFwd, dTheta, hMid, dt);
            moved += std::abs(dFwd);
            turned += std::abs(dTheta);

            double ex = 0, ey = 0;
            if (moved > 1.0 || turned > 0.1 || t - lastSense > 250) {
                mcl.correct(readBeams(), now.theta);
                moved = turned = 0;
                lastSense = t;

                auto est = mcl.estimate();
                ex = est[0] - now.x;
                ey = est[1] - now.y;
                bool confident = mcl.spread() < 1.5;
                bool worthIt = std::hypot(ex, ey) > 0.75;
                if (mclApplyCorrections && confident && worthIt) {
                    double gain = chassis.isInMotion() ? 0.25 : 1.0;
                    ex *= gain; ey *= gain;
                    lemlib::Pose cur = chassis.getPose(true);
                    chassis.setPose(cur.x + ex, cur.y + ey, cur.theta, true);
                } else {
                    ex = ey = 0;
                }
            }

            last = {now.x + ex, now.y + ey, now.theta};
            lastTime = t;
            mclMutex.give();
        }
    });
}

void setRobotPose(double x, double y, double headingDeg) {
    mclMutex.take();
    chassis.setPose(x, y, headingDeg);
    mcl.set_pose(x, y, 1.5);
    resyncMcl = true;
    mclMutex.give();
}