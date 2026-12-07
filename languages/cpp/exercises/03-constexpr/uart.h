#ifndef UART_H
#define UART_H

/* uart_regs.h: a typical C #define table */
#define UART_BASE          0xFED00000
#define UART_REG_DATA      0x00
#define UART_REG_STATUS    0x05
#define UART_STATUS_TX_RDY (1 << 5)
#define UART_STATUS_RX_RDY 1 << 0          /* note: no parens */
#define UART_FIFO_SIZE     16
#define UART_TIMEOUT_US    1000 * 1000     /* note: no parens */
#define UART_BAUD_DIVISOR(clk, baud)  clk / (16 * baud)

#endif //UART_H