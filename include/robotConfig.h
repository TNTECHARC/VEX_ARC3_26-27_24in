#pragma once
#include "vex.h"

using namespace vex;
/*
GREEN Cartridges
Intake
2 Motors: Robots right true
          Robots left false

Rear Sort
1 Motor: Keep Orientation False, Switch Orientation True

Lift
2 Motors: Robot Right true to lift
          Robot Left false to lift
*/

bool motorDirection = true;

extern motor RF1;
extern motor RF2;
extern motor_group RF;

extern motor LF1;
extern motor LF2;
extern motor_group LF;

extern motor RB1;
extern motor RB2;
extern motor_group RB;

extern motor LB1;
extern motor LB2;
extern motor_group LB;

extern motor intakeR;
extern motor intakeL;
extern motor_group intake;

extern motor sort;

extern motor liftR;
extern motor liftL;
extern motor_group lift;