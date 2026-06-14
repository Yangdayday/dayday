#include "delayed_repeat_app.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "debug_tools.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "inmp441_driver.h"
#include "max98357_driver.h"

static const char *TAG = "语音复读";

#define AUDIO_CAPTURE_BUF_SIZE    1024
#define AUDIO_TASK_STACK_SIZE     4096
#define AUDIO_TASK_PRIORITY       5
#define AUDIO_PLAYBACK_GAIN       4
#define AUDIO_NOISE_GATE_LEVEL    250
#define AUDIO_FADE_MS             10
#define AUDIO_TX_DRAIN_MS         200
#define AUDIO_DEBUG_PRINT_PERIOD  32
#define AUDIO_RECORD_SECONDS      5
#define AUDIO_PRE_ROLL_SECONDS    1
#define AUDIO_MIC_FLUSH_MS        300
#define AUDIO_REARM_DELAY_MS      2000
#define AUDIO_VOICE_TRIGGER_MARGIN 500
#define AUDIO_VOICE_TRIGGER_COUNT  3
#define AUDIO_RECORD_BUF_SIZE     (INMP441_SAMPLE_RATE_HZ * INMP441_PCM_SAMPLE_SIZE * AUDIO_RECORD_SECONDS)
#define AUDIO_PRE_ROLL_BUF_SIZE   (INMP441_SAMPLE_RATE_HZ * INMP441_PCM_SAMPLE_SIZE * AUDIO_PRE_ROLL_SECONDS)

static int32_t get_pcm_max_abs(const uint8_t *buf, size_t len)
{
    const int16_t *samples = (const int16_t *)buf;
    size_t sample_count = len / sizeof(int16_t);
    int32_t max_abs = 0;

    for (size_t i = 0; i < sample_count; i++) {
        int32_t sample = samples[i];
        int32_t abs_sample = (sample < 0) ? -sample : sample;

        if (abs_sample > max_abs) {
            max_abs = abs_sample;
        }
    }

    return max_abs;
}

static void process_recording_for_playback(uint8_t *buf, size_t len)
{
    /*
     * 录完后统一做播放前处理，而不是录一块就放大一块：
     *
     * 1. DC 去偏置：INMP441/转换链路可能带有少量直流偏移，直接放大会变成低频轰声。
     * 2. 噪声门：低于 AUDIO_NOISE_GATE_LEVEL 的小底噪直接压成静音。
     * 3. 软件增益：只对清理后的语音做适度放大。
     * 4. 淡入淡出：避免录音边界处出现“啪”“刺”的突变。
     */
    int16_t *samples = (int16_t *)buf;
    size_t sample_count = len / sizeof(int16_t);

    if (sample_count == 0) {
        return;
    }

    int64_t sum = 0;
    for (size_t i = 0; i < sample_count; i++) {
        sum += samples[i];
    }

    int32_t dc_offset = (int32_t)(sum / (int64_t)sample_count);

    for (size_t i = 0; i < sample_count; i++) {
        int32_t centered = (int32_t)samples[i] - dc_offset;
        int32_t abs_centered = (centered < 0) ? -centered : centered;

        if (abs_centered < AUDIO_NOISE_GATE_LEVEL) {
            samples[i] = 0;
            continue;
        }

        int32_t amplified = centered * AUDIO_PLAYBACK_GAIN;

        if (amplified > INT16_MAX) {
            amplified = INT16_MAX;
        } else if (amplified < INT16_MIN) {
            amplified = INT16_MIN;
        }

        samples[i] = (int16_t)amplified;
    }

    size_t fade_samples = (INMP441_SAMPLE_RATE_HZ * AUDIO_FADE_MS) / 1000;
    if ((fade_samples == 0) || (fade_samples * 2 > sample_count)) {
        return;
    }

    for (size_t i = 0; i < fade_samples; i++) {
        samples[i] = (int16_t)(((int32_t)samples[i] * (int32_t)i) / (int32_t)fade_samples);

        size_t tail_index = sample_count - 1 - i;
        samples[tail_index] = (int16_t)(((int32_t)samples[tail_index] * (int32_t)i) / (int32_t)fade_samples);
    }
}

static esp_err_t play_silence(uint8_t *work_buf, size_t work_buf_size, uint32_t duration_ms)
{
    size_t target_bytes = (INMP441_SAMPLE_RATE_HZ * INMP441_PCM_SAMPLE_SIZE * duration_ms) / 1000;
    size_t sent_bytes = 0;

    memset(work_buf, 0, work_buf_size);

    while (sent_bytes < target_bytes) {
        size_t chunk_len = target_bytes - sent_bytes;
        if (chunk_len > work_buf_size) {
            chunk_len = work_buf_size;
        }

        size_t bytes_written = 0;
        esp_err_t ret = max98357_driver_write_pcm(work_buf, chunk_len, &bytes_written);
        if (ret != ESP_OK) {
            return ret;
        }

        sent_bytes += bytes_written;
    }

    return ESP_OK;
}

