#include "debug_tools.h"

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "esp_log.h"
#include "inmp441_driver.h"
#include "max98357_driver.h"

static const char *TAG = "调试工具";

#define DEBUG_SINE_FREQ_HZ        440.0f
#define DEBUG_SINE_VOLUME         0.85f
#define DEBUG_SINE_SAMPLE_COUNT   512
#define DEBUG_SINE_REPEAT_COUNT   80
#define DEBUG_PI                  3.14159265358979323846f

void debug_print_pcm_amplitude(uint8_t *buf, size_t len)
{
    /*
     * 当前工程配置为 16-bit PCM，所以每个采样点占 2 字节。
     * INMP441 -> I2S -> DMA -> buffer 后，buffer 可以按 int16_t 样本理解。
     *
     * 最大绝对值越大，说明当前收音能量越强：
     * - 接近 0：可能没有声音，也可能麦克风没有数据输入。
     * - 明显变化：说明麦克风、BCLK、WS、DIN 至少有一部分链路在工作。
     */
    if ((buf == NULL) || (len < sizeof(int16_t))) {
        ESP_LOGW(TAG, "PCM 缓冲区为空或长度太小");
        return;
    }

    const int16_t *samples = (const int16_t *)buf;
    const size_t sample_count = len / sizeof(int16_t);
    int32_t max_abs = 0;

    for (size_t i = 0; i < sample_count; i++) {
        /*
         * int16_t 的最小值 -32768 无法直接取正数表示，所以先提升到 int32_t 再计算绝对值。
         */
        int32_t sample = samples[i];
        int32_t abs_sample = (sample < 0) ? -sample : sample;

        if (abs_sample > max_abs) {
            max_abs = abs_sample;
        }
    }

    if (max_abs == 0) {
        ESP_LOGW(TAG, "警告：读取到静音数据，检查麦克风连线");
    } else {
        ESP_LOGI(TAG, "PCM 最大幅度：%ld", (long)max_abs);
    }
}

void debug_play_sine_wave(void)
{
    /*
     * 440 Hz 是标准 A4 音高，人耳容易识别。
     * 这个测试会绕过麦克风，直接生成一段 16-bit PCM 送给 audio_hal_write_pcm()。
     *
     * 如果能听到稳定的“嘟”声，说明 TX I2S、MAX98357、供电和喇叭大概率正常；
     * 如果听不到，优先检查 MAX98357 的 VIN/GND/LRC/BCLK/DIN/SD 引脚和喇叭连接。
     */
    int16_t sine_buffer[DEBUG_SINE_SAMPLE_COUNT];

    for (size_t i = 0; i < DEBUG_SINE_SAMPLE_COUNT; i++) {
        float phase = (2.0f * DEBUG_PI * DEBUG_SINE_FREQ_HZ * (float)i) / (float)INMP441_SAMPLE_RATE_HZ;
        float value = sinf(phase) * DEBUG_SINE_VOLUME;
        sine_buffer[i] = (int16_t)(value * INT16_MAX);
    }

    const size_t sine_bytes = sizeof(sine_buffer);
    ESP_LOGI(TAG, "正在播放 440 Hz 正弦波，用于测试功放和喇叭");

    for (int i = 0; i < DEBUG_SINE_REPEAT_COUNT; i++) {
        size_t bytes_written = 0;
        esp_err_t ret = max98357_driver_write_pcm((const uint8_t *)sine_buffer, sine_bytes, &bytes_written);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "正弦波写入功放失败：%s", esp_err_to_name(ret));
            return;
        }

        if (bytes_written != sine_bytes) {
            ESP_LOGW(TAG, "正弦波只写入了部分数据：%u/%u 字节",
                     (unsigned int)bytes_written, (unsigned int)sine_bytes);
        }
    }
}
