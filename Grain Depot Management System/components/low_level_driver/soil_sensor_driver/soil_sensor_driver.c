#include "soil_sensor_driver.h"

#include <stdbool.h>

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "low_level_config.h"
#include "esp_timer.h"


static const char *TAG = "土壤湿度";

/*
 * MD0504 AO -> ESP32-S3 GPIO9。
 * GPIO9 在 ESP32-S3 上对应 ADC1_CHANNEL_8。
 */
#define SOIL_ADC_UNIT    ADC_UNIT_1
#define SOIL_ADC_CHANNEL ADC_CHANNEL_8
#define SOIL_ADC_ATTEN   ADC_ATTEN_DB_12
#define SOIL_POWER_GPIO  ((gpio_num_t)SOIL_POWER_CTRL_GPIO)

static adc_oneshot_unit_handle_t s_adc_handle;
static bool s_initialized;

static void soil_sensor_print_config(void)
{
    ESP_LOGI(TAG, "========== 土壤湿度传感器调试配置 ==========");
    ESP_LOGI(TAG, "传感器型号: MD0504 模拟土壤湿度传感器");
    ESP_LOGI(TAG, "硬件连接: AO -> GPIO9 -> ADC1_CHANNEL_8");
    ESP_LOGI(TAG, "供电控制: AO3401A P-MOS G极 -> GPIO%d，低电平上电，高电平断电", SOIL_POWER_CTRL_GPIO);
    ESP_LOGI(TAG, "ADC 单元: ADC_UNIT_1");
    ESP_LOGI(TAG, "ADC 衰减: ADC_ATTEN_DB_12，适合约 0~3.1V 模拟输入");
    ESP_LOGI(TAG, "ADC 位宽: ADC_BITWIDTH_DEFAULT，ESP32-S3 通常读取 12-bit raw 值");
    ESP_LOGI(TAG, "SOIL_DRY_RAW=%d，raw 大于等于该值时显示 0.0%% 湿度", SOIL_DRY_RAW);
    ESP_LOGI(TAG, "SOIL_WET_RAW=%d，raw 小于等于该值时显示 100.0%% 湿度", SOIL_WET_RAW);
    ESP_LOGI(TAG, "SOIL_POWER_STABILIZE_MS=%d，每次上电后等待模拟输出稳定的时间", SOIL_POWER_STABILIZE_MS);
    ESP_LOGI(TAG, "SOIL_DISCARD_SAMPLE_COUNT=%d，正式平均前丢弃的启动读数数量", SOIL_DISCARD_SAMPLE_COUNT);
    ESP_LOGI(TAG, "SOIL_SAMPLE_COUNT=%d，每次湿度结果由这些 ADC 采样取平均得到", SOIL_SAMPLE_COUNT);
    ESP_LOGI(TAG,
             "换算公式: moisture = (SOIL_DRY_RAW - raw) * 100 / (SOIL_DRY_RAW - SOIL_WET_RAW)");
    ESP_LOGI(TAG, "========================================");
}

static float soil_raw_to_percent(int raw)
{
    /*
     * 反向线性映射：
     * - raw >= SOIL_DRY_RAW 认为 0%。
     * - raw <= SOIL_WET_RAW 认为 100%。
     * - 中间按线性比例换算。
     */
    if (raw >= SOIL_DRY_RAW) {
        return 0.0f;
    }

    if (raw <= SOIL_WET_RAW) {
        return 100.0f;
    }

    return ((float)(SOIL_DRY_RAW - raw) * 100.0f) / (float)(SOIL_DRY_RAW - SOIL_WET_RAW);
}

static esp_err_t soil_sensor_power_init(void)
{
    /*
     * AO3401A 是 P-MOS 高边开关：
     * - GPIO 输出高电平：G 极被拉到 3.3V，Vgs≈0，传感器断电。
     * - GPIO 输出低电平：G 极被拉低，Vgs 为负，传感器上电。
     *
     * 初始化时先让传感器断电，避免开机后探头一直通直流电导致极化漂移。
     */
    gpio_config_t io_cfg = {
        .pin_bit_mask = 1ULL << SOIL_POWER_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&io_cfg), TAG, "配置土壤传感器供电控制 GPIO 失败");
    ESP_RETURN_ON_ERROR(gpio_set_level(SOIL_POWER_GPIO, 1), TAG, "关闭土壤传感器供电失败");
    return ESP_OK;
}

