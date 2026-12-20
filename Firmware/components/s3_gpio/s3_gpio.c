#include "s3_gpio.h"
#include "types.h"

void gpio_set_reg(gpio_reg_st *reg, io_mux_reg_st *io_reg, const reg_type_et rtype, gpio_pin_t pin) {
    if (!reg || pin > NUM_PINS || rtype > REG_COUNT)
        return;
    
    bool over_31 = false;
    if (pin > GPIO_PIN_31) {
        pin -= GPIO_PIN_32;
        over_31 = true;
    }

    switch (rtype) {
    case REG_OUTPUT:
        volatile u32 *enable_out = over_31 ? &reg->ENABLE1_W1TS : &reg->ENABLE_W1TS;
        *enable_out = (1U << pin);
        break;

    case REG_INPUT:
        volatile u32 *enable_in = over_31 ? &reg->ENABLE1_W1TC : &reg->ENABLE_W1TC;
        *enable_in = (1U << pin);
        io_reg->GPIO_CONF[pin] |= (1U << IO_MUX_FUN_IE);
        break;

    default: break;
    }
}

void gpio_digital_write(gpio_reg_st *reg, gpio_pin_t pin, const state_et pstate) {
    if (!reg || pin > NUM_PINS || pstate > STATE_COUNT)
        return;

    bool over_31 = false;  
    if (pin > GPIO_PIN_31) {
        pin -= GPIO_PIN_32;
        over_31 = true;
    }

    /*
     * W1TS (Write 1 To Set):   These registers set bits to 1 without affecting other bits 
     * W1TC (Write 1 To Clear): These registers clear bits to 0 without affecting other bits
     */

    volatile u32 *write_reg = NULL;
    // as long as pstate is not anything other than 0 and 1
    if (over_31)
        write_reg = (bool)pstate ? &reg->OUT1_W1TS : &reg->OUT1_W1TC;
    else
        write_reg = (bool)pstate ? &reg->OUT_W1TS : &reg->OUT_W1TC;

    *write_reg = (1U << pin);
}

void gpio_digital_toggle(gpio_reg_st *reg, gpio_pin_t pin) {
    if (!reg || pin > NUM_PINS)
        return;

    volatile u32 *toggle_reg = NULL;
    if (pin > GPIO_PIN_31) {
        pin -= GPIO_PIN_32;
        toggle_reg = &reg->OUT1;
    } else
        toggle_reg = &reg->OUT;

    *toggle_reg ^= (1U << pin);
}

state_et gpio_digital_read(gpio_reg_st *reg, gpio_pin_t pin) {
    if (!reg || pin > NUM_PINS)
        return STATE_ERROR;

    volatile u32 *read_reg = NULL;
    if (pin > GPIO_PIN_31) {
        pin -= GPIO_PIN_32;
        read_reg = &reg->IN1;
    } else
        read_reg = &reg->IN;

    // return ((enum state)(*read_reg & (1U << pin)));
    return (*read_reg & (1U << pin)) ? STATE_HIGH : STATE_LOW;
}