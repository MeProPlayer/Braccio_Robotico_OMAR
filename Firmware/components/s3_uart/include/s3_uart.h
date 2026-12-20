#ifndef UART_H_
#define UART_H_

#define MAX_BYTES 128

#define BAUD_RATE 115200 // scelto da farina

#include "s3_hal.h"
#include "types.h"

// make the configuration for the uart registers
// and finish the write function

typedef enum : u32 {
    BR_115200 = 115200, 
} BaudRate_et;

struct uart_reg_config { // TODO - I need to know what else to define
    BaudRate_et baudrate;
    u8 data_bits;
    u8 stop_bits;
    u8 parity_bits;
};

typedef struct uart_reg {
    volatile u32 FIFO;           // 0x0000
    volatile u32 INT_RAW;        // 0x0004
    volatile u32 INT_ST;         // 0x0008
    volatile u32 INT_ENA;        // 0x000C
    volatile u32 INT_CLR;        // 0x0010
    volatile u32 CLKDIV;         // 0x0014
    volatile u32 RX_FILT;        // 0x0018
    volatile u32 STATUS;         // 0x001C
    volatile u32 CONF0;          // 0x0020
    volatile u32 CONF1;          // 0x0024
    volatile u32 LOWPULSE;       // 0x0028
    volatile u32 HIGHPULSE;      // 0x002C
    volatile u32 RXD_CNT;        // 0x0030
    volatile u32 FLOW_CONF;      // 0x0034
    volatile u32 SLEEP_CONF;     // 0x0038
    volatile u32 SWFC_CONF0;     // 0x003C
    volatile u32 SWFC_CONF1;     // 0x0040
    volatile u32 TXBRK_CONF;     // 0x0044
    volatile u32 IDLE_CONF;      // 0x0048
    volatile u32 RS485_CONF;     // 0x004C
    volatile u32 AT_CMD_PRECNT;  // 0x0050
    volatile u32 AT_CMD_POSTCNT; // 0x0054
    volatile u32 AT_CMD_GAPOUT;  // 0x0058
    volatile u32 AT_CMD_CHAR;    // 0x005C
    volatile u32 MEM_CONF_REG;   // 0x0060
    volatile u32 MEM_TX_STATUS;  // 0x0064
    volatile u32 MEM_RX_STATUS;  // 0x0068
    volatile u32 FSM_STATUS;     // 0x006C
    volatile u32 POSPULSE;       // 0x0070
    volatile u32 NEGPULSE;       // 0x0074
    volatile u32 CLK_CONF;       // 0x0078
    volatile u32 DATE;           // 0x007C
    volatile u32 ID;             // 0x0080
} uart_reg_st;

#define UART0 ((uart_reg_st *)(0x60000000))
#define UART1 ((uart_reg_st *)(0x60010000))
#define UART2 ((uart_reg_st *)(0x6002E000))

#define BIN11 2048
#define BIN_3 7

#define MAX_FIFO_CAPACITY 128

/* UART_CLKDIV_REG */

#define UART_CLKDIV      0  // 0 : 11
#define UART_CLKDIV_FRAG 20 // 20 : 23

#define UART_RST_CORE 23

#define UART_PARITY       0
#define UART_PARITY_EN    1
#define UART_BIT_NUM      2 // 2 - 3
#define UART_STOP_BIT_NUM 4 // 4 - 5

#define UART_SCLK_SEL 20

#define UART_TXFIFO_EMPTY_INT_ENA 1
#define UART_TXFIFO_EMPTY_INT_CLR 1
#define UART_TXFIFO_EMPTY_INT_RAW 1

#define UART_RXFIFO_FULL_THRHD 0
#define UART_RXFIFO_FULL_INT_ENA 0
#define UART_RXFIFO_FULL_INT_RAW 0
#define UART_RXFIFO_FULL_INT_CLR 0

#define UART_RXFIFO_CNT 0 /* 0 : 9 */

#define UART_RXFIFO_FULL_INT_ST 0

/* UART_ID_REG */
#define UART_UPDATE_CTRL 30
#define UART_REG_UPDATE  31

// page 937
// https://gitlab.informatik.uni-bremen.de/fbrning/esp-idf/-/blob/127d187743feb463a083e9e0de15f874398e14e9/components/esp_rom/include/esp32s3/rom/uart.h
bool uart_init(uart_reg_st *reg);
bool uart_config(uart_reg_st *reg, struct uart_reg_config *reg_conf, const clk_mode_et clk_mode);
void uart_enable_tx(uart_reg_st *reg); // Enables the transmitter
void uart_enable_rx(uart_reg_st *reg, const RX_FIFO_FULL_THR_t rx_threshold); // Enables the reciever

bool uart_check_status(uart_reg_st *reg);                        // Checks if there's pending data to be read
bool uart_read(uart_reg_st *reg, u8 *data_buff, const u32 len);  // Returns false for any edge case
bool uart_write(uart_reg_st *reg, u8 *data_buff, const u32 len); // Returns false for any edge case

#endif