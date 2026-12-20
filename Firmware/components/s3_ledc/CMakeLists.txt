idf_component_register(
    SRCS "s3_ledc.c"
    INCLUDE_DIRS "include"
    REQUIRES s3_hal types s3_gpio
)