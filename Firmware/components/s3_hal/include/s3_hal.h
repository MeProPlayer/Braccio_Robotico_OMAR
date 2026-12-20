#ifndef S3_HAL_H_
#define S3_HAL_H_

#include "types.h"
#include "esp_timer.h"

#define BIN2    ((u64)(1U << 1))  // 10
#define BIN4    ((u64)(1U << 2))  // 100
#define BIN8    ((u64)(1U << 3))  // 1000
#define BIN16   ((u64)(1U << 4))  // 10000
#define BIN32   ((u64)(1U << 5))  // 100000
#define BIN64   ((u64)(1U << 6))  // 1000000
#define BIN128  ((u64)(1U << 7))  // 10000000
#define BIN256  ((u64)(1U << 8))  // 100000000
#define BIN512  ((u64)(1U << 9))  // 1000000000
#define BIN1024 ((u64)(1U << 10)) // 10000000000

typedef enum : u8 {
    NONE_CLK,
    APB_CLK,
    RC_FAST_CLK,
    XTAL_CLK,
    CLK_COUNT = XTAL_CLK
} clk_mode_et;

const u32 INPUT_FREQ[CLK_COUNT + 1] = {
    0x4C4B400, // 80 milion
    0x10B0760, // 17.5 milion
    0x2625A00  // 40 milion
};

typedef struct {
    volatile u32       CORE_1_CONTROL_O;          // 0x0000
    volatile u32       CORE_1_CONTROL_1;          // 0x0004
    const volatile u32 reserved0[2];              // 0x0008 - 0x000C
    volatile u32       CPU_PER_CONF;              // 0x0010
    const volatile u32 reserved1;                 // 0x0014
    volatile u32       PERIP_CLK_EN0;             // 0x0018
    volatile u32       PERIP_CLK_EN1;             // 0x001C
    volatile u32       PERIP_RST_EN0;             // 0x0020
    volatile u32       PERIP_RST_EN1;             // 0x0024
    const volatile u32 reserved2;                 // 0x0028
    volatile u32       BT_LPCK_DIV_FRAC;          // 0x002C
    volatile u32       CPU_INTR_FROM_CPU_0;       // 0x0030
    volatile u32       CPU_INTR_FROM_CPU_1;       // 0x0034
    volatile u32       CPU_INTR_FROM_CPU_2;       // 0x0038
    volatile u32       CPU_INTR_FROM_CPU_3;       // 0x003C
    volatile u32       RSA_PD_CTRL;               // 0x0040
    volatile u32       EDMA_CTRL;                 // 0x0044
    volatile u32       CACHE_CONTROL;             // 0x0048
    volatile u32       EXT_DEVICE_ENCR_DECR_CTRL; // 0x004C also known as SYSTEM_EXTERNAL_DEVICE_ENCRYPT_DECRYPT_CONTROL_REG
    volatile u32       RTC_FASTMEM_CONFIG;        // 0x0050
    volatile u32       RTC_FASTMEM_CRC;           // 0x0054
    const volatile u32 reserved3;                 // 0x0058
    volatile u32       CLOCK_GATE;                // 0x005C
    volatile u32       SYSCLK_CONF;               // 0x0060
} system_reg_st;

#define SYSTEM ((system_reg_st *)(0x600C0000))

#define SYSTEM_UART0_CLK_EN    2
#define SYSTEM_UART1_CLK_EN    5
#define SYSTEM_UART_MEM_CLK_EN 24
#define SYSTEM_UART2_CLK_EN    9
#define SYSTEM_UART0_RST       2
#define SYSTEM_UART1_RST       4
#define SYSTEM_UART2_RST       9

u64 millis(void);

#endif