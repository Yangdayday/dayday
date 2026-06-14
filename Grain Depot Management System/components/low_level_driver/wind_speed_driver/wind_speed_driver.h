#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 三杯式气象风速传感器驱动。
 *
 * 该传感器为模拟电压输出型：
 * - 红色线接 ESP32-S3 ADC 输入，本工程使用 GPIO11。
 * - 黑色线接 ESP32-S3 GND。
 *
 * 驱动会读取 ADC 原始值，换算成电压 mV，再根据资料公式换算风速：
 * 风速(m/s) = 0.027 * 电压(mV)
 */

esp_err_t wind_speed_init(void);

esp_err_t wind_speed_get(float *speed_mps_out, int *raw_out, int *voltage_mv_out);

#ifdef __cplusplus
}
#endif
