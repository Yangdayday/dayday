idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES app low_level_driver freertos log
)