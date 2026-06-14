#pragma once

#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * INMP441 数字麦克风底层驱动。
 *
 * 这个文件只暴露“初始化麦克风”和“读取 16-bit PCM”的能力，
 * 上层应用不需要知道 I2S slot 位宽、GPIO 或 DMA 等底层细节。
 */

#define INMP441_SAMPLE_RATE_HZ  16000
#define INMP441_PCM_BIT_WIDTH   16
#define INMP441_PCM_SAMPLE_SIZE (INMP441_PCM_BIT_WIDTH / 8)

esp_err_t inmp441_driver_init(void);

esp_err_t inmp441_driver_pause(void);

esp_err_t inmp441_driver_resume(void);

esp_err_t inmp441_driver_read_pcm(uint8_t *buf, size_t len, size_t *bytes_read);

#ifdef __cplusplus
}
#endif
