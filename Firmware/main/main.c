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
 *      x_st -> _StructTypedef
 *      x_et -> _EnumTypedef
 */

void app_main(void) {
    adc_init(SENS_SAR, RTC, GPIO_PIN_12, ATTEN_12dB);

    gpio_init(GPIO, IO_MUX, REG_OUTPUT, GPIO_PIN_10);
    ledc_init(LED_PWM_controller, SYSTEM, CHANNEL_0, DUTY_RES_14, APB_CLK, TIMER_CH_0, 1000);
    ledc_bind(LED_PWM_controller, GPIO, IO_MUX, CHANNEL_0, OUTPUT_NORMAL, DRIVE_PIN_10MA, GPIO_PIN_10);
    ledc_set_duty(LED_PWM_controller, CHANNEL_0, 0); // 50%
    ledc_set_hpoint(LED_PWM_controller, CHANNEL_0, 0); // ledc_init already sets it to 0
    ledc_set_idle_lv(LED_PWM_controller, CHANNEL_0, STATE_LOW);
    ledc_set_sig_out(LED_PWM_controller, CHANNEL_0, STATE_HIGH); // should be called in the loop to toggle (eeh not ideal)

    u64 millis_old = millis();

    while(1) {
        if (millis() - millis_old < TIME_GAP) {
            vTaskDelay(1);
            continue;
        }
        millis_old = millis();

        const analog_t duty_per = adc_read_samples(SENS_SAR, GPIO_PIN_12, 15);
        const analog_t duty_per_norm = ADC_NORM(duty_per, ADC_OFFSET_12dB, ADC_MULT_12dB);

        ledc_set_duty(LED_PWM_controller, CHANNEL_0, duty_per_norm / 40.95);
    }
}