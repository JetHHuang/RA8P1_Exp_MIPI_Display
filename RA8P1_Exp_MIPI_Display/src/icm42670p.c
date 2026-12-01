#include "icm42670p.h"
#include "r_ioport.h"

/* SW400: 1-2 (SDA/P401) and 4-5 (SCL/P400). AD0 is strapped low. */
#define GYRO_SDA BSP_IO_PORT_04_PIN_01
#define GYRO_SCL BSP_IO_PORT_04_PIN_00
enum { GYRO_ADDR = 0x68, ACCEL_X1 = 0x0B, GYRO_X1 = 0x11, GYRO_PWR = 0x1F, GYRO_CFG = 0x20, ACCEL_CFG = 0x21,
       GYRO_INTF = 0x35, GYRO_WHO = 0x75, GYRO_ID = 0x67 };

/* Software I2C: drive only low; release to input for a high level. */
static void gyro_line(bsp_io_port_pin_t pin, bool release)
{
    R_BSP_PinCfg(pin, release ? IOPORT_CFG_PULLUP_ENABLE : IOPORT_CFG_PORT_DIRECTION_OUTPUT);
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_MICROSECONDS);
}

static fsp_err_t gyro_clock_high(void)
{
    gyro_line(GYRO_SCL, true);
    for (unsigned int us = 0; us < 1000U; ++us)
    {
        if (R_BSP_PinRead(GYRO_SCL)) { return FSP_SUCCESS; }
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);
    }
    return FSP_ERR_TIMEOUT;
}

static fsp_err_t gyro_start(void)
{
    gyro_line(GYRO_SDA, true);
    fsp_err_t err = gyro_clock_high();
    if (err != FSP_SUCCESS) { return err; }
    if (!R_BSP_PinRead(GYRO_SDA)) { return FSP_ERR_IN_USE; }
    gyro_line(GYRO_SDA, false);
    gyro_line(GYRO_SCL, false);
    return FSP_SUCCESS;
}

static fsp_err_t gyro_bit(bool release, bool * sampled)
{
    gyro_line(GYRO_SDA, release);
    fsp_err_t err = gyro_clock_high();
    if (err != FSP_SUCCESS) { return err; }
    *sampled = R_BSP_PinRead(GYRO_SDA) != 0U;
    gyro_line(GYRO_SCL, false);
    return FSP_SUCCESS;
}

static fsp_err_t gyro_send(uint8_t byte)
{
    bool high;
    for (unsigned int mask = 0x80; mask; mask >>= 1)
    {
        fsp_err_t err = gyro_bit((byte & mask) != 0U, &high);
        if (err != FSP_SUCCESS) { return err; }
    }
    fsp_err_t err = gyro_bit(true, &high);
    if (err != FSP_SUCCESS) { return err; }
    return high ? FSP_ERR_NOT_FOUND : FSP_SUCCESS;
}

static fsp_err_t gyro_transfer(uint8_t reg, uint8_t * data, unsigned int count, bool read)
{
    R_BSP_PinAccessEnable();
    fsp_err_t err = gyro_start();
    bool started = err == FSP_SUCCESS;
    if (started) { err = gyro_send(GYRO_ADDR << 1); }
    if (err == FSP_SUCCESS) { err = gyro_send(reg); }
    if (read && err == FSP_SUCCESS)
    {
        err = gyro_start();
        if (err == FSP_SUCCESS) { err = gyro_send((GYRO_ADDR << 1) | 1); }
    }
    for (unsigned int i = 0; i < count && err == FSP_SUCCESS; ++i)
    {
        if (!read) { err = gyro_send(data[i]); continue; }
        unsigned int byte = 0;
        bool high;
        for (unsigned int bit = 0; bit < 8; ++bit)
        {
            err = gyro_bit(true, &high);
            if (err != FSP_SUCCESS) { break; }
            byte = (byte << 1) | (unsigned int) high;
        }
        if (err == FSP_SUCCESS)
        {
            data[i] = (uint8_t) byte;
            err = gyro_bit(i + 1U == count, &high);  /* NACK the final byte. */
        }
    }
    if (started)
    {
        gyro_line(GYRO_SCL, false);
        gyro_line(GYRO_SDA, false);
        fsp_err_t stop = gyro_clock_high();
        gyro_line(GYRO_SDA, true);
        if (err == FSP_SUCCESS) { err = stop; }
    }
    R_BSP_PinAccessDisable();
    return err;
}

fsp_err_t icm42670p_init(uint8_t * id)
{
    if (!id) { return FSP_ERR_INVALID_POINTER; }
    fsp_err_t err = gyro_transfer(GYRO_WHO, id, 1, true);
    if (err != FSP_SUCCESS) { return err; }
    if (*id != GYRO_ID) { return FSP_ERR_INVALID_HW_CONDITION; }
    uint8_t cfg;
    err = gyro_transfer(GYRO_INTF, &cfg, 1, true);
    if (err != FSP_SUCCESS) { return err; }
    cfg |= 0x10; /* Big-endian sensor registers. */
    err = gyro_transfer(GYRO_INTF, &cfg, 1, false);
    if (err != FSP_SUCCESS) { return err; }
    cfg = 0x69; /* +/-250 deg/s, 100 Hz */
    err = gyro_transfer(GYRO_CFG, &cfg, 1, false);
    if (err != FSP_SUCCESS) { return err; }
    cfg = 0x69; /* +/-2 g, 100 Hz */
    err = gyro_transfer(ACCEL_CFG, &cfg, 1, false);
    if (err != FSP_SUCCESS) { return err; }
    cfg = 0x0F; /* Gyroscope and accelerometer both in low-noise mode. */
    err = gyro_transfer(GYRO_PWR, &cfg, 1, false);
    if (err == FSP_SUCCESS) { R_BSP_SoftwareDelay(50, BSP_DELAY_UNITS_MILLISECONDS); }
    return err;
}

static fsp_err_t decode_axes(const uint8_t data[6], int scale, int axes[3])
{
    int16_t raw[3];
    for (unsigned int i = 0; i < 3; ++i)
    {
        raw[i] = (int16_t) (((uint16_t) data[2U * i] << 8) | data[2U * i + 1U]);
        if (raw[i] == INT16_MIN) { return FSP_ERR_INVALID_DATA; }
    }
    for (unsigned int i = 0; i < 3; ++i) { axes[i] = raw[i] * scale / 32768; }
    return FSP_SUCCESS;
}

fsp_err_t icm42670p_read_rates(int rate[3])
{
    if (!rate) { return FSP_ERR_INVALID_POINTER; }
    uint8_t data[6];
    fsp_err_t err = gyro_transfer(GYRO_X1, data, sizeof(data), true);
    return err == FSP_SUCCESS ? decode_axes(data, 2500, rate) : err;
}

fsp_err_t icm42670p_read_motion(icm42670p_motion_t * sample)
{
    if (!sample) { return FSP_ERR_INVALID_POINTER; }
    uint8_t data[12];
    fsp_err_t err = gyro_transfer(ACCEL_X1, data, sizeof(data), true);
    if (err != FSP_SUCCESS) { return err; }
    icm42670p_motion_t result;
    err = decode_axes(data, 2000, result.accel_mg);
    if (err != FSP_SUCCESS) { return err; }
    err = decode_axes(data + 6, 2500, result.rate_tenths);
    if (err == FSP_SUCCESS) { *sample = result; }
    return err;
}
