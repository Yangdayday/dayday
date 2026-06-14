#include "inmp441_driver.h"

#include <stdbool.h>

#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

static const char *TAG = "INMP441麦克风";

/*
 * INMP441 接线：
 * WS   -> GPIO42
 * BCLK -> GPIO41
 * DIN  -> GPIO2
 *
 * INMP441 是 I2S 从设备，ESP32-S3 作为 master 输出 WS/BCLK，
 * 麦克风在 DIN 上输出数字音频数据。
 */
#define INMP441_WS_GPIO    GPIO_NUM_42
#define INMP441_BCLK_GPIO  GPIO_NUM_41
#define INMP441_DIN_GPIO   GPIO_NUM_2

/*
 * INMP441 的 L/R 引脚决定数据在哪个 slot：
 * - L/R 接 GND：Left slot
 * - L/R 接 VDD：Right slot
 *
 * 当前按常见模块默认的 Left slot 配置。
 */
#define INMP441_SLOT_MASK  I2S_STD_SLOT_LEFT

static i2s_chan_handle_t s_rx_chan;
static bool s_initialized;
static bool s_enabled;

esp_err_t inmp441_driver_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    /*
     * I2S_CHANNEL_DEFAULT_CONFIG：
     * - I2S_NUM_AUTO：让 ESP-IDF 自动选择空闲 I2S 控制器。
     * - I2S_ROLE_MASTER：ESP32-S3 提供 BCLK/WS 时钟给 INMP441。
     */
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    ESP_RETURN_ON_ERROR(i2s_new_channel(&chan_cfg, NULL, &s_rx_chan), TAG, "创建 I2S RX 接收通道失败");

    i2s_std_config_t std_cfg = {
        /*
         * clk_cfg：采样时钟。
         * 语音识别常用 16 kHz，数据量低、语音可懂度足够。
         */
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(INMP441_SAMPLE_RATE_HZ),

        /*
         * slot_cfg：I2S 数据槽。
         * INMP441 常见输出是 24-bit 有效数据放在 32-bit slot 里，
         * 因此底层用 32-bit 接收，再在 read 接口中压缩成 16-bit PCM。
         */
        .slot_cfg = {
            .data_bit_width = I2S_DATA_BIT_WIDTH_32BIT,
            .slot_bit_width = I2S_SLOT_BIT_WIDTH_32BIT,
            .slot_mode = I2S_SLOT_MODE_MONO,
            .slot_mask = INMP441_SLOT_MASK,
            .ws_width = I2S_DATA_BIT_WIDTH_32BIT,
            .ws_pol = false,
            .bit_shift = true,
            .left_align = false,
            .big_endian = false,
            .bit_order_lsb = false,
        },

        /*
         * gpio_cfg：I2S 信号到 GPIO 的映射。
         * INMP441 不需要 MCLK，只需要 BCLK、WS 和 DIN。
         */
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = INMP441_BCLK_GPIO,
            .ws = INMP441_WS_GPIO,
            .dout = I2S_GPIO_UNUSED,
            .din = INMP441_DIN_GPIO,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(s_rx_chan, &std_cfg), TAG, "初始化 I2S RX 标准模式失败");
    ESP_RETURN_ON_ERROR(i2s_channel_enable(s_rx_chan), TAG, "使能 I2S RX 接收通道失败");

    s_initialized = true;
    s_enabled = true;
    ESP_LOGI(TAG, "INMP441 初始化完成：16 kHz，原始 32-bit slot，输出 16-bit PCM");
    return ESP_OK;
}

esp_err_t inmp441_driver_pause(void)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "INMP441 尚未初始化");

    if (!s_enabled) {
        return ESP_OK;
    }

    ESP_RETURN_ON_ERROR(i2s_channel_disable(s_rx_chan), TAG, "关闭 I2S RX 接收通道失败");
    s_enabled = false;
    return ESP_OK;
}

esp_err_t inmp441_driver_resume(void)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "INMP441 尚未初始化");

    if (s_enabled) {
        return ESP_OK;
    }

    ESP_RETURN_ON_ERROR(i2s_channel_enable(s_rx_chan), TAG, "使能 I2S RX 接收通道失败");
    s_enabled = true;
    return ESP_OK;
}

esp_err_t inmp441_driver_read_pcm(uint8_t *buf, size_t len, size_t *bytes_read)
{
    ESP_RETURN_ON_FALSE(s_enabled, ESP_ERR_INVALID_STATE, TAG, "INMP441 RX 当前处于暂停状态");

    /*
     * portMAX_DELAY 表示一直阻塞等待，直到 I2S DMA 收到数据。
     * 这样任务不会忙等占用 CPU，更适合连续音频采集。
     */
    size_t raw_bytes_read = 0;
    esp_err_t ret = i2s_channel_read(s_rx_chan, buf, len, &raw_bytes_read, portMAX_DELAY);
    if (ret != ESP_OK) {
        if (bytes_read != NULL) {
            *bytes_read = 0;
        }
        return ret;
    }

    /*
     * 原地把 32-bit 原始样本转换为 16-bit PCM。
     * INMP441 的有效数据在高位，右移 16 位可得到适合播放和语音处理的样本。
     */
    int32_t *raw_samples = (int32_t *)buf;
    int16_t *pcm_samples = (int16_t *)buf;
    size_t sample_count = raw_bytes_read / sizeof(int32_t);

    for (size_t i = 0; i < sample_count; i++) {
        pcm_samples[i] = (int16_t)(raw_samples[i] >> 16);
    }

    if (bytes_read != NULL) {
        *bytes_read = sample_count * sizeof(int16_t);
    }

    return ESP_OK;
}
