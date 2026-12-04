#include "bmp280.h"

/* Your existing bare-metal I2C driver. Adjust prototypes if yours differ:
 *   void I2C1_byteRead (char saddr, char maddr, char *data);
 *   void I2C1_burstRead(char saddr, char maddr, int n, char *data);
 *   void I2C1_burstWrite(char saddr, char maddr, int n, char *data);
 */
#include "i2c.h"

/* Calibration coefficients (read once from the sensor in init) */
static uint16_t dig_T1;
static int16_t  dig_T2, dig_T3;
static uint16_t dig_P1;
static int16_t  dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;

/* Shared between temperature and pressure compensation */
static int32_t t_fine;

/* ---------------- Low-level ---------------- */

uint8_t bmp280_read_reg(uint8_t reg)
{
    char val = 0;
    I2C1_byteRead(BMP280_DEVICE_ADDR, (char)reg, &val);
    return (uint8_t)val;
}

void bmp280_write_reg(uint8_t reg, uint8_t value)
{
    char tx[1];
    tx[0] = (char)value;
    I2C1_burstWrite(BMP280_DEVICE_ADDR, (char)reg, 1, tx);
}

static void bmp280_read_burst(uint8_t reg, uint8_t *buf, int n)
{
    I2C1_burstRead(BMP280_DEVICE_ADDR, (char)reg, n, (char *)buf);
}

/* Small blocking delay for reset (~2 ms needed). Replace with your
 * SysTick/timer delay if you have one. */
static void bmp280_delay(volatile uint32_t count)
{
    while (count--) { __asm volatile ("nop"); }
}

/* ---------------- Calibration ---------------- */

static void bmp280_read_calibration(void)
{
    uint8_t c[BMP280_CALIB_LEN];

    bmp280_read_burst(BMP280_CALIB_START_R, c, BMP280_CALIB_LEN);

    /* Little-endian: LSB first */
    dig_T1 = (uint16_t)((c[1]  << 8) | c[0]);
    dig_T2 = (int16_t) ((c[3]  << 8) | c[2]);
    dig_T3 = (int16_t) ((c[5]  << 8) | c[4]);

    dig_P1 = (uint16_t)((c[7]  << 8) | c[6]);
    dig_P2 = (int16_t) ((c[9]  << 8) | c[8]);
    dig_P3 = (int16_t) ((c[11] << 8) | c[10]);
    dig_P4 = (int16_t) ((c[13] << 8) | c[12]);
    dig_P5 = (int16_t) ((c[15] << 8) | c[14]);
    dig_P6 = (int16_t) ((c[17] << 8) | c[16]);
    dig_P7 = (int16_t) ((c[19] << 8) | c[18]);
    dig_P8 = (int16_t) ((c[21] << 8) | c[20]);
    dig_P9 = (int16_t) ((c[23] << 8) | c[22]);
}

/* ---------------- Compensation (from Bosch datasheet) ---------------- */

/* Returns temperature in 0.01 degC. Also sets t_fine. */
static int32_t bmp280_compensate_T(int32_t adc_T)
{
    int32_t var1, var2;

    var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)dig_T1)) *
              ((adc_T >> 4) - ((int32_t)dig_T1))) >> 12) *
            ((int32_t)dig_T3)) >> 14;

    t_fine = var1 + var2;
    return (t_fine * 5 + 128) >> 8;
}

/* Returns pressure in Q24.8 format (Pa * 256). Needs t_fine first. */
static uint32_t bmp280_compensate_P(int32_t adc_P)
{
    int64_t var1, var2, p;

    var1 = ((int64_t)t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)dig_P6;
    var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);
    var2 = var2 + (((int64_t)dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dig_P3) >> 8) +
           ((var1 * (int64_t)dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dig_P1) >> 33;

    if (var1 == 0) {
        return 0;   /* avoid divide by zero */
    }

    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dig_P8) * p) >> 19;
    p = ((p + var1 + var2) >> 8) + (((int64_t)dig_P7) << 4);

    return (uint32_t)p;
}

/* ---------------- Public API ---------------- */

int8_t bmp280_init(void)
{
    /* Soft reset, wait for NVM copy to finish */
    bmp280_write_reg(BMP280_RESET_R, BMP280_RESET_CMD);
    bmp280_delay(200000);
    while (bmp280_read_reg(BMP280_STATUS_R) & BMP280_STATUS_IM_UPDATE) { }

    /* Verify chip ID */
    if (bmp280_read_reg(BMP280_ID_R) != BMP280_CHIP_ID) {
        return BMP280_ERR_ID;
    }

    bmp280_read_calibration();

    /* config must be written while in sleep mode (it is, after reset) */
    bmp280_write_reg(BMP280_CONFIG_R,
                     BMP280_CONFIG(BMP280_STANDBY_0_5_MS, BMP280_FILTER_16));

    /* temp x2, pressure x16, normal mode -> starts measuring */
    bmp280_write_reg(BMP280_CTRL_MEAS_R,
                     BMP280_CTRL_MEAS(BMP280_OSRS_X2, BMP280_OSRS_X16,
                                      BMP280_MODE_NORMAL));

    return BMP280_OK;
}

void bmp280_read_raw(int32_t *adc_t, int32_t *adc_p)
{
    uint8_t d[6];

    /* Burst read all 6 data bytes in one transaction so the values
     * come from the same measurement (shadow registers). */
    bmp280_read_burst(BMP280_DATA_START_R, d, 6);

    *adc_p = (int32_t)(((uint32_t)d[0] << 12) | ((uint32_t)d[1] << 4) | (d[2] >> 4));
    *adc_t = (int32_t)(((uint32_t)d[3] << 12) | ((uint32_t)d[4] << 4) | (d[5] >> 4));
}

void bmp280_read_q24_8(int32_t *temp_c100, uint32_t *press_q24_8)
{
    int32_t adc_t, adc_p;

    bmp280_read_raw(&adc_t, &adc_p);

    *temp_c100    = bmp280_compensate_T(adc_t);   /* must run first */
    *press_q24_8  = bmp280_compensate_P(adc_p);
}

void bmp280_read(int32_t *temp_c100, uint32_t *press_pa)
{
    uint32_t p_q;

    bmp280_read_q24_8(temp_c100, &p_q);
    *press_pa = p_q >> 8;
}
