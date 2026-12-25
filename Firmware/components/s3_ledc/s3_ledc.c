#include "s3_ledc.h"
#include "esp_log.h"

/* 
 * Ship it to prod, we'll test it later.
 */

const u32 INPUT_FREQ[CLK_COUNT] = { // termporary fix
    0x0000000,
    0x4C4B400, // 80 milion
    0x10B0760, // 17.5 milion
    0x2625A00  // 40 milion
};

bool ledc_init(led_pwm_controller_st *reg, system_reg_st *sys_reg, const channel_et channel, const ledc_duty_res_et duty_res, const clk_mode_et clk_mode, const timer_ch_et timer_sel_ch, const u32 fpwm) {
    if (!reg || !sys_reg || channel >= CHANNEL_COUNT || clk_mode >= CLK_COUNT || timer_sel_ch >= TIMER_CH_COUNT)
        return false;

    sys_reg->PERIP_CLK_EN0 |= (1U << SYSTEM_LEDC_CLK_EN);
    sys_reg->PERIP_RST_EN0 |= (1U << SYSTEM_LEDC_RST);
    sys_reg->PERIP_RST_EN0 &= ~(1U << SYSTEM_LEDC_RST);
    
    reg->CONF_REG &= ~(3U << LEDC_APB_CLK_SEL);
    reg->CONF_REG |= (clk_mode << LEDC_APB_CLK_SEL);

    reg->TIMER[timer_sel_ch].CONF &= ~(0x3FFFFF << LEDC_TIMERx_DUTY_RES);
    reg->TIMER[timer_sel_ch].CONF |= (duty_res << LEDC_TIMERx_DUTY_RES);
 
    const u32 LEDC_CLK_DIV_mask = INPUT_FREQ[clk_mode] / (fpwm * (u16)(1U << duty_res));
    const u32 A_offset = 8;

    reg->TIMER[timer_sel_ch].CONF |= (LEDC_CLK_DIV_mask << (LED_CLK_DIV_TIMERx + A_offset));

    reg->TIMER[timer_sel_ch].CONF &= ~(1U << LEDC_TIMERx_RST);
    reg->TIMER[timer_sel_ch].CONF |= (1U << LEDC_TIMERx_PARA_UP);

    reg->CH[channel].HPOINT &= ~(0x3FFF << LEDC_HPOINT_CHn);
    reg->CH[channel].CONF0 &= ~(3U << LEDC_TIMER_SEL_CHn);
    reg->CH[channel].CONF0 |= (timer_sel_ch << LEDC_TIMER_SEL_CHn);

    reg->CH[channel].CONF0 |= (1U << LEDC_OVF_CNT_EN_CHn);
    reg->CH[channel].CONF0 |= (1U << LEDC_PARA_UP_CHn);

    reg->INT_ENA |= (1U << (LEDC_OVF_CNT_CH0_INT_ENA + channel));
    
    while(!((reg->INT_RAW >> (LEDC_OVF_CNT_CH0_INT_RAW + channel)) & 1U)) { /* waiting... */ }

    return true;
}

