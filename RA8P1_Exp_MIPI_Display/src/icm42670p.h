#ifndef ICM42670P_H
#define ICM42670P_H

#include "bsp_api.h"

/* Returns the observed WHO_AM_I byte when the identity register can be read. */
fsp_err_t icm42670p_init(uint8_t * id);

/* X, Y, Z in tenths of a degree/second; FSP_ERR_INVALID_DATA means not ready. */
fsp_err_t icm42670p_read_rates(int rate[3]);

typedef struct
{
    int accel_mg[3];
    int rate_tenths[3];
} icm42670p_motion_t;

/* One burst for both XYZ vectors: milli-g and tenths of a degree/second. */
fsp_err_t icm42670p_read_motion(icm42670p_motion_t * sample);

#endif