static void copy_into_ring(uint8_t *ring_buf,
                           size_t ring_size,
                           size_t *write_pos,
                           size_t *filled,
                           const uint8_t *input,
                           size_t input_len)
{
    /*
     * 预录缓存使用环形缓冲区保存最近 1 秒的原始麦克风数据。
     * 这样用户开始说话触发时，不会丢掉触发瞬间之前的语音开头。
     */
    size_t input_offset = 0;
    size_t remaining = input_len;

    while (remaining > 0) {
        size_t chunk_len = ring_size - *write_pos;
        if (chunk_len > remaining) {
            chunk_len = remaining;
        }

        memcpy(ring_buf + *write_pos, input + input_offset, chunk_len);

        *write_pos += chunk_len;
        if (*write_pos >= ring_size) {
            *write_pos = 0;
        }

        if (*filled < ring_size) {
            *filled += chunk_len;
            if (*filled > ring_size) {
                *filled = ring_size;
            }
        }

        input_offset += chunk_len;
        remaining -= chunk_len;
    }
}

static size_t export_pre_roll(uint8_t *pre_roll_buf,
                              size_t pre_roll_size,
                              size_t write_pos,
                              size_t filled,
                              uint8_t *record_buf,
                              size_t record_buf_size)
{
    size_t export_len = filled;
    if (export_len > record_buf_size) {
        export_len = record_buf_size;
    }

    if (export_len == 0) {
        return 0;
    }

    if (filled < pre_roll_size) {
        memcpy(record_buf, pre_roll_buf, export_len);
        return export_len;
    }

    size_t first_len = pre_roll_size - write_pos;
    if (first_len > export_len) {
        first_len = export_len;
    }

    memcpy(record_buf, pre_roll_buf + write_pos, first_len);

    if (first_len < export_len) {
        memcpy(record_buf + first_len, pre_roll_buf, export_len - first_len);
    }

    return export_len;
}

static esp_err_t wait_for_voice_trigger(uint8_t *capture_buf,
                                        uint8_t *pre_roll_buf,
                                        size_t pre_roll_size,
                                        uint8_t *record_buf,
                                        size_t record_buf_size,
                                        size_t *record_pos)
{
    uint32_t over_threshold_count = 0;
    uint32_t log_counter = 0;
    int32_t noise_floor = 0;
    size_t pre_roll_write_pos = 0;
    size_t pre_roll_filled = 0;

    /*
     * 开机后默认静默监听，不播放喇叭。
     *
     * 这里不用固定阈值，因为 INMP441 的底噪会随安装、供电、环境和上一轮播放后的
     * 恢复状态变化。改用“自适应噪声底 + 余量”：
     * - 未触发时缓慢跟踪当前环境底噪。
     * - 当前幅度连续超过 noise_floor + margin，才认为用户开始说话。
     *
     * 监听期间持续保留最近 1 秒预录数据，触发后直接拼到正式录音前面。
     */
    ESP_LOGI(TAG, "等待语音触发，自适应触发余量：%d", AUDIO_VOICE_TRIGGER_MARGIN);

    while (1) {
        size_t bytes_read = 0;
        esp_err_t ret = inmp441_driver_read_pcm(capture_buf, AUDIO_CAPTURE_BUF_SIZE, &bytes_read);
        if (ret != ESP_OK) {
            return ret;
        }

        if (bytes_read == 0) {
            continue;
        }

        int32_t max_abs = get_pcm_max_abs(capture_buf, bytes_read);
        copy_into_ring(pre_roll_buf,
                       pre_roll_size,
                       &pre_roll_write_pos,
                       &pre_roll_filled,
                       capture_buf,
                       bytes_read);

        if (noise_floor == 0) {
            noise_floor = max_abs;
        }

        int32_t trigger_level = noise_floor + AUDIO_VOICE_TRIGGER_MARGIN;
        if ((log_counter++ % 64) == 0) {
            ESP_LOGI(TAG,
                     "语音触发检测：当前幅度=%ld，环境底噪=%ld，触发阈值=%ld",
                     (long)max_abs,
                     (long)noise_floor,
                     (long)trigger_level);
        }

        if (max_abs >= trigger_level) {
            over_threshold_count++;
            if (over_threshold_count >= AUDIO_VOICE_TRIGGER_COUNT) {
                *record_pos = export_pre_roll(pre_roll_buf,
                                              pre_roll_size,
                                              pre_roll_write_pos,
                                              pre_roll_filled,
                                              record_buf,
                                              record_buf_size);
                ESP_LOGI(TAG, "检测到语音触发，已保留预录数据：%u 字节", (unsigned int)*record_pos);
                return ESP_OK;
            }
        } else {
            over_threshold_count = 0;
            noise_floor = ((noise_floor * 15) + max_abs) / 16;
        }
    }
}

