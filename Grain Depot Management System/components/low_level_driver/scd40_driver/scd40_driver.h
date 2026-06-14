#pragma once

#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Sensirion SCD40 CO2/温湿度传感器驱动。
 *
 * 该驱动只负责 SCD40 的 I2C 通信和数据换算：
 * - I2C_NUM_0
 * - SDA GPIO16
 * - SCL GPIO17
 * - 100 kHz
 * - 7-bit 地址 0x62
 */

esp_err_t scd40_i2c_init(void);

esp_err_t scd40_start_periodic_measurement(void);

esp_err_t scd40_read_measurement(uint16_t *co2, float *temp, float *humidity);

#ifdef __cplusplus
}
#endif
