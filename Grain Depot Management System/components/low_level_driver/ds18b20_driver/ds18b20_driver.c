#include "ds18b20_driver.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "DS18B20温度";

/*
 * DS18B20 单总线接线：
 * - DQ -> GPIO13。
 * - DQ 外部建议接 4.7k 上拉到 3.3V。
 */
#define DS18B20_DQ_GPIO GPIO_NUM_13

#define DS18B20_CMD_SKIP_ROM          0xCC
#define DS18B20_CMD_CONVERT_T         0x44
#define DS18B20_CMD_READ_SCRATCHPAD   0xBE
#define DS18B20_SCRATCHPAD_SIZE       9
#define DS18B20_CONVERT_T_WAIT_MS     750

static bool s_initialized;
static portMUX_TYPE s_onewire_mux = portMUX_INITIALIZER_UNLOCKED;

static void onewire_drive_low(void)
{
    gpio_set_level(DS18B20_DQ_GPIO, 0);
}

static void onewire_release(void)
{
    gpio_set_level(DS18B20_DQ_GPIO, 1);
}

static int onewire_read_level(void)
{
    return gpio_get_level(DS18B20_DQ_GPIO);
}

static bool onewire_reset_pulse(void)
{
    uint16_t retry = 0;

    onewire_drive_low();
    esp_rom_delay_us(750);
    onewire_release();
    esp_rom_delay_us(15);

    /* 等待 DS18B20 拉低回应（presence pulse），最多等待 200us */
    while ((onewire_read_level() != 0) && (retry < 200)) {
        retry++;
        esp_rom_delay_us(1);
    }
    if (retry >= 200) {
        return false;
    }

    /* 等待 DS18B20 释放总线，最多等待 240us */
    retry = 0;
    while ((onewire_read_level() == 0) && (retry < 240)) {
        retry++;
        esp_rom_delay_us(1);
    }
    if (retry >= 240) {
        return false;
    }

    return true;
}

static void onewire_write_bit(bool bit)
{
    portENTER_CRITICAL(&s_onewire_mux);

    if (bit) {
        onewire_drive_low();
        esp_rom_delay_us(2);
        onewire_release();
        esp_rom_delay_us(60);
    } else {
        onewire_drive_low();
        esp_rom_delay_us(60);
        onewire_release();
        esp_rom_delay_us(2);
    }

    portEXIT_CRITICAL(&s_onewire_mux);
}

static bool onewire_read_bit(void)
{
    bool bit = false;

    portENTER_CRITICAL(&s_onewire_mux);
    onewire_drive_low();
    esp_rom_delay_us(2);
    onewire_release();
    esp_rom_delay_us(12);
    bit = (onewire_read_level() != 0);
    esp_rom_delay_us(50);
    portEXIT_CRITICAL(&s_onewire_mux);

    return bit;
}

static void onewire_write_byte(uint8_t value)
{
    for (int i = 0; i < 8; i++) {
        onewire_write_bit((value & (1U << i)) != 0);
    }
}

static uint8_t onewire_read_byte(void)
{
    uint8_t value = 0;

    for (int i = 0; i < 8; i++) {
        if (onewire_read_bit()) {
            value |= (uint8_t)(1U << i);
        }
    }

    return value;
}

static uint8_t ds18b20_crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0;

    for (size_t i = 0; i < len; i++) {
        uint8_t in_byte = data[i];

        for (int bit = 0; bit < 8; bit++) {
            uint8_t mix = (crc ^ in_byte) & 0x01;
            crc >>= 1;
            if (mix != 0) {
                crc ^= 0x8C;
            }
            in_byte >>= 1;
        }
    }

    return crc;
}

static esp_err_t ds18b20_check_presence(void)
{
    ESP_RETURN_ON_FALSE(onewire_reset_pulse(), ESP_ERR_NOT_FOUND, TAG, "未检测到 DS18B20，应检查 GPIO13 和上拉电阻");
    return ESP_OK;
}

esp_err_t ds18b20_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    /*
     * 1-Wire 总线空闲时由上拉电阻保持高电平，主机和设备只主动拉低。
     * GPIO_MODE_INPUT_OUTPUT_OD 可以让 ESP32-S3 以开漏方式驱动 DQ。
     */
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << DS18B20_DQ_GPIO,
        .mode = GPIO_MODE_INPUT_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&io_conf), TAG, "配置 DS18B20 GPIO 失败");
    onewire_release();

    ESP_RETURN_ON_ERROR(ds18b20_check_presence(), TAG, "DS18B20 初始化检测失败");

    s_initialized = true;
    ESP_LOGI(TAG, "DS18B20 初始化完成：DQ=GPIO%d，1-Wire 单总线", DS18B20_DQ_GPIO);
    return ESP_OK;
}

esp_err_t ds18b20_read_temperature(float *temperature_c_out)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "DS18B20 尚未初始化");
    ESP_RETURN_ON_FALSE(temperature_c_out != NULL, ESP_ERR_INVALID_ARG, TAG, "输出参数指针为空");

    ESP_RETURN_ON_ERROR(ds18b20_check_presence(), TAG, "温度转换前未检测到 DS18B20");
    onewire_write_byte(DS18B20_CMD_SKIP_ROM);
    onewire_write_byte(DS18B20_CMD_CONVERT_T);

    /*
     * DS18B20 默认 12-bit 分辨率，最大转换时间 750 ms。
     * 粮仓温度变化慢，任务阻塞等待一次转换即可。
     */
    vTaskDelay(pdMS_TO_TICKS(DS18B20_CONVERT_T_WAIT_MS));

    ESP_RETURN_ON_ERROR(ds18b20_check_presence(), TAG, "读取 scratchpad 前未检测到 DS18B20");
    onewire_write_byte(DS18B20_CMD_SKIP_ROM);
    onewire_write_byte(DS18B20_CMD_READ_SCRATCHPAD);

    uint8_t scratchpad[DS18B20_SCRATCHPAD_SIZE] = {0};
    for (size_t i = 0; i < sizeof(scratchpad); i++) {
        scratchpad[i] = onewire_read_byte();
    }

    uint8_t crc = ds18b20_crc8(scratchpad, DS18B20_SCRATCHPAD_SIZE - 1);
    ESP_RETURN_ON_FALSE(crc == scratchpad[DS18B20_SCRATCHPAD_SIZE - 1],
                        ESP_ERR_INVALID_CRC,
                        TAG,
                        "DS18B20 scratchpad CRC 校验失败");

    int16_t raw = (int16_t)(((uint16_t)scratchpad[1] << 8) | scratchpad[0]);
    *temperature_c_out = (float)raw / 16.0f;

    return ESP_OK;
}