static esp_err_t flush_microphone_input(uint8_t *capture_buf, size_t flush_ms)
{
    /*
     * 麦克风从暂停状态恢复后，丢弃一小段数据。
     * 这可以避开 I2S 重新启动瞬间的毛刺，也避免提示音或上一轮播放残留进入录音。
     */
    size_t target_bytes = (INMP441_SAMPLE_RATE_HZ * INMP441_PCM_SAMPLE_SIZE * flush_ms) / 1000;
    size_t discarded_bytes = 0;

    while (discarded_bytes < target_bytes) {
        size_t bytes_read = 0;
        esp_err_t ret = inmp441_driver_read_pcm(capture_buf, AUDIO_CAPTURE_BUF_SIZE, &bytes_read);
        if (ret != ESP_OK) {
            return ret;
        }

        discarded_bytes += bytes_read;
    }

    return ESP_OK;
}

static esp_err_t record_audio(uint8_t *record_buf, size_t record_buf_size, size_t record_pos, uint8_t *capture_buf)
{
    uint32_t debug_print_counter = 0;

    /*
     * 录音阶段只读取麦克风，不播放喇叭。
     * 这样不会把 MAX98357 播放出来的声音再次录进去，避免循环反馈和炸麦。
     */
    ESP_LOGI(TAG, "开始录音，直到 %d 秒缓冲区写满，当前预录数据：%u 字节",
             AUDIO_RECORD_SECONDS,
             (unsigned int)record_pos);

    while (record_pos < record_buf_size) {
        size_t bytes_read = 0;
        esp_err_t ret = inmp441_driver_read_pcm(capture_buf, AUDIO_CAPTURE_BUF_SIZE, &bytes_read);
        if (ret != ESP_OK) {
            return ret;
        }

        if (bytes_read == 0) {
            continue;
        }

        if ((debug_print_counter++ % AUDIO_DEBUG_PRINT_PERIOD) == 0) {
            /*
             * 这里打印原始麦克风幅度。
             * 播放增益只用于后续喇叭回放，不参与触发判断，否则日志会误导阈值判断。
             */
            debug_print_pcm_amplitude(capture_buf, bytes_read);
        }

        size_t copy_len = record_buf_size - record_pos;
        if (copy_len > bytes_read) {
            copy_len = bytes_read;
        }

        memcpy(record_buf + record_pos, capture_buf, copy_len);
        record_pos += copy_len;
    }

    ESP_LOGI(TAG, "录音完成");
    return ESP_OK;
}

static esp_err_t play_recording(const uint8_t *record_buf, size_t record_buf_size)
{
    size_t play_pos = 0;

    /*
     * 播放阶段只写功放，不读取麦克风。
     * 麦克风 RX 在调用本函数前会被暂停，彻底避免播放声被再次采集。
     */
    ESP_LOGI(TAG, "开始播放刚录到的音频");

    while (play_pos < record_buf_size) {
        size_t chunk_len = record_buf_size - play_pos;
        if (chunk_len > AUDIO_CAPTURE_BUF_SIZE) {
            chunk_len = AUDIO_CAPTURE_BUF_SIZE;
        }

        size_t bytes_written = 0;
        esp_err_t ret = max98357_driver_write_pcm(record_buf + play_pos, chunk_len, &bytes_written);
        if (ret != ESP_OK) {
            return ret;
        }

        play_pos += bytes_written;
    }

    ESP_LOGI(TAG, "播放完成");
    return ESP_OK;
}

static void delayed_repeat_task(void *arg)
{
    (void)arg;

    /*
     * 采集缓冲区和 5 秒录音缓冲区都放在 PSRAM。
     * 录音缓冲区约 160 KB，放内部 SRAM 会挤占任务栈、DMA 描述符和系统组件内存。
     */
    uint8_t *capture_buf = heap_caps_malloc(AUDIO_CAPTURE_BUF_SIZE, MALLOC_CAP_SPIRAM);
    if (capture_buf == NULL) {
        ESP_LOGE(TAG, "申请麦克风采集缓冲区失败");
        vTaskDelete(NULL);
        return;
    }

    uint8_t *record_buf = heap_caps_malloc(AUDIO_RECORD_BUF_SIZE, MALLOC_CAP_SPIRAM);
    if (record_buf == NULL) {
        ESP_LOGE(TAG, "申请录音缓冲区失败");
        heap_caps_free(capture_buf);
        vTaskDelete(NULL);
        return;
    }

    uint8_t *pre_roll_buf = heap_caps_malloc(AUDIO_PRE_ROLL_BUF_SIZE, MALLOC_CAP_SPIRAM);
    if (pre_roll_buf == NULL) {
        ESP_LOGE(TAG, "申请预录缓冲区失败");
        heap_caps_free(record_buf);
        heap_caps_free(capture_buf);
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "语音复读任务已启动：语音触发，预录 %d 秒，录音/播放 %d 秒，录音缓冲区 %d 字节",
             AUDIO_PRE_ROLL_SECONDS,
             AUDIO_RECORD_SECONDS,
             AUDIO_RECORD_BUF_SIZE);

    while (1) {
        /*
         * 阶段 1：静默监听用户说话触发。
         *
         * 每轮播放结束后，麦克风会保持暂停 1 秒，避免功放余音、麦克风自动增益
         * 或 I2S 缓冲残留立刻触发下一轮。恢复麦克风后再丢弃 300 ms 数据，
         * 然后才开始判断“声音是否超过阈值”。
         */
        esp_err_t ret = inmp441_driver_resume();
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "恢复麦克风准备触发检测失败：%s", esp_err_to_name(ret));
            continue;
        }

        ret = flush_microphone_input(capture_buf, AUDIO_MIC_FLUSH_MS);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "触发检测前清空麦克风残留数据失败：%s", esp_err_to_name(ret));
            continue;
        }

        memset(record_buf, 0, AUDIO_RECORD_BUF_SIZE);

        size_t record_pos = 0;
        ret = wait_for_voice_trigger(capture_buf,
                                     pre_roll_buf,
                                     AUDIO_PRE_ROLL_BUF_SIZE,
                                     record_buf,
                                     AUDIO_RECORD_BUF_SIZE,
                                     &record_pos);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "语音触发检测失败：%s", esp_err_to_name(ret));
            continue;
        }

        /*
         * 阶段 2：触发后立即继续录音，直到 5 秒录音缓冲区填满。
         * 不再播放高频提示音，避免一直 dududu，也不会错过触发语音的开头。
         */
        ret = record_audio(record_buf, AUDIO_RECORD_BUF_SIZE, record_pos, capture_buf);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "录音失败：%s", esp_err_to_name(ret));
            continue;
        }

        process_recording_for_playback(record_buf, AUDIO_RECORD_BUF_SIZE);

        /*
         * 阶段 3：暂停麦克风，只播放刚录到的 5 秒音频。
         */
        ret = inmp441_driver_pause();
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "播放前暂停麦克风失败：%s", esp_err_to_name(ret));
            continue;
        }

        ret = play_recording(record_buf, AUDIO_RECORD_BUF_SIZE);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "播放录音失败：%s", esp_err_to_name(ret));
        }

        ret = play_silence(capture_buf, AUDIO_CAPTURE_BUF_SIZE, AUDIO_TX_DRAIN_MS);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "播放静音清空 TX 缓冲失败：%s", esp_err_to_name(ret));
        }

        /*
         * 播放结束后的重新布防延迟。
         * 这里麦克风仍处于 pause 状态，不会采集功放刚播放出的声音。
         */
        ESP_LOGI(TAG, "重新进入监听前延迟：%d ms", AUDIO_REARM_DELAY_MS);
        vTaskDelay(pdMS_TO_TICKS(AUDIO_REARM_DELAY_MS));
    }
}

esp_err_t delayed_repeat_app_start(void)
{
    esp_err_t ret = inmp441_driver_init();
    if (ret != ESP_OK) {
        return ret;
    }

    ret = max98357_driver_init();
    if (ret != ESP_OK) {
        return ret;
    }

    BaseType_t task_ret = xTaskCreate(delayed_repeat_task,
                                      "delayed_repeat_task",
                                      AUDIO_TASK_STACK_SIZE,
                                      NULL,
                                      AUDIO_TASK_PRIORITY,
                                      NULL);
    if (task_ret != pdPASS) {
        return ESP_ERR_NO_MEM;
    }

    ESP_LOGI(TAG, "语音延迟复读应用启动完成");
    return ESP_OK;
}
