#pragma once

#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * MAX98357 I2S 数字功放底层驱动。
 *
 * 对外只暴露“初始化功放”和“写入 16-bit mono PCM”。
 * 驱动内部负责把 mono PCM 复制成 stereo I2S 数据，避免功放声道选择导致静音。
 */

esp_err_t max98357_driver_init(void);

esp_err_t max98357_driver_write_pcm(const uint8_t *buf, size_t len, size_t *bytes_written);

#ifdef __cplusplus
}
#endif
