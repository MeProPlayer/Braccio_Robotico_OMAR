#ifndef LEDC_H_
#define LEDC_H_

#include "types.h"
#include "s3_hal.h"
#include "s3_gpio.h"

// LED_PWM_controller 0x6001_9000

typedef enum : u8 {
    DUTY_RES_10 = 10,
    DUTY_RES_11 = 11,
    DUTY_RES_12 = 12,
    DUTY_RES_13 = 13,
    DUTY_RES_14 = 14,
    DUTY_RES_COUNT = 5,
} ledc_duty_res_et;

typedef enum : u8 {
    TIMER_CH_0,
    TIMER_CH_1,
    TIMER_CH_2,
    TIMER_CH_3,
    TIMER_CH_TIMER_COUNT,
} timer_ch_et;

typedef enum : u8 {
    CHANNEL_0,
    CHANNEL_1,
    CHANNEL_2,
    CHANNEL_3,
    CHANNEL_4,
    CHANNEL_5,
    CHANNEL_6,
    CHANNEL_7,
    CHANNEL_COUNT,
} channel_et;

typedef enum : u8 {
    OUTPUT_NORMAL,
    OUTPUT_OPEN_DRAIN,
    OUTPUT_COUNT,
} output_mode_et;

typedef enum : u8 {
    DRIVE_PIN_5MA,
    DRIVE_PIN_10MA,
    DRIVE_PIN_20MA,
    DRIVE_PIN_40MA,
    DRIVE_PIN_COUNT,
} drive_pin_strenght_et;

struct channel {
    volatile u32 CONF0;
    volatile u32 HPOINT;
    volatile u32 DUTY;
    volatile u32 CONF1;
    volatile u32 DUTY_R;
};

struct timer {
    volatile u32 CONF;
    volatile u32 VALUE;
};

typedef struct {
    struct channel     CH[9];        // 0x0000 - 0x009C
    struct timer       TIMER[4];     // 0x00A0 - 0x00BC
    volatile u32       INT_RAW;      // 0x00C0
    volatile u32       INT_ST;       // 0x00C4
    volatile u32       INT_ENA;      // 0x00C8
    volatile u32       INT_CLR;      // 0x00CC
    volatile u32       CONF_REG;     // 0x00D0
    const volatile u32 reserved[10]; // 0x00D4 - 0x00F8
    volatile u32       DATE;         // 0x00FC
} led_pwm_controller_st;

#define LED_PWM_controller ((led_pwm_controller_st *)(0x60019000))

#define SYSTEM_LEDC_CLK_EN 11
#define SYSTEM_LEDC_RST    11

#define LEDC_APB_CLK_SEL     0
#define LED_CLK_DIV_TIMERx   4
#define LEDC_TIMERx_DUTY_RES 0

#define LEDC_TIMER_SEL_CHn 0

#define LEDC_OVF_CNT_EN_CHn 15
#define LEDC_OVF_CNT_CH0_INT_ENA 12

#define LEDC_OVF_CNT_CH0_INT_RAW 12

#define LEDC_TIMERx_PARA_UP 25

/*
 * To use the LED PWM peripheral, the APB_CLK signal to the LED PWM has to
 * be enabled. The APB_CLK signal to LED PWM can be enabled by setting the SYSTEM_LEDC_CLK_EN field in
 * the register SYSTEM_PERIP_CLK_EN0_REG and be reset via software by setting the SYSTEM_LEDC_RST field
 * in the register SYSTEM_PERIP_RST_EN0_REG.
 * • APB_CLK: Set LEDC_APB_CLK_SEL[1:0] to 1
 * • RC_FAST_CLK: Set LEDC_APB_CLK_SEL[1:0] to 2
 * • XTAL_CLK: Set LEDC_APB_CLK_SEL[1:0] to 3
 * 
 * 1 - Timer Configuration by specifying the PWM signal's frequency and duty cycle resolution.
 * 2 - Channel Configuration by associating it with the timer and GPIO to output the PWM signal.
 * 3 - Change PWM Signal that drives the output in order to change LED's intensity. This can be
 *     done under the full control of software or with hardware fading functions.
 */

// Output signal in Table 6.11-1, 73 - 80. (we'll use offsets)
#define ledc_ls_sig_out0 73

bool ledc_init(led_pwm_controller_st *reg, system_reg_st *sys_reg, const channel_et channel, const ledc_duty_res_et duty_res, const clk_mode_et clk_mode, const timer_ch_et timer_sel_ch, const u32 fpwm);
bool ledc_bind(led_pwm_controller_st *reg, gpio_reg_st *gpio_reg, io_mux_reg_st *io_mux_reg, const channel_et channel, output_mode_et output_mode, drive_pin_strenght_et drive_strenght, const gpio_pin_t pin); // Should probably be called after gpio_init
bool ledc_set_duty(led_pwm_controller_st *reg, const channel_et channel, const u8 duty_percentage); // Used to dinamically change the duty


#endif