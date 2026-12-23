#ifndef GPIO_H_
#define GPIO_H_

#include "types.h"

#define NUM_PINS 48

typedef enum : u8 {
    REG_INPUT,
    REG_OUTPUT,
    REG_COUNT,
    REG_OUTPUT,
} reg_type_et;

typedef enum : u8 {
    STATE_LOW = 0,
    STATE_HIGH = 1,
    STATE_ERROR = 2,
    STATE_COUNT = STATE_ERROR
} state_et;

// const char *gpio_state_log[] = { "LOW", "HIGH", "ERROR" };

typedef struct {
    volatile u32       BT_SELECT;            // 0x0000
    volatile u32       OUT;                  // 0x0004
    volatile u32       OUT_W1TS;             // 0x0008
    volatile u32       OUT_W1TC;             // 0x000C
    volatile u32       OUT1;                 // 0x0010
    volatile u32       OUT1_W1TS;            // 0x0014
    volatile u32       OUT1_W1TC;            // 0x0018
    volatile u32       SDIO_SELECT;          // 0x001C
    volatile u32       ENABLE;               // 0x0020 | PIN 0 - PIN 31
    volatile u32       ENABLE_W1TS;          // 0x0024
    volatile u32       ENABLE_W1TC;          // 0x0028
    volatile u32       ENABLE1;              // 0x002C | PIN 32 - PIN 48
    volatile u32       ENABLE1_W1TS;         // 0x0030
    volatile u32       ENABLE1_W1TC;         // 0x0034
    volatile u32       STRAP;                // 0x0038
    volatile u32       IN;                   // 0x003C
    volatile u32       IN1;                  // 0x0040
    volatile u32       STATUS;               // 0x0044
    volatile u32       STATUS_W1TS;          // 0x0048
    volatile u32       STATUS_W1TC;          // 0x004C
    volatile u32       STATUS1;              // 0x0050
    volatile u32       STATUS1_W1TS;         // 0x0054
    volatile u32       STATUS1_W1TC;         // 0x0058
    volatile u32       CPU_INT;              // 0x005C
    volatile u32       CPU_NMI_INT;          // 0x0060
    const volatile u32 reserved0;            // 0x0064
    volatile u32       CPU_INT1;             // 0x0068
    volatile u32       CPU_NMI_INT1;         // 0x006C
    const volatile u32 reserved1;            // 0x0070
    volatile u32       PIN[NUM_PINS + 1];    // 0x0074 - 0x0134
    const volatile u32 reserved2[5];         // 0x0138 - 0x0148
    volatile u32       STATUS_NEXT;          // 0x014C87
    volatile u32       STATUS_NEXT1;         // 0x0150
    volatile u32       FUNC_IN_SEL_CFG[256]; // 0x0154 - 0x0550
    volatile u32       FUNC_OUT_SEL_CFG[49]; // 0x0554 - 0x0614
    const volatile u32 reserved3[5];         // 0x0618 - 0x0628
    volatile u32       CLOCK_GATE;           // 0x062C
    const volatile u32 reserved4[51];        // 0x0630 - 0x06F8
    volatile u32       DATE;                 // 0x06FC
} gpio_reg_st;

#define GPIO ((gpio_reg_st *)(0x60004000))

#define GPIO_PINx_PAD_DRIVER 2

#define GPIO_FUNCx_OUT_SEL 0
#define GPIO_FUNCx_OEN_SEL 10

void gpio_init(gpio_reg_st *reg, io_mux_reg_st *io_reg, const reg_type_et rtype, gpio_pin_t pin);  // Set the pin to either input or output
void gpio_digital_write(gpio_reg_st *reg, gpio_pin_t pin, const state_et pstate);                  // Writes a digital output to the pin
void gpio_digital_toggle(gpio_reg_st *reg, gpio_pin_t pin);                                        // Toggles the digital state of the pin
state_et gpio_digital_read(gpio_reg_st *reg, gpio_pin_t pin);                                      // Returns the digital state of the pin

