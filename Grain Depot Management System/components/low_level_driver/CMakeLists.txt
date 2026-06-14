idf_component_register(
    SRCS
        "ds18b20_driver/ds18b20_driver.c"
        "inmp441_driver/inmp441_driver.c"
        "max98357_driver/max98357_driver.c"
        "scd40_driver/scd40_driver.c"
        "soil_sensor_driver/soil_sensor_driver.c"
        "wind_speed_driver/wind_speed_driver.c"
    INCLUDE_DIRS
        "ds18b20_driver"
        "inmp441_driver"
        "max98357_driver"
        "scd40_driver"
        "soil_sensor_driver"
        "wind_speed_driver"
        "config"
    REQUIRES driver esp_adc esp_rom freertos log esp_timer
)