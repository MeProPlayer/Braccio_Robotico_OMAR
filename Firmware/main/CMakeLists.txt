idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES types s3_hal s3_gpio s3_uart s3_adc s3_ledc
)