/*
 * DA FARE
 * When the pin is used for analog purpose, make sure this pin is left floating by configuring the register
 * RTC_IO_TOUCH/RTC_PADn_REG.
 * By such way, external analog signal is connected to internal analog signal via GPIO pin. The
 * configuration is as follows:
 * • Set RTC_IO_TOUCH/RTC_PADn_MUX_SEL, to select RTC IO MUX to route input and output signals.
 * • Clear RTC_IO_TOUCH/RTC_PADn_FUN_IE, RTC_IO_TOUCH/RTC_PADn_
 *   FUN_RUE, and RTC_IO_TOUCH/RTC_PADn_FUN_RDE, to set this pin floating.
 * • Configure RTC_IO_TOUCH/RTC_PADn_FUN_SEL to 0, to enable analog function 0.
 * • Write 1 to RTC_GPIO_ENABLE_W1TC, to clear output enable.
 */

typedef struct {
    volatile u32 PIN_CTRL;
    volatile u32 GPIO_CONF[NUM_PINS + 1];
} io_mux_reg_st;

#define IO_MUX ((io_mux_reg_st *)(0x60009000))

#define IO_MUX_FUN_IE  9
#define IO_MUX_MCU_SEL 12
#define IO_MUX_FUN_DRV 10
#define IO_MUX_MCU_WPD 2
#define IO_MUX_MCU_WPU 3

#define GPIO_PIN_0  (gpio_pin_t)0
#define GPIO_PIN_1  (gpio_pin_t)1
#define GPIO_PIN_2  (gpio_pin_t)2
#define GPIO_PIN_3  (gpio_pin_t)3
#define GPIO_PIN_4  (gpio_pin_t)4
#define GPIO_PIN_5  (gpio_pin_t)5
#define GPIO_PIN_6  (gpio_pin_t)6
#define GPIO_PIN_7  (gpio_pin_t)7
#define GPIO_PIN_8  (gpio_pin_t)8
#define GPIO_PIN_9  (gpio_pin_t)9 
#define GPIO_PIN_10 (gpio_pin_t)10
#define GPIO_PIN_11 (gpio_pin_t)11 
#define GPIO_PIN_12 (gpio_pin_t)12
#define GPIO_PIN_13 (gpio_pin_t)13
#define GPIO_PIN_14 (gpio_pin_t)14
#define GPIO_PIN_15 (gpio_pin_t)15
#define GPIO_PIN_16 (gpio_pin_t)16
#define GPIO_PIN_17 (gpio_pin_t)17
#define GPIO_PIN_18 (gpio_pin_t)18
#define GPIO_PIN_19 (gpio_pin_t)19
#define GPIO_PIN_20 (gpio_pin_t)20
#define GPIO_PIN_21 (gpio_pin_t)21
#define GPIO_PIN_22 (gpio_pin_t)22
#define GPIO_PIN_23 (gpio_pin_t)23
#define GPIO_PIN_24 (gpio_pin_t)24
#define GPIO_PIN_25 (gpio_pin_t)25
#define GPIO_PIN_26 (gpio_pin_t)26
#define GPIO_PIN_27 (gpio_pin_t)27
#define GPIO_PIN_28 (gpio_pin_t)28
#define GPIO_PIN_29 (gpio_pin_t)29
#define GPIO_PIN_30 (gpio_pin_t)30
#define GPIO_PIN_31 (gpio_pin_t)31
#define GPIO_PIN_32 (gpio_pin_t)32
#define GPIO_PIN_33 (gpio_pin_t)33
#define GPIO_PIN_34 (gpio_pin_t)34
#define GPIO_PIN_35 (gpio_pin_t)35
#define GPIO_PIN_36 (gpio_pin_t)36
#define GPIO_PIN_37 (gpio_pin_t)37
#define GPIO_PIN_38 (gpio_pin_t)38
#define GPIO_PIN_39 (gpio_pin_t)39
#define GPIO_PIN_40 (gpio_pin_t)40
#define GPIO_PIN_41 (gpio_pin_t)41
#define GPIO_PIN_42 (gpio_pin_t)42
#define GPIO_PIN_43 (gpio_pin_t)43
#define GPIO_PIN_44 (gpio_pin_t)44
#define GPIO_PIN_45 (gpio_pin_t)45
#define GPIO_PIN_46 (gpio_pin_t)46
#define GPIO_PIN_47 (gpio_pin_t)47
#define GPIO_PIN_48 (gpio_pin_t)48

#endif