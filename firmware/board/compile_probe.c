/* Compile-only target. Never linked or flashed. */
#include "board.h"
#include "timing.h"
#include "gpio.h"
#include "uart.h"
cb_uart_rx cb_probe(const cb_mmio *io,uint8_t *out) {
    return cb_uart_read(io,CB_USART1_BASE,out);
}

#include "can.h"
cb_can_rx cb_can_probe(const cb_mmio *io,cb_can_frame *f) { return cb_can_read(io,CB_CAN_BASE,f); }
