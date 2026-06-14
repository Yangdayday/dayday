#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * MD0504 模拟土壤湿度传感器驱动。
 *
 * 传感器 AO 接 ESP32-S3 GPIO9，对应 ADC1_CHANNEL_8。
 * 对外只提供初始化和读取湿度百分比接口。
 */

esp_err_t soil_sensor_init(void);

esp_err_t soil_sensor_get_moisture(int *raw_out, float *percent_out);

#ifdef __cplusplus
}
#endif
