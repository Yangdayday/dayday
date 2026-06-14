#include "wind_speed_driver.h"

#include <stdbool.h>

#include "esp_adc/adc_oneshot.h"
#include "esp_check.h"
#include "esp_log.h"
#include "low_level_config.h"

static const char *TAG = "风速传感器";

/*
 * 三杯式气象风速传感器接线：
 * - 红色线 -> GPIO11。
 * - 黑色线 -> GND。
 *
 * GPIO11 在 ESP32-S3 上对应 ADC2_CHANNEL_0。
 */
#define WIND_ADC_UNIT    ADC_UNIT_2
#define WIND_ADC_CHANNEL ADC_CHANNEL_0
#define WIND_ADC_ATTEN   ADC_ATTEN_DB_12

/*
 * ESP32-S3 ADC 默认 12-bit，原始值大致是 0~4095。
 * 当前 ADC_ATTEN_DB_12 档位适合约 0~3.1V 模拟输入。
 *
 * 这里用 3100mV 做工程近似换算，主要用于现场调试显示。
 * 如果后续要做更准确测量，可以加入 ADC 校准曲线。
 */
#define WIND_ADC_MAX_RAW    4095
#define WIND_ADC_MAX_MV     3100

static adc_oneshot_unit_handle_t s_adc_handle;
static bool s_initialized;

static void wind_speed_print_config(void)
{
    ESP_LOGI(TAG, "========== 风速传感器调试配置 ==========");
    ESP_LOGI(TAG, "传感器类型: 三杯式气象风速传感器，模拟电压输出");
    ESP_LOGI(TAG, "硬件连接: 红色线 -> GPIO11 -> ADC2_CHANNEL_0，黑色线 -> GND");
    ESP_LOGI(TAG, "ADC 单元: ADC_UNIT_2");
    ESP_LOGI(TAG, "ADC 衰减: ADC_ATTEN_DB_12，适合约 0~3.1V 模拟输入");
    ESP_LOGI(TAG, "ADC 位宽: ADC_BITWIDTH_DEFAULT，ESP32-S3 通常读取 12-bit raw 值");
    ESP_LOGI(TAG, "WIND_SPEED_MPS_PER_MV=%.3f，风速换算系数，单位 m/s per mV", WIND_SPEED_MPS_PER_MV);
    ESP_LOGI(TAG, "WIND_SPEED_ZERO_MV=%d，无风零点补偿电压，单位 mV", WIND_SPEED_ZERO_MV);
    ESP_LOGI(TAG, "WIND_SPEED_SAMPLE_COUNT=%d，每次风速结果由这些 ADC 采样取平均得到", WIND_SPEED_SAMPLE_COUNT);
    ESP_LOGI(TAG, "换算公式: speed_mps = (voltage_mv - WIND_SPEED_ZERO_MV) * WIND_SPEED_MPS_PER_MV");
    ESP_LOGI(TAG, "======================================");
}

static int wind_raw_to_mv(int raw)
{
    if (raw <= 0) {
        return 0;
    }

    if (raw >= WIND_ADC_MAX_RAW) {
        return WIND_ADC_MAX_MV;
    }

    return (raw * WIND_ADC_MAX_MV) / WIND_ADC_MAX_RAW;
}

static float wind_mv_to_speed_mps(int voltage_mv)
{
    int corrected_mv = voltage_mv - WIND_SPEED_ZERO_MV;
    if (corrected_mv < 0) {
        corrected_mv = 0;
    }

    return (float)corrected_mv * WIND_SPEED_MPS_PER_MV;
}

esp_err_t wind_speed_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    /*
     * ADC oneshot unit：
     * 风速属于低速环境量，主程序任务周期性读取即可。
     */
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = WIND_ADC_UNIT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&unit_cfg, &s_adc_handle), TAG, "创建 ADC 单元失败");

    /*
     * ADC_ATTEN_DB_12：
     * 适合读取约 0~3.1V 的模拟电压。
     *
     * ADC_BITWIDTH_DEFAULT：
     * 使用芯片默认位宽，ESP32-S3 通常为 12-bit raw。
     */
    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = WIND_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(s_adc_handle, WIND_ADC_CHANNEL, &chan_cfg),
                        TAG,
                        "配置 ADC 通道失败");

    s_initialized = true;
    ESP_LOGI(TAG, "风速传感器初始化完成");
    wind_speed_print_config();
    return ESP_OK;
}

esp_err_t wind_speed_get(float *speed_mps_out, int *raw_out, int *voltage_mv_out)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "风速传感器尚未初始化");
    ESP_RETURN_ON_FALSE((speed_mps_out != NULL) && (raw_out != NULL) && (voltage_mv_out != NULL),
                        ESP_ERR_INVALID_ARG,
                        TAG,
                        "输出参数指针为空");

    int sum = 0;

    /*
     * 连续读取多次取平均，降低 ADC 瞬时抖动对风速换算的影响。
     */
    for (int i = 0; i < WIND_SPEED_SAMPLE_COUNT; i++) {
        int raw = 0;
        ESP_RETURN_ON_ERROR(adc_oneshot_read(s_adc_handle, WIND_ADC_CHANNEL, &raw),
                            TAG,
                            "ADC 读取失败");
        sum += raw;
    }

    int avg_raw = sum / WIND_SPEED_SAMPLE_COUNT;
    int voltage_mv = wind_raw_to_mv(avg_raw);

    *raw_out = avg_raw;
    *voltage_mv_out = voltage_mv;
    *speed_mps_out = wind_mv_to_speed_mps(voltage_mv);

    return ESP_OK;
}