bool ledc_bind(led_pwm_controller_st *reg, gpio_reg_st *gpio_reg, io_mux_reg_st *io_mux_reg, const channel_et channel, output_mode_et output_mode, drive_pin_strenght_et drive_strenght, const gpio_pin_t pin) {
    if (!reg || !gpio_reg || !io_mux_reg || channel >= CHANNEL_COUNT || output_mode >= OUTPUT_COUNT || drive_strenght >= DRIVE_PIN_COUNT || pin > GPIO_PIN_48 || (pin > GPIO_PIN_21 && pin < GPIO_PIN_26))
        return false;
        
    gpio_reg->FUNC_OUT_SEL_CFG[pin] &= ~(0x1FF << GPIO_FUNCx_OUT_SEL);
    
    /*
     * ERR_CHECK(!reg || !gpio_reg || !io_mux_reg,                               ERROR_INVALID_REG);
     * ERR_CHECK(channel > CHANNEL_COUNT,                                        ERROR_INVALID_CHANNEL);
     * ERR_CHECK(output_mode > OUTPUT_COUNT || drive_strenght > DRIVE_PIN_COUNT, ERROR_INVALID_VALUE);
     * ERR_CHECK(pin > GPIO_PIN_48 || pin > GPIO_PIN_21 || pin < GPIO_PIN_26,    ERROR_INVALID_GPIO);
     */

    gpio_reg->FUNC_OUT_SEL_CFG[pin] |= ((ledc_ls_sig_out0 + channel) << GPIO_FUNCx_OUT_SEL);

    gpio_reg->FUNC_OUT_SEL_CFG[pin] &= ~(1U << GPIO_FUNCx_OEN_SEL);

    if (output_mode == OUTPUT_NORMAL)
        gpio_reg->PIN[pin] &= ~(1U << GPIO_PINx_PAD_DRIVER);
    else if(output_mode == OUTPUT_OPEN_DRAIN)
        gpio_reg->PIN[pin] |= (1U << GPIO_PINx_PAD_DRIVER);

    gpio_reg->PIN[pin] &= ~(1U << GPIO_PINx_PAD_DRIVER);

    io_mux_reg->GPIO_CONF[pin] &= ~(7U << IO_MUX_MCU_SEL);
    io_mux_reg->GPIO_CONF[pin] |= (1U << IO_MUX_MCU_SEL);

    if (pin == GPIO_PIN_17 || pin == GPIO_PIN_18) {
        if (drive_strenght == DRIVE_PIN_10MA)
            drive_strenght = DRIVE_PIN_20MA;
        else if (drive_strenght == DRIVE_PIN_20MA)
            drive_strenght = DRIVE_PIN_10MA;
    }

    io_mux_reg->GPIO_CONF[pin] &= ~(3U << IO_MUX_FUN_DRV);
    io_mux_reg->GPIO_CONF[pin] |= (drive_strenght << IO_MUX_FUN_DRV);

    io_mux_reg->GPIO_CONF[pin] &= ~((1U << IO_MUX_MCU_WPD) | (1U << IO_MUX_MCU_WPU));
    
    return true;
}

bool ledc_set_hpoint(led_pwm_controller_st *reg, const channel_et channel, const u16 hpoint) {
    if (!reg || channel >= CHANNEL_COUNT || hpoint > 0x3FFF)
        return false;

    reg->CH[channel].HPOINT &= ~(0x3FFF << LEDC_HPOINT_CHn);
    reg->CH[channel].HPOINT |= (hpoint << LEDC_HPOINT_CHn);

    reg->CH[channel].CONF0 |= (1U << LEDC_PARA_UP_CHn);

    return true;
}

bool ledc_set_duty(led_pwm_controller_st *reg, const channel_et channel, const u8 duty_percentage) {
    if (!reg || channel >= CHANNEL_COUNT || duty_percentage > 100)
        return false;

    const u32 duty_res = (reg->TIMER[channel].CONF >> LEDC_TIMERx_DUTY_RES) & 0x0F;
    const u16 duty_bits = (duty_percentage * (u16)(1U << duty_res)) / 100;
    
    const u8 int_part_off = 4;
    reg->CH[channel].DUTY &= ~(0x7FFFF << LEDC_DUTY_CHn);
    reg->CH[channel].DUTY |= (duty_bits << (LEDC_DUTY_CHn + int_part_off));

    reg->CH[channel].CONF0 |= (1U << LEDC_PARA_UP_CHn);

    return true;
}

bool ledc_set_idle_lv(led_pwm_controller_st *reg, const channel_et channel, state_et state) {
    if (!reg || channel > CHANNEL_COUNT || state >= STATE_COUNT)
        return false;

    switch(state) {
    case STATE_HIGH:
        reg->CH[channel].CONF0 |= (1U << LEDC_IDLE_LV_CHn);
        break;

    case STATE_LOW:
        reg->CH[channel].CONF0 &= ~(1U << LEDC_IDLE_LV_CHn);
        break;

    default: break;
    }

    return true;
}

bool ledc_set_sig_out(led_pwm_controller_st *reg, const channel_et channel, state_et state) {
    if (!reg || channel > CHANNEL_COUNT || state >= STATE_COUNT)
        return false;

    switch(state) {
    case STATE_HIGH:
        reg->CH[channel].CONF0 |= (1U << LEDC_SIG_OUT_EN_CHn);
        break;

    case STATE_LOW:
        reg->CH[channel].CONF0 &= ~(1U << LEDC_SIG_OUT_EN_CHn);
        break;

    default: break;
    }
    
    reg->CH[channel].CONF0 |= (1U << LEDC_PARA_UP_CHn);

    return true;
}