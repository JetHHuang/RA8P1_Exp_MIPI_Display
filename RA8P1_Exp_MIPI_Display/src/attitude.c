#include "attitude.h"
#include <math.h>

enum { CAL_SAMPLES = 60 };

/* Start with zero relative heading and the measured gravity vector in body coordinates. */
static void seed_tilt(float q[4], const int sum[3])
{
    float ax = (float)sum[0], ay = (float)sum[1], az = (float)sum[2];
    float n = sqrtf(ax*ax + ay*ay + az*az);
    ax /= n; ay /= n; az /= n;
    if (az >= 0)
    {
        q[0] = sqrtf((1 + az) * 0.5f);
        q[1] = ay / (2*q[0]); q[2] = -ax / (2*q[0]); q[3] = 0;
    }
    else
    {
        q[1] = sqrtf((1 - az) * 0.5f);
        q[0] = ay / (2*q[1]); q[2] = 0; q[3] = ax / (2*q[1]);
    }
}

bool attitude_step(attitude_t * s, const icm42670p_motion_t * sample, float dt)
{
    float ax = (float)sample->accel_mg[0], ay = (float)sample->accel_mg[1], az = (float)sample->accel_mg[2];
    float a = sqrtf(ax*ax + ay*ay + az*az);
    if (s->count < CAL_SAMPLES)
    {
        bool still = a >= 900 && a <= 1100;
        if (dt <= 0) { s->count = 0; } /* Missing samples break the calibration window. */
        for (unsigned int i = 0; i < 3; ++i)
        {
            int r = sample->rate_tenths[i], g = sample->accel_mg[i];
            if (r < -30 || r > 30) { still = false; }
            if (s->count)
            {
                int dr = r - s->sum_rate[i] / (int)s->count;
                int dg = g - s->sum_accel[i] / (int)s->count;
                if (dr < -6 || dr > 6 || dg < -35 || dg > 35) { still = false; }
            }
        }
        if (!still) { s->count = 0; return false; }
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (!s->count) { s->sum_rate[i] = 0; s->sum_accel[i] = 0; }
            s->sum_rate[i] += sample->rate_tenths[i];
            s->sum_accel[i] += sample->accel_mg[i];
        }
        if (++s->count < CAL_SAMPLES) { return false; }
        for (unsigned int i = 0; i < 3; ++i) { s->bias[i] = (float)s->sum_rate[i] / (float)CAL_SAMPLES; }
        seed_tilt(s->q, s->sum_accel);
        return true;
    }
    float * q = s->q;
    float w = q[0], x = q[1], y = q[2], z = q[3];
    float gx = (float)sample->rate_tenths[0] - s->bias[0];
    float gy = (float)sample->rate_tenths[1] - s->bias[1];
    float gz = (float)sample->rate_tenths[2] - s->bias[2];
    float vx = 2*(x*z-w*y), vy = 2*(y*z+w*x), vz = 1-2*(x*x+y*y);
    /* Hold only when both angular speed and gravity agree with a stationary pose. */
    if (a >= 950 && a <= 1050 && gx*gx+gy*gy+gz*gz <= 9 &&
        ax*vx+ay*vy+az*vz > 0.999f*a) { return true; }
    gx *= 0.00174532925f; gy *= 0.00174532925f; gz *= 0.00174532925f;
    if (a > 800 && a < 1200)
    {
        gx += 2*(ay*vz-az*vy)/a;
        gy += 2*(az*vx-ax*vz)/a;
        gz += 2*(ax*vy-ay*vx)/a;
    }
    float h = 0.5f * dt;
    q[0] = w + h*(-x*gx-y*gy-z*gz);
    q[1] = x + h*( w*gx+y*gz-z*gy);
    q[2] = y + h*( w*gy+z*gx-x*gz);
    q[3] = z + h*( w*gz+x*gy-y*gx);
    float norm = sqrtf(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);
    for (unsigned int i = 0; i < 4; ++i) { q[i] /= norm; }
    return true;
}
