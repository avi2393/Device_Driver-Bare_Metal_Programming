#ifndef BMP280_H_
#define BMP280_H_

#include <stdint.h>

/* ---------------- I2C address (7-bit) ----------------
 * SDO -> GND : 0x76
 * SDO -> VDD : 0x77
 * Your I2C1_xxx functions should shift this left by 1 internally,
 * same as they do for the ADXL345 (0x53). */
#define BMP280_DEVICE_ADDR      0x76

/* ---------------- Registers ---------------- */
#define BMP280_CALIB_START_R    0x88    /* 24 bytes: 0x88 .. 0x9F */
#define BMP280_CALIB_LEN        24
#define BMP280_ID_R             0xD0
#define BMP280_RESET_R          0xE0
#define BMP280_STATUS_R         0xF3
#define BMP280_CTRL_MEAS_R      0xF4
#define BMP280_CONFIG_R         0xF5
#define BMP280_DATA_START_R     0xF7    /* press msb/lsb/xlsb, temp msb/lsb/xlsb */

#define BMP280_CHIP_ID          0x58    /* BMP280 (BME280 would be 0x60) */
#define BMP280_RESET_CMD        0xB6

/* STATUS bits */
#define BMP280_STATUS_MEASURING (1U << 3)
#define BMP280_STATUS_IM_UPDATE (1U << 0)

/* ---------------- ctrl_meas: osrs_t[7:5] osrs_p[4:2] mode[1:0] ---------------- */
#define BMP280_OSRS_SKIP        0U
#define BMP280_OSRS_X1          1U
#define BMP280_OSRS_X2          2U
#define BMP280_OSRS_X4          3U
#define BMP280_OSRS_X8          4U
#define BMP280_OSRS_X16         5U

#define BMP280_MODE_SLEEP       0U
#define BMP280_MODE_FORCED      1U
#define BMP280_MODE_NORMAL      3U

#define BMP280_CTRL_MEAS(osrs_t, osrs_p, mode) \
    ((uint8_t)(((osrs_t) << 5) | ((osrs_p) << 2) | (mode)))

/* ---------------- config: t_sb[7:5] filter[4:2] spi3w_en[0] ---------------- */
#define BMP280_STANDBY_0_5_MS   0U
#define BMP280_STANDBY_62_5_MS  1U
#define BMP280_STANDBY_125_MS   2U
#define BMP280_STANDBY_250_MS   3U
#define BMP280_STANDBY_500_MS   4U
#define BMP280_STANDBY_1000_MS  5U
#define BMP280_STANDBY_2000_MS  6U
#define BMP280_STANDBY_4000_MS  7U

#define BMP280_FILTER_OFF       0U
#define BMP280_FILTER_2         1U
#define BMP280_FILTER_4         2U
#define BMP280_FILTER_8         3U
#define BMP280_FILTER_16        4U

#define BMP280_CONFIG(t_sb, filter) \
    ((uint8_t)(((t_sb) << 5) | ((filter) << 2)))

/* ---------------- Return codes ---------------- */
#define BMP280_OK               0
#define BMP280_ERR_ID          (-1)

/* ---------------- API ---------------- */

/* Resets the sensor, checks chip ID, loads calibration, configures
 * normal mode (temp x2, press x16, filter 16, 0.5 ms standby).
 * Returns BMP280_OK or BMP280_ERR_ID. */
int8_t  bmp280_init(void);

/* Low-level helpers */
uint8_t bmp280_read_reg(uint8_t reg);
void    bmp280_write_reg(uint8_t reg, uint8_t value);

/* Reads raw ADC values (20-bit each). */
void    bmp280_read_raw(int32_t *adc_t, int32_t *adc_p);

/* Reads and compensates.
 * temp_c100 : temperature in 0.01 degC   (e.g. 2534 = 25.34 C)
 * press_pa  : pressure in Pa             (e.g. 101325 = 1013.25 hPa) */
void    bmp280_read(int32_t *temp_c100, uint32_t *press_pa);

/* Same as above but pressure in Q24.8 fixed point (divide by 256 for Pa)
 * for extra resolution. */
void    bmp280_read_q24_8(int32_t *temp_c100, uint32_t *press_q24_8);

#endif /* BMP280_H_ */
