#ifndef ERROR_H_
#define ERROR_H_

#include "types.h"
#include "s3_hal.h"

/*
 * EXPERIMENTAL
 * Need to find a better way to make debugging easier,
 * something more descriptive compared to a boolean.
 * 
 * [7:0]  - Generic error type.
 * [15:8] - Specific component.
 */

typedef u16 error_t;

#define ERR_CHECK(cond, err) do { \
        if (cond) {               \
            return (err);         \
        }                         \
    } while(0)

#define ERR_CREATE(comp, err_type) (error_t)((comp << (sizeof(u16) / 2)) | (err_type))

#define ERR_UART_CON0_REG   0x01
#define ERR_GPIO_REG   	    0x04
#define ERR_IO_MUX_REG 	    0x09
#define ERR_UART_CON1_REG   0x10
#define ERR_I2C_CON0_REG    0x13
#define ERR_LED_PWM_CON_REG 0x19
#define ERR_SYS_REG	        0xC0  

#define ERR_INV_REG 0x01
#define ERR_INV_PAR 0x02

#endif