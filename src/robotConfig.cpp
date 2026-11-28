#include "robotConfig.h"

motor RF1 = motor(PORT1, ratio6_1, motorDirection);
motor RF2 = motor(PORT1, ratio6_1, !motorDirection);
motor_group RF = motor_group(RF1, RF2);

motor LF1 = motor(PORT1, ratio6_1, motorDirection);
motor LF2 = motor(PORT1, ratio6_1, !motorDirection);
motor_group LF = motor_group(LF1, LF2);

motor RB1 = motor(PORT1, ratio6_1, motorDirection);
motor RB2 = motor(PORT1, ratio6_1, !motorDirection);
motor_group RB = motor_group(RB1, RB2);

motor LB1 = motor(PORT1, ratio6_1, motorDirection);
motor LB2 = motor(PORT1, ratio6_1, !motorDirection);
motor_group LB = motor_group(LB1, LB2);