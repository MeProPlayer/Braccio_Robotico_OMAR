#ifndef ADC_H_
#define ADC_H_

#include "types.h"
#include "s3_hal.h"

// LED_PWM_controller 0x6001_9000
// ADC_controller     0x6004_0000

typedef struct {
    volatile u32       GPIO_OUT;         // 0x0000
    volatile u32       GPIO_OUT_W1TS;    // 0x0004
    volatile u32       GPIO_OUT_W1TC;    // 0x0008
    volatile u32       GPIO_ENABLE;      // 0x000C
    volatile u32       GPIO_ENABLE_W1TS; // 0x0010
    volatile u32       GPIO_ENABLE_W1TC; // 0x0014
    volatile u32       GPIO_STATUS;      // 0x0018
    volatile u32       GPIO_STATUS_W1TS; // 0x001C
    volatile u32       GPIO_STATUS_W1TC; // 0x0020
    volatile u32       GPIO_IN;          // 0x0024
    volatile u32       GPIO_PIN[22];     // 0x0028 - 0x007C
    const volatile u32 reserved0;        // 0x0080
    volatile u32       IO_TOUCH_PAD[15]; // 0x0084 | 0 - 0x00BC | 14
    volatile u32       IO_XTAL_32P_PAD;  // 0x00C0 | Also known as 15
    volatile u32       IO_XTAL_32N_PAD;  // 0x00C4 | Also known as 16
    volatile u32       IO_RTC_PAD[5];    // 0x00C8 | 17 - 0x00D8 | 21
    const volatile u32 reserved1;        // 0x00DC
    volatile u32       IO_XTL_EXT_CTR;   // 0x00E0
    volatile u32       IO_SAR_I2C_IO;    // 0x00E4
} rtc_reg_st;

#define RTC ((rtc_reg_st *)(0x60008400))

#define RTC_IO_RTC_PADn_MUX_SEL 19
#define RTC_IO_RTC_PADn_FUN_IE  13
#define RTC_IO_RTC_PADn_FUN_SEL 17
#define RTC_GPIO_ENABLE_W1TC    10

typedef enum : u8 {
    ATTEN_0dB,
    ATTEB_2dB5,
    ATTEN_5dB,
    ATTEN_12dB,
    ATTEN_COUNT = ATTEN_12dB,
} attenuation_et;

typedef struct {
    volatile u32       READER1_CTRL;       // 0x0000
    const volatile u32 reserved0[2];       // 0x0004 - 0x0008 
    volatile u32       MEAS1_CTRL2;        // 0x000C
    volatile u32       MEAS1_MUX;          // 0x0010
    volatile u32       ATTEN1;             // 0x0014
    const volatile u32 reserved1[3];       // 0x0018 - 0x0020
    volatile u32       READER2_CTRL;       // 0x0024
    const volatile u32 reserved2[2];       // 0x0028 - 0x002C
    volatile u32       MEAS2_CTRL2;        // 0x0030
    volatile u32       MEAS2_MUX;          // 0x0034
    volatile u32       ATTEN2;             // 0x0038
    volatile u32       POWER_XPD_SAR;      // 0x003C
    const volatile u32 reserved3[4];       // 0x0040 - 0x004C
    volatile u32       TSENS_CTRL;         // 0x0050
    const volatile u32 reserved4[2];       // 0x0054 - 0x0058
    volatile u32       TOUCH_CONF;         // 0x005C
    volatile u32       TOUCH_DENOISE;      // 0x0060
    volatile u32       TOUCH_THRES[14];    // 0x0064 pin 1 - 0x0098 pin 14
    volatile u32       TOUCH_CHN_ST;       // 0x009C
    volatile u32       TOUCH_STATUS[16];   // 0x00A0 - 0x00E0
    const volatile u32 reserved5[8];       // 0x00E4 - 0x0100
    volatile u32       PERI_CLK_GATE_CONF; // 0x0104
    volatile u32       PERI_RESET_CONF;    // 0x0108
} sens_sar_st;

// pag. 1478 Low Power Management + 0x800
#define SENS_SAR ((sens_sar_st *)(0x60008800))

#define SENS_SARn_ATTEN        0
#define SENS_MEASn_DATA_SAR    0
#define SENS_MEASn_DONE_SAR    16
#define SENS_MEASn_START_SAR   17
#define SENS_MEASn_START_FORCE 18
#define SENS_SARn_EN_PAD       19
#define SENS_SARn_EN_PAD_FORCE 31

#define SENS_SARADC_CLK_EN 30
#define SENS_IOMUX_CLK_EN  31

#define SENS_FORCE_XPD_SAR 29

#define SENS_SARn_DIG_FORCE 31

// Espriff wasn't kind enough to explain the Vref part in the TRM
#define ADC_NORM(raw, offset, mult) (mult * (raw - offset))

#define ADC_OFFSET_12dB 1980 // temporary, will configure in the actual registers
#define ADC_MULT_12dB   1.936171

bool adc_init(sens_sar_st *sens_reg, rtc_reg_st *rtc_reg, gpio_pin_t pin, const attenuation_et atten); // Initializes the adc channel
void adc_read_config(volatile u32 *adc_reg, const gpio_pin_t pin);                                     // You should not call this function...
analog_t adc_read(sens_sar_st *reg, gpio_pin_t pin);                                                   // Returns the value from the adc channel register
analog_t adc_read_samples(sens_sar_st *reg, gpio_pin_t pin, const u16 samples);                        // Returns an avarage of n samples from the adc

#endif