/* Compile-only target. Never linked or flashed. */
#include "board.h"
#include "timing.h"
#include "gpio.h"
#include "uart.h"
cb_uart_rx cb_probe(const cb_mmio *io,uint8_t *out) {
    return cb_uart_read(io,CB_USART1_BASE,out);
}
