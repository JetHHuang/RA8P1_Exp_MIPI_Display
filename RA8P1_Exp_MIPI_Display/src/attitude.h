#ifndef ATTITUDE_H
#define ATTITUDE_H

#include "icm42670p.h"

typedef struct
{
    unsigned int count;
    int sum_rate[3], sum_accel[3];
    float bias[3], q[4];
} attitude_t;

/* Returns false until a continuous stationary window establishes bias and tilt. */
bool attitude_step(attitude_t * state, const icm42670p_motion_t * sample, float dt);

#endif
