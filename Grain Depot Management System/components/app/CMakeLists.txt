idf_component_register(
    SRCS "delayed_repeat_app.c"
    INCLUDE_DIRS "."
    REQUIRES low_level_driver debug_tools freertos heap log
)