static esp_err_t soil_sensor_power_on(void)
{
    return gpio_set_level(SOIL_POWER_GPIO, 0);
}

static esp_err_t soil_sensor_power_off(void)
{
    return gpio_set_level(SOIL_POWER_GPIO, 1);
}

esp_err_t soil_sensor_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    ESP_RETURN_ON_ERROR(soil_sensor_power_init(), TAG, "初始化土壤传感器供电控制失败");

    /*
     * ADC oneshot unit：
     * 单次采样模式适合这种低速环境传感器，任务中每 2 秒读一次即可。
     */
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = SOIL_ADC_UNIT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&unit_cfg, &s_adc_handle), TAG, "创建 ADC 单元失败");

    /*
     * ADC_ATTEN_DB_12：
     * 衰减约对应 0~3.1V 输入范围，适合 3.3V 供电的模拟传感器 AO。
     *
     * ADC_BITWIDTH_DEFAULT：
     * 使用芯片默认位宽，ESP32-S3 默认按 12-bit 原始值读取。
     */
    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = SOIL_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(s_adc_handle, SOIL_ADC_CHANNEL, &chan_cfg),
                        TAG,
                        "配置 ADC 通道失败");

    s_initialized = true;
    ESP_LOGI(TAG, "土壤湿度传感器初始化完成");
    soil_sensor_print_config();
    return ESP_OK;
}

esp_err_t soil_sensor_get_moisture(int *raw_out, float *percent_out)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "土壤湿度传感器尚未初始化");
    ESP_RETURN_ON_FALSE((raw_out != NULL) && (percent_out != NULL),
                        ESP_ERR_INVALID_ARG,
                        TAG,
                        "输出参数指针为空");

    // 1. P-MOS 拉低，给传感器上电（打开水龙头）
    esp_err_t ret = soil_sensor_power_on();
    ESP_RETURN_ON_ERROR(ret, TAG, "土壤湿度传感器上电失败");

    /*
     * 强行给传感器 3000 毫秒（3秒）的时间，让内部电容完全充满
     */
    vTaskDelay(pdMS_TO_TICKS(3000));

    /*
     * 连续读 20 次并直接丢弃，过滤刚苏醒时的波动数据
     */
    for (int i = 0; i < 20; i++) {
        int raw = 0;
        adc_oneshot_read(s_adc_handle, SOIL_ADC_CHANNEL, &raw);
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    /*
     * 取最后的 50 次采样求平均，获取最稳定的真实值
     */
    int sum = 0;
    for (int i = 0; i < SOIL_SAMPLE_COUNT; i++) {
        int raw = 0;
        ret = adc_oneshot_read(s_adc_handle, SOIL_ADC_CHANNEL, &raw);
        if (ret != ESP_OK) {
            (void)soil_sensor_power_off();
            return ret;
        }
        sum += raw;
        vTaskDelay(pdMS_TO_TICKS(10)); 
    }

    // 2. 读完立刻断电，让探头休息（关紧水龙头）
    ret = soil_sensor_power_off();
    ESP_RETURN_ON_ERROR(ret, TAG, "土壤湿度传感器断电失败");

    int avg_raw = sum / SOIL_SAMPLE_COUNT;

    /*
     * 【新增功能：计算并打印人类可读的时间戳】
     */
    int64_t uptime_us = esp_timer_get_time();          // 获取系统启动以来的微秒数
    int uptime_sec = (int)(uptime_us / 1000000);       // 换算成秒
    int print_min = uptime_sec / 60;                   // 换算成分钟
    int print_sec = uptime_sec % 60;                   // 剩余的秒数

    ESP_LOGW(TAG, "【硬件排错】[运行时间 %02d分%02d秒] 当前 ADC 读取到的真实 Raw 值为: %d", 
             print_min, print_sec, avg_raw);

    *raw_out = avg_raw;
    *percent_out = soil_raw_to_percent(avg_raw);

    return ESP_OK;
}