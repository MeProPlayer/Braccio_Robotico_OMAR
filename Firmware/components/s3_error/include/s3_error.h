#ifndef ERROR_H_
#define ERROR_H_

#include "types.h"
#include "s3_hal.h"

/*
 * EXPERIMENTAL
 * Need to find a better way to make debugging easier,
 * something more descriptive compared to a boolean.
 */

#define ERR_CHECK(cond, err) do { \
        if (cond) {               \
            return (err);         \
        }                         \
    } while(0)


// specific components
#define ERR_GPIO_REG    0x01
#define ERR_IO_MUX_REG  0x02
#define ERR_RTC_REG     0x03
#define ERR_LED_PWM_REG 0x04
#define ERR_UART_REG    0x05

// generic errors
#define ERR_INVALID_REG 0x01

#endif