#ifndef CB_UART_H
#define CB_UART_H
#include "mmio.h"
#include <stdbool.h>
/* Polling primitives; caller owns clocks, pins and initialization. */
enum { CB_UART_STS=0, CB_UART_DAT=4, CB_UART_BRR=8,
       CB_UART_RXNE=1u<<5, CB_UART_TXE=1u<<7, CB_UART_ERRORS=15 };
typedef enum { CB_UART_EMPTY, CB_UART_BYTE, CB_UART_FAULT } cb_uart_rx;
static inline cb_uart_rx cb_uart_read(const cb_mmio *io,uint32_t base,uint8_t *out) {
    uint32_t s=io->read(io->ctx,base+CB_UART_STS);
    if(s&CB_UART_ERRORS) {
        (void)io->read(io->ctx,base+CB_UART_DAT);
        return CB_UART_FAULT;
    }
    if(!(s&CB_UART_RXNE)) return CB_UART_EMPTY;
    *out=(uint8_t)io->read(io->ctx,base+CB_UART_DAT);
    return CB_UART_BYTE;
}
static inline bool cb_uart_write(const cb_mmio *io,uint32_t base,uint8_t byte) {
    if(!(io->read(io->ctx,base+CB_UART_STS)&CB_UART_TXE)) return false;
    io->write(io->ctx,base+CB_UART_DAT,byte);
    return true;
}
#endif
