#pragma once
#include "helpers/mcl.hpp"

extern Mcl mcl;
extern bool mclApplyCorrections;

void startMcl();
void setRobotPose(double x, double y, double headingDeg);