#include "max98357_driver.h"

#include <stdbool.h>

#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "inmp441_driver.h"

static const char *TAG = "MAX98357功放";

/*
 * MAX98357 接线：
 * LRC/WS -> GPIO5
 * BCLK   -> GPIO7
 * DIN    -> GPIO6
 *
 * 注意：GPIO4 在实际排查中无法被正常拉低，导致 BCLK 无效，
 * 所以这里使用已经验证正常的 GPIO7 作为 BCLK。
 */
#define MAX98357_WS_GPIO    GPIO_NUM_5
#define MAX98357_BCLK_GPIO  GPIO_NUM_7
#define MAX98357_DOUT_GPIO  GPIO_NUM_6

#define MAX98357_STEREO_CHUNK_SAMPLES 256

static i2s_chan_handle_t s_tx_chan;
static bool s_initialized;

esp_err_t max98357_driver_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    /*
     * ESP32-S3 作为 I2S master，为 MAX98357 提供 BCLK、WS 和 DIN。
     * MAX98357 不需要 MCLK。
     */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    ESP_RETURN_ON_ERROR(i2s_new_channel(&chan_cfg, &s_tx_chan, NULL), TAG, "创建 I2S TX 发送通道失败");

    i2s_std_config_t std_cfg = {
        /*
         * clk_cfg：播放采样率。
         * 和麦克风保持同样的 16 kHz，避免录放速度不一致。
         */
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(INMP441_SAMPLE_RATE_HZ),

        /*
         * slot_cfg：功放 I2S 输出格式。
         * 这里使用 16-bit stereo，贴近常见 MAX98357 Arduino 播放例程。
         * 上层仍然传 mono PCM，驱动内部复制成 L/R 两个声道。
         */
        .slot_cfg = {
            .data_bit_width = I2S_DATA_BIT_WIDTH_16BIT,
            .slot_bit_width = I2S_SLOT_BIT_WIDTH_16BIT,
            .slot_mode = I2S_SLOT_MODE_STEREO,
            .slot_mask = I2S_STD_SLOT_BOTH,
            .ws_width = I2S_DATA_BIT_WIDTH_16BIT,
            .ws_pol = false,
            .bit_shift = true,
            .left_align = false,
            .big_endian = false,
            .bit_order_lsb = false,
        },

        /*
         * gpio_cfg：I2S TX 信号到 GPIO 的映射。
         * dout 对应 MAX98357 的 DIN。
         */
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = MAX98357_BCLK_GPIO,
            .ws = MAX98357_WS_GPIO,
            .dout = MAX98357_DOUT_GPIO,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(s_tx_chan, &std_cfg), TAG, "初始化 I2S TX 标准模式失败");
    ESP_RETURN_ON_ERROR(i2s_channel_enable(s_tx_chan), TAG, "使能 I2S TX 发送通道失败");

    s_initialized = true;
    ESP_LOGI(TAG, "MAX98357 初始化完成：16 kHz，16-bit 立体声，BCLK 使用 GPIO7");
    return ESP_OK;
}

esp_err_t max98357_driver_write_pcm(const uint8_t *buf, size_t len, size_t *bytes_written)
{
    if ((buf == NULL) || ((len % sizeof(int16_t)) != 0)) {
        if (bytes_written != NULL) {
            *bytes_written = 0;
        }
        return ESP_ERR_INVALID_ARG;
    }

    const int16_t *mono_samples = (const int16_t *)buf;
    size_t mono_sample_count = len / sizeof(int16_t);
    size_t total_mono_samples_written = 0;

    while (total_mono_samples_written < mono_sample_count) {
        int16_t stereo_samples[MAX98357_STEREO_CHUNK_SAMPLES * 2];
        size_t chunk_samples = mono_sample_count - total_mono_samples_written;
        if (chunk_samples > MAX98357_STEREO_CHUNK_SAMPLES) {
            chunk_samples = MAX98357_STEREO_CHUNK_SAMPLES;
        }

        /*
         * mono -> stereo：
         * 把同一个样本同时送到 left 和 right。
         * 这样无论 MAX98357 当前选择哪个声道，都会有声音。
         */
        for (size_t i = 0; i < chunk_samples; i++) {
            int16_t sample = mono_samples[total_mono_samples_written + i];
            stereo_samples[i * 2] = sample;
            stereo_samples[i * 2 + 1] = sample;
        }

        size_t stereo_bytes_written = 0;
        size_t stereo_bytes_to_write = chunk_samples * 2 * sizeof(int16_t);
        esp_err_t ret = i2s_channel_write(s_tx_chan,
                                          stereo_samples,
                                          stereo_bytes_to_write,
                                          &stereo_bytes_written,
                                          portMAX_DELAY);
        if (ret != ESP_OK) {
            if (bytes_written != NULL) {
                *bytes_written = total_mono_samples_written * sizeof(int16_t);
            }
            return ret;
        }

        total_mono_samples_written += stereo_bytes_written / (2 * sizeof(int16_t));
    }

    if (bytes_written != NULL) {
        *bytes_written = total_mono_samples_written * sizeof(int16_t);
    }

    return ESP_OK;
}
