#include "s3_uart.h"

#define MAX_TIME_GAP 1 // ms

// TODO - FINISH THE BAUDRATE SECTION IN THE CONFIG FUNCTION AND THE RX ENABLE page 942

bool uart_init(struct uart_reg *reg) {
    if (!reg)
        return false;

    SYSTEM->PERIP_CLK_EN0 |= (1 << SYSTEM_UART_MEM_CLK_EN);

    if (reg == UART0) {
        SYSTEM->PERIP_CLK_EN0 |= (1 << SYSTEM_UART0_CLK_EN);
        SYSTEM->PERIP_RST_EN0 &= ~(1 << SYSTEM_UART0_RST);

        (UART0)->CLK_CONF |= (1 << UART_RST_CORE); // esplicitiamo l'uart

        SYSTEM->PERIP_RST_EN0 |= (1 << SYSTEM_UART0_RST);
        SYSTEM->PERIP_RST_EN0 &= ~(1 << SYSTEM_UART0_RST);

        (UART0)->CLK_CONF &= ~(1 << UART_RST_CORE);
        (UART0)->ID &= ~(1 << UART_UPDATE_CTRL);
    }
    else if (reg == UART1) {
        SYSTEM->PERIP_CLK_EN0 |= (1 << SYSTEM_UART1_CLK_EN);
        SYSTEM->PERIP_RST_EN0 &= ~(1 << SYSTEM_UART1_RST);

        (UART1)->CLK_CONF |= (1 << UART_RST_CORE);

        SYSTEM->PERIP_RST_EN0 |= (1 << SYSTEM_UART1_RST);
        SYSTEM->PERIP_RST_EN0 &= ~(1 << SYSTEM_UART1_RST);

        (UART1)->CLK_CONF &= ~(1 << UART_RST_CORE);
        (UART1)->ID &= ~(1 << UART_UPDATE_CTRL);
    } 
    else if (reg == UART2) {
        SYSTEM->PERIP_CLK_EN1 |= (1 << SYSTEM_UART2_CLK_EN);
        SYSTEM->PERIP_RST_EN1 &= ~(1 << SYSTEM_UART2_RST);

        (UART2)->CLK_CONF |= (1 << UART_RST_CORE);

        SYSTEM->PERIP_RST_EN1 |= (1 << SYSTEM_UART2_RST);
        SYSTEM->PERIP_RST_EN1 &= ~(1 << SYSTEM_UART2_RST);

        (UART2)->CLK_CONF &= ~(1 << UART_RST_CORE);
        (UART2)->ID &= ~(1 << UART_UPDATE_CTRL);
    }

    return true;
}

bool uart_config(struct uart_reg *reg, struct uart_reg_config *reg_conf, const clk_mode_et clk_mode) {
    if (!reg_conf)
        return false;

    while (!(reg->ID & (1U << UART_REG_UPDATE))) { /* 0 1 10 11 100 */ }
    
    reg->CLK_CONF &= ~((BIN2 + 1) << UART_SCLK_SEL); // we clear for security's sake
    reg->CLK_CONF |= (clk_mode << UART_SCLK_SEL);

    const u8 UART_CLKDIV_FRAG_mask = BIN2 + 1;
    const u32 UART_CLKDIV_mask = INPUT_FREQ[clk_mode - 1] / reg_conf->baudrate - (u32)UART_CLKDIV_FRAG_mask / 16;

    reg->CLKDIV &= ~((BIN2 + 1) << UART_CLKDIV_FRAG);
    reg->CLKDIV |= ((BIN2 + 1) << UART_CLKDIV_FRAG);

    reg->CLKDIV &= ~((BIN11 - 1) << UART_CLKDIV);
    reg->CLKDIV |= (UART_CLKDIV_mask << UART_CLKDIV);

    reg->CONF0 |= (reg_conf->data_bits << UART_BIT_NUM);

    if (reg_conf->parity_bits > 0 && reg_conf->parity_bits < BIN2 + 1) {
        reg->CONF0 |= (1U << UART_PARITY_EN);
        reg->CONF0 |= (reg_conf->parity_bits << UART_PARITY);
    } else {
        reg->CONF0 &= ~(1U << UART_PARITY_EN); // for safety mesures
    }

    reg->ID &= ~(1U << UART_REG_UPDATE);
    while (reg->ID & (1U << UART_REG_UPDATE)) { /* R G B */ }

    return true;
}

void uart_enable_tx(struct uart_reg *reg) {
    reg->INT_ENA |= (1U << UART_TXFIFO_EMPTY_INT_ENA);
    reg->FIFO = 'A'; /* writing data to be sent to UART_RXFIFO_RD_BYTE */
    reg->INT_CLR |= (1U << UART_TXFIFO_EMPTY_INT_CLR);
    reg->INT_ENA |= (1U << UART_TXFIFO_EMPTY_INT_ENA);

    while(!(reg->INT_RAW & (1U << UART_TXFIFO_EMPTY_INT_RAW))) { /* maybe a vTaskDelay... */ }  
}

void uart_enable_rx(struct uart_reg *reg, const RX_FIFO_FULL_THR_t rx_threshold) {
    if (rx_threshold > BIN1024 - 1)
        return;

    reg->CONF1 &= ~((BIN1024 - 1) << UART_RXFIFO_FULL_THRHD); 
    reg->CONF1 |= (rx_threshold << UART_RXFIFO_FULL_THRHD);

    reg->INT_ENA |= (1U << UART_RXFIFO_FULL_INT_ENA);

    while((reg->STATUS & (0xFF << UART_RXFIFO_FULL_INT_ST)) < MAX_FIFO_CAPACITY) { /* and now we wait. */ }
    
    for (int i = 0; i < (reg->STATUS & (0xFF << UART_RXFIFO_CNT)); i++) {
        (void)(reg->FIFO & 0xFF);
    }

    reg->INT_CLR |= (1U << UART_RXFIFO_FULL_INT_CLR);
}

bool uart_check_status(struct uart_reg *reg) {
    return (reg->STATUS & 0xFF) > 0;
}

bool uart_read(struct uart_reg *reg, u8 *data_buff, const u32 len) {
    if (!data_buff)
        return false;

    u64 millis_old = millis();
    for (int i = 0; i < len; i++) {
        millis_old = millis();

        while (!uart_check_status(reg)) {
            if (millis() - millis_old > MAX_TIME_GAP) 
                return false; // partial read
        }

        data_buff[i] = reg->FIFO & 0xFF;
    }

    return true;
}

bool uart_write(struct uart_reg *reg, u8 *data_buff, const u32 len) {
    if (!data_buff)
        return false;

    u64 millis_old = millis();
    for (int i = 0; i < len; i++) {
        millis_old = millis();

        while ((reg->STATUS & 0xFF) >= MAX_BYTES) {
            if (millis() - millis_old > MAX_TIME_GAP)
                return false; // partial write
        }

        reg->FIFO = data_buff[i];
    }

    return true;
}