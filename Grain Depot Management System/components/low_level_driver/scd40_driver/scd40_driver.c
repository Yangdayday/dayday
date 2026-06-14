#include "scd40_driver.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "SCD40传感器";

#define SCD40_I2C_PORT        I2C_NUM_0
#define SCD40_I2C_SDA_GPIO    GPIO_NUM_16
#define SCD40_I2C_SCL_GPIO    GPIO_NUM_17
#define SCD40_I2C_FREQ_HZ     100000
#define SCD40_I2C_ADDR        0x62
#define SCD40_I2C_TIMEOUT_MS  1000

#define SCD40_CMD_START_PERIODIC_MSB 0x21
#define SCD40_CMD_START_PERIODIC_LSB 0xB1
#define SCD40_CMD_READ_MEAS_MSB      0xEC
#define SCD40_CMD_READ_MEAS_LSB      0x05

static i2c_master_bus_handle_t s_i2c_bus;
static i2c_master_dev_handle_t s_scd40_dev;
static bool s_initialized;

esp_err_t scd40_i2c_init(void)
{
    if (s_initialized) {
        return ESP_OK;
    }

    /*
     * i2c_master_bus_config_t：配置 ESP32-S3 的 I2C 主机总线。
     *
     * SCD40 是 I2C 从设备，ESP32-S3 作为 master 产生 SCL 时钟，并通过 SDA
     * 发送命令、读取测量数据。100 kHz 是标准模式，稳定性最好。
     */
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = SCD40_I2C_PORT,
        .sda_io_num = SCD40_I2C_SDA_GPIO,
        .scl_io_num = SCD40_I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags = {
            .enable_internal_pullup = true,
        },
    };
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus_cfg, &s_i2c_bus), TAG, "创建 I2C 总线失败");

    /*
     * i2c_device_config_t：把 SCD40 这个从设备挂到 I2C 总线上。
     * device_address 是 7-bit 地址，SCD40 固定为 0x62。
     */
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SCD40_I2C_ADDR,
        .scl_speed_hz = SCD40_I2C_FREQ_HZ,
    };
    ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(s_i2c_bus, &dev_cfg, &s_scd40_dev),
                        TAG,
                        "添加 SCD40 设备到 I2C 总线失败");

    s_initialized = true;
    ESP_LOGI(TAG, "SCD40 I2C 初始化完成：端口=%d，SDA=%d，SCL=%d，频率=%d Hz，地址=0x%02X",
             SCD40_I2C_PORT,
             SCD40_I2C_SDA_GPIO,
             SCD40_I2C_SCL_GPIO,
             SCD40_I2C_FREQ_HZ,
             SCD40_I2C_ADDR);
    return ESP_OK;
}

esp_err_t scd40_start_periodic_measurement(void)
{
    const uint8_t cmd[] = {
        SCD40_CMD_START_PERIODIC_MSB,
        SCD40_CMD_START_PERIODIC_LSB,
    };

    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "SCD40 I2C 尚未初始化");
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s_scd40_dev, cmd, sizeof(cmd), SCD40_I2C_TIMEOUT_MS),
                        TAG,
                        "启动周期测量失败");

    ESP_LOGI(TAG, "SCD40 周期测量已启动");
    return ESP_OK;
}

esp_err_t scd40_read_measurement(uint16_t *co2, float *temp, float *humidity)
{
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "SCD40 I2C 尚未初始化");
    ESP_RETURN_ON_FALSE((co2 != NULL) && (temp != NULL) && (humidity != NULL),
                        ESP_ERR_INVALID_ARG,
                        TAG,
                        "输出参数指针为空");

    const uint8_t cmd[] = {
        SCD40_CMD_READ_MEAS_MSB,
        SCD40_CMD_READ_MEAS_LSB,
    };
    uint8_t data[9] = {0};

    /*
     * SCD40 读取流程：
     * 1. 先发送 read measurement 命令 0xEC05。
     * 2. 等待至少 1 ms，让传感器准备好返回数据。
     * 3. 读取 9 字节：CO2(2)+CRC(1)+Temp(2)+CRC(1)+Hum(2)+CRC(1)。
     *
     * 这里按用户要求读取并解析数据，暂不校验 CRC。
     */
    ESP_RETURN_ON_ERROR(i2c_master_transmit(s_scd40_dev, cmd, sizeof(cmd), SCD40_I2C_TIMEOUT_MS),
                        TAG,
                        "发送读取测量值命令失败");
    vTaskDelay(pdMS_TO_TICKS(1));
    ESP_RETURN_ON_ERROR(i2c_master_receive(s_scd40_dev, data, sizeof(data), SCD40_I2C_TIMEOUT_MS),
                        TAG,
                        "读取测量数据失败");

    uint16_t co2_raw = ((uint16_t)data[0] << 8) | data[1];
    uint16_t temp_raw = ((uint16_t)data[3] << 8) | data[4];
    uint16_t hum_raw = ((uint16_t)data[6] << 8) | data[7];

    *co2 = co2_raw;
    *temp = -45.0f + 175.0f * ((float)temp_raw / 65535.0f);
    *humidity = 100.0f * ((float)hum_raw / 65535.0f);

    return ESP_OK;
}
