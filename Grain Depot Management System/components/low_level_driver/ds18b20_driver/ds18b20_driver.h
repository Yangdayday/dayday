#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DS18B20 数字温度传感器驱动。
 *
 * 硬件连接：
 * - DQ 数据线接 ESP32-S3 GPIO13。
 * - DQ 需要通过约 4.7k 电阻上拉到 3.3V。
 * - 建议使用三线供电方式：VDD 接 3.3V，GND 接 GND，DQ 接 GPIO13。
 *
 * 本驱动按单总线上只有一个 DS18B20 处理，使用 Skip ROM 命令访问设备。
 */

esp_err_t ds18b20_init(void);

esp_err_t ds18b20_read_temperature(float *temperature_c_out);

#ifdef __cplusplus
}
#endif
