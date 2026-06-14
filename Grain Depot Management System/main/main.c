#include "delayed_repeat_app.h"
#include "ds18b20_driver.h"
#include <stdbool.h>
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "scd40_driver.h"
#include "soil_sensor_driver.h"
#include "wind_speed_driver.h"

#define SCD40_TASK_STACK_SIZE 4096
#define SCD40_TASK_PRIORITY   4
#define SCD40_READ_PERIOD_MS  5000

#define SOIL_TASK_STACK_SIZE  3072
#define SOIL_TASK_PRIORITY    4
#define SOIL_READ_PERIOD_MS   6000

#define WIND_TASK_STACK_SIZE  3072
#define WIND_TASK_PRIORITY    4
#define WIND_READ_PERIOD_MS   2000

#define DS18B20_TASK_STACK_SIZE 3072
#define DS18B20_TASK_PRIORITY   4
#define DS18B20_READ_PERIOD_MS  5000

static const char *TAG = "主程序";

static void scd40_task(void *arg)
{
    (void)arg;

    while (1) {
        uint16_t co2_ppm = 0;
        float temperature_c = 0.0f;
        float humidity_percent = 0.0f;

        esp_err_t ret = scd40_read_measurement(&co2_ppm, &temperature_c, &humidity_percent);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG,
                     "SCD40 读数：二氧化碳=%u ppm，温度=%.2f °C，空气湿度=%.2f %%",
                     (unsigned int)co2_ppm,
                     temperature_c,
                     humidity_percent);
        } else {
            ESP_LOGE(TAG, "SCD40 读取失败：%s", esp_err_to_name(ret));
        }

        /*
         * SCD40 周期测量模式内部约每 5 秒更新一次数据。
         * 读取太频繁不会得到新的测量结果，因此任务按 5000 ms 周期运行。
         */
        vTaskDelay(pdMS_TO_TICKS(SCD40_READ_PERIOD_MS));
    }
}

static void soil_task(void *arg)
{
    (void)arg;

    while (1) {
        int raw = 0;
        float moisture_percent = 0.0f;

        esp_err_t ret = soil_sensor_get_moisture(&raw, &moisture_percent);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "土壤湿度读数：原始 raw=%d，湿度=%.1f %%", raw, moisture_percent);
        } else {
            ESP_LOGE(TAG, "土壤湿度读取失败：%s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(SOIL_READ_PERIOD_MS));
    }
}

static void wind_task(void *arg)
{
    (void)arg;

    while (1) {
        int raw = 0;
        int voltage_mv = 0;
        float speed_mps = 0.0f;

        esp_err_t ret = wind_speed_get(&speed_mps, &raw, &voltage_mv);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG,
                     "风速读数：原始 raw=%d，电压=%d mV，风速=%.2f m/s",
                     raw,
                     voltage_mv,
                     speed_mps);
        } else {
            ESP_LOGE(TAG, "风速读取失败：%s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(WIND_READ_PERIOD_MS));
    }
}

static void ds18b20_task(void *arg)
{
    (void)arg;

    while (1) {
        float temperature_c = 0.0f;

        esp_err_t ret = ds18b20_read_temperature(&temperature_c);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "DS18B20 读数：粮仓温度=%.2f °C", temperature_c);
        } else {
            ESP_LOGE(TAG, "DS18B20 读取失败：%s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(DS18B20_READ_PERIOD_MS));
    }
}

void app_main(void)
{
    ESP_ERROR_CHECK(delayed_repeat_app_start());
    ESP_ERROR_CHECK(scd40_i2c_init());
    ESP_ERROR_CHECK(soil_sensor_init());
    ESP_ERROR_CHECK(wind_speed_init());

    bool scd40_ready = false;
    esp_err_t err = scd40_start_periodic_measurement();
    if (err == ESP_OK) {
        scd40_ready = true;
    } else {
        ESP_LOGE(TAG, "SCD40 启动失败，跳过 SCD40 任务：%s", esp_err_to_name(err));
    }

    bool ds18b20_ready = false;
    err = ds18b20_init();
    if (err == ESP_OK) {
        ds18b20_ready = true;
    } else {
        ESP_LOGE(TAG, "DS18B20 初始化失败，跳过 DS18B20 任务：%s", esp_err_to_name(err));
    }

    BaseType_t ret = pdPASS;

    if (scd40_ready) {
        ret = xTaskCreate(scd40_task,
                          "scd40_task",
                          SCD40_TASK_STACK_SIZE,
                          NULL,
                          SCD40_TASK_PRIORITY,
                          NULL);
        if (ret != pdPASS) {
            ESP_LOGE(TAG, "创建 SCD40 读取任务失败");
        }
    }

    ret = xTaskCreate(soil_task,
                      "soil_task",
                      SOIL_TASK_STACK_SIZE,
                      NULL,
                      SOIL_TASK_PRIORITY,
                      NULL);
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "创建土壤湿度读取任务失败");
    }

    ret = xTaskCreate(wind_task,
                      "wind_task",
                      WIND_TASK_STACK_SIZE,
                      NULL,
                      WIND_TASK_PRIORITY,
                      NULL);
    if (ret != pdPASS) {
        ESP_LOGE(TAG, "创建风速读取任务失败");
    }

    if (ds18b20_ready) {
        ret = xTaskCreate(ds18b20_task,
                          "ds18b20_task",
                          DS18B20_TASK_STACK_SIZE,
                          NULL,
                          DS18B20_TASK_PRIORITY,
                          NULL);
        if (ret != pdPASS) {
            ESP_LOGE(TAG, "创建 DS18B20 读取任务失败");
        }
    }

    ESP_LOGI(TAG, "应用启动完成");
}