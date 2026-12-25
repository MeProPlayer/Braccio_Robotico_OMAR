#include "s3_adc.h"
#include "s3_gpio.h"

bool adc_init(sens_sar_st *sens_reg, rtc_reg_st *rtc_reg, gpio_pin_t pin, const attenuation_et atten) {
    if (!sens_reg || !rtc_reg || pin < GPIO_PIN_1 || pin > GPIO_PIN_20 || atten > ATTEN_COUNT)
        return false;
    
    gpio_pin_t channel = 0;
    volatile u32 *adc_atten_reg = NULL;
    volatile u32 *rtc_pad_pin_reg = (volatile u32 *)(&rtc_reg->IO_TOUCH_PAD[0] + pin);
    if (pin > GPIO_PIN_10) {
        channel = pin - GPIO_PIN_11;
        adc_atten_reg = &sens_reg->ATTEN2;
        sens_reg->MEAS2_MUX |= (1U << SENS_SARn_DIG_FORCE);
    } else {
        channel = pin - GPIO_PIN_1;
        adc_atten_reg = &sens_reg->ATTEN1;
        sens_reg->MEAS1_MUX &= ~(1U << SENS_SARn_DIG_FORCE); // non voglio farlo controllare da dig, gig
    }

    *adc_atten_reg &= ~(3U << (SENS_SARn_ATTEN + 2 * channel));
    *adc_atten_reg |= (atten << (SENS_SARn_ATTEN + 2 * channel));

    *rtc_pad_pin_reg |= (1U << RTC_IO_RTC_PADn_MUX_SEL);
    *rtc_pad_pin_reg &= ~((1U << RTC_IO_RTC_PADn_FUN_IE) 
                     |    (3U << RTC_IO_RTC_PADn_FUN_SEL));
    rtc_reg->GPIO_ENABLE_W1TC = (1U << (RTC_GPIO_ENABLE_W1TC + pin));

    sens_reg->PERI_CLK_GATE_CONF &= ~((1U << SENS_IOMUX_CLK_EN) | (1U << SENS_SARADC_CLK_EN));
    sens_reg->PERI_CLK_GATE_CONF |= (1U << SENS_IOMUX_CLK_EN) | (1U << SENS_SARADC_CLK_EN);

    sens_reg->POWER_XPD_SAR &= ~(3U << SENS_FORCE_XPD_SAR);
    sens_reg->POWER_XPD_SAR |= (3U << SENS_FORCE_XPD_SAR);

    return true;
}

void adc_read_config(volatile u32 *adc_reg, const gpio_pin_t pin) {
    *adc_reg &= ~(0x03FF << SENS_SARn_EN_PAD);
    *adc_reg |= (1U << (SENS_SARn_EN_PAD + pin)) 
             |  (1U << SENS_SARn_EN_PAD_FORCE)
             |  (1U << SENS_MEASn_START_FORCE);

    *adc_reg &= ~(1U << SENS_MEASn_START_SAR);
    *adc_reg |= (1U << SENS_MEASn_START_SAR);
}

analog_t adc_read(sens_sar_st *reg, gpio_pin_t pin) {
    if (!reg || pin < GPIO_PIN_1 || pin > GPIO_PIN_20)
        return 0;

    volatile u32 *adc_reg = NULL;
    if (pin > GPIO_PIN_10) {
        pin -= GPIO_PIN_11;
        adc_reg = &SENS_SAR->MEAS2_CTRL2; 
    } else {
        pin -= GPIO_PIN_1;
        adc_reg = &SENS_SAR->MEAS1_CTRL2; 
    }

    adc_read_config(adc_reg, pin);
    
    while (!(*adc_reg & (1U << SENS_MEASn_DONE_SAR))) { /* and now we wait */ }

    analog_t value = (*adc_reg >> SENS_MEASn_DATA_SAR) & 0x0FFF;

    return value;
}

analog_t adc_read_samples(sens_sar_st *reg, gpio_pin_t pin, const u16 samples) {
    if (!reg || pin < GPIO_PIN_1 || pin > GPIO_PIN_20 || samples > 15)
        return 0;

    volatile u32 *adc_reg = NULL;
    if (pin > GPIO_PIN_10) {
        pin -= GPIO_PIN_11;
        adc_reg = &SENS_SAR->MEAS2_CTRL2; 
    } else {
        pin -= GPIO_PIN_1;
        adc_reg = &SENS_SAR->MEAS1_CTRL2; 
    }
    
    adc_read_config(adc_reg, pin);

    analog_t value = 0;
    for (int i = 0; i < samples; i++) {
        while (!(*adc_reg & (1U << SENS_MEASn_DONE_SAR))) { /* and now we wait again */ }

        value += (*adc_reg >> SENS_MEASn_DATA_SAR) & 0x0FFF;
    }
    analog_t val_avg = value / (f32)samples;

    return val_avg;
}