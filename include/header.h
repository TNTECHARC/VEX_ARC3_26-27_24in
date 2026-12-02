#pragma once
#include "vex.h"
#include "Odometry.h"

using namespace vex;

double changeEncoder(double position2, double position1);
double angleChange(double deltaLeft, double deltaRight, double distance, double stateArray[]);
double distanceChange(double deltaLeft, double deltaRight, double radius);