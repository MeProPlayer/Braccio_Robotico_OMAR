#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "types.h"
#include "s3_hal.h"
#include "s3_uart.h"
#include "s3_gpio.h"
#include "s3_adc.h"
#include "s3_ledc.h"

#define ARR_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

#define TIME_GAP 16

/*
 *     x_st -> _StructTypedef
 *     x_et -> _EnumTypedef
 */

// TODO: pag 497 definire gli altri registri per i gpio e finire ledc_bind

void app_main(void) {
    const char *TAG = "main";
    // esp_log_config_t configs = {
    //     .opts = {
    //         .log_level = ESP_LOG_INFO,                   // Set log level
    //         .constrained_env = false,                    // Specify constrained environment
    //         .require_formatting = true,                  // Enable formatting
    //         .dis_color = ESP_LOG_COLOR_DISABLED,         // Use global color setting
    //         .dis_timestamp = ESP_LOG_TIMESTAMP_DISABLED, // Use global timestamp setting
    //         .reserved = 0,                               // Reserved for future use
    //     }
    // };
    // esp_log_level_set("*", ESP_LOG_INFO);

    // typedef enum {
    //     ESP_LOG_NONE,       !< No log output
    //     ESP_LOG_ERROR,      !< Critical errors, software module can not recover on its own
    //     ESP_LOG_WARN,       !< Error conditions from which recovery measures have been taken
    //     ESP_LOG_INFO,       !< Information messages which describe normal flow of events
    //     ESP_LOG_DEBUG,      !< Extra information which is not necessary for normal use (values, pointers, sizes, etc).
    //     ESP_LOG_VERBOSE     !< Bigger chunks of debugging information, or frequent messages which can potentially flood the output.
    // } esp_log_level_t;

    // gpio_set_reg(GPIO, REG_INPUT, GPIO_PIN_36);
    // gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_10);
    // gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_17);
    // gpio_init(GPIO, IO_MUX, REG_INPUT, GPIO_PIN_18);
    // adc_init(SENS_SAR, RTC, GPIO_PIN_12, ATTEN_12dB);

    gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_10);
    ledc_init(LED_PWM_controller, SYSTEM, CHANNEL_0, DUTY_RES_14, APB_CLK, TIMER_CH_0, 1000);
    ledc_bind(LED_PWM_controller, GPIO, IO_MUX, CHANNEL_0, OUTPUT_NORMAL, DRIVE_PIN_10MA, GPIO_PIN_10);
    ESP_LOGI("main", "GPIO_ENABLE:     0x%08lx", GPIO->ENABLE);
    ledc_set_duty(LED_PWM_controller, CHANNEL_0, 0); // 50%
    ledc_set_hpoint(LED_PWM_controller, CHANNEL_0, 0); // ledc_init already sets it to 0
    ledc_set_idle_lv(LED_PWM_controller, CHANNEL_0, STATE_LOW);
    ledc_set_sig_out(LED_PWM_controller, CHANNEL_0, STATE_HIGH); // should be called in the loop to toggle (eeh not ideal)

    u64 millis_old = millis();
    int duty_per = 1;

    while(1) {
        if (millis() - millis_old < TIME_GAP) {
            vTaskDelay(1);
            continue;
        }
        millis_old = millis();

        // analog_t gpio_pin_12_value = adc_read(SENS_SAR, GPIO_PIN_12);
        // state_et gpio_pin_10_state = (gpio_pin_12_value > 3048) ? STATE_HIGH : STATE_LOW;
        // ESP_LOGI(TAG, "[DEBUG] ADC OUTPUT: %u", gpio_pin_12_value);

        // state_et gpio_pin_17_state = gpio_digital_read(GPIO, GPIO_PIN_18);
        // gpio_digital_write(GPIO, GPIO_PIN_10, gpio_pin_10_state);
        // gpio_digital_write(GPIO, GPIO_PIN_17, gpio_pin_17_state);

        if (duty_per + 1 > 100)
            duty_per = 1;
        else
            duty_per++;

        ledc_set_duty(LED_PWM_controller, CHANNEL_0, duty_per);
        ESP_LOGI(TAG, "[DEBUG] duty_per: %i.", duty_per);
    }
}