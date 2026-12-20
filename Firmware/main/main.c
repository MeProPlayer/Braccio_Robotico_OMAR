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
 * CONVENZIONI NEL CODICE
 *  1. se si usa un typedef per elementi primitivi, si mette 
 *     solo un _t alla fine della keyword appena creata
 * 
 *     ESEMPIO
 *     typedef u8 gpio_pin_t
 * 
 *  2. Per quanto riguarda l'uso del typedef per elementi non 
 *     primitivi vale la seguente regola:
 *     
 *     - x_st -> _StructTypedef
 *     - x_et -> _EnumTypedef
 * 
 *     ESEMPIO:
 *     typedef struct pwm_reg_st
 *     
 *     Come mai? Così nelle funzioni di init se vedo un _et so
 *     che ho definito delle costanti (safe to use) da qualche 
 *     parte 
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
    gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_10);
    gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_17);
    gpio_init(GPIO, IO_MUX, REG_INPUT, GPIO_PIN_18);
    adc_init(SENS_SAR, RTC, GPIO_PIN_12, ATTEN_12dB);

    // prototipo non funzionante
    gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_11);
    ledc_init(LED_PWM_controller, SYSTEM, CHANNEL_0, DUTY_RES_14, APB_CLK, TIMER_CH_0, 50);
    ledc_bind(LED_PWM_controller, GPIO, IO_MUX, CHANNEL_0, OUTPUT_NORMAL, DRIVE_PIN_10MA, GPIO_PIN_11);

    u64 millis_old = millis();

    while(true) {
        if (millis() - millis_old < TIME_GAP) {
            continue;
        }
        millis_old = millis();

        analog_t gpio_pin_12_value = adc_read(SENS_SAR, GPIO_PIN_12);
        state_et gpio_pin_10_state = (gpio_pin_12_value > 3048) ? STATE_HIGH : STATE_LOW;
        ESP_LOGI(TAG, "[DEBUG] ADC OUTPUT: %u", gpio_pin_12_value);

        state_et gpio_pin_17_state = gpio_digital_read(GPIO, GPIO_PIN_18);
        gpio_digital_write(GPIO, GPIO_PIN_10, gpio_pin_10_state);
        gpio_digital_write(GPIO, GPIO_PIN_17, gpio_pin_17_state);

        vTaskDelay(1);
    }
}