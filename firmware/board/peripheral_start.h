#ifndef CB_PERIPHERAL_START_H
#define CB_PERIPHERAL_START_H
#include "board.h"
#include "timing.h"
#include "clock_check.h"
#include "cortex.h"
#include "can_filter.h"
#include "uart.h"
enum { CB_UART_ENABLE=1u<<13, CB_UART_RX_ENABLE=1u<<2,
 CB_UART_TX_ENABLE=1u<<3, CB_UART_RX_IRQ=1u<<5, CB_CAN_FIFO0_IRQ=1u<<1 };
/* Best-effort shutdown; external isolation remains mandatory. */
static inline void cb_peripheral_stop(const cb_mmio *io){
 cb_nvic_disable(io,CB_IRQ_USART1);
 cb_nvic_disable(io,CB_IRQ_CAN_RX0_CANDIDATE);
 io->write(io->ctx,0xe000e010u,0);
 io->write(io->ctx,CB_USART1_BASE+0x0c,0);
 io->write(io->ctx,CB_CAN_BASE+CB_CAN_IER,0);
 cb_update(io,CB_CAN_BASE+CB_CAN_MCR,3,1);
 cb_nvic_clear(io,CB_IRQ_USART1);
 cb_nvic_clear(io,CB_IRQ_CAN_RX0_CANDIDATE);
}
/* Caller must qualify clocks, resets, pin mux and transceiver isolation.
 * Global interrupts must remain masked throughout this operation. */
static inline bool cb_peripheral_start_filtered(const cb_mmio *io,bool board_ready,unsigned budget,bool samples_only){
 if(!board_ready||!budget||!cb_clock_stock_ready(io,CB_RCC_BASE))return false;
 cb_nvic_disable(io,CB_IRQ_USART1);
 cb_nvic_disable(io,CB_IRQ_CAN_RX0_CANDIDATE);
 if(!cb_can_init_filtered(io,CB_CAN_BASE,CB_CAN_BTR,budget,samples_only?cb_can_filter_samples:0))goto fail;
 const uint32_t uart=CB_USART1_BASE;
 io->write(io->ctx,uart+0x0c,0);
 io->write(io->ctx,uart+0x10,0);
 io->write(io->ctx,uart+0x14,0);
 io->write(io->ctx,uart+CB_UART_BRR,cb_uart_divider(CB_APB2_HZ,CB_UART_BPS));
 if(io->read(io->ctx,uart+CB_UART_BRR)!=1875u)goto fail;
 io->write(io->ctx,uart+0x0c,CB_UART_ENABLE|CB_UART_RX_ENABLE|CB_UART_TX_ENABLE);
 (void)io->read(io->ctx,uart+CB_UART_STS);
 (void)io->read(io->ctx,uart+CB_UART_DAT);
 cb_nvic_clear(io,CB_IRQ_USART1);
 cb_nvic_clear(io,CB_IRQ_CAN_RX0_CANDIDATE);
 if(!cb_systick_start(io,CB_SYS_HZ))goto fail;
 cb_update(io,uart+0x0c,CB_UART_RX_IRQ,CB_UART_RX_IRQ);
 io->write(io->ctx,CB_CAN_BASE+CB_CAN_IER,CB_CAN_FIFO0_IRQ);
 cb_nvic_enable(io,CB_IRQ_USART1);
 cb_nvic_enable(io,CB_IRQ_CAN_RX0_CANDIDATE);
 return true;
fail:
 cb_peripheral_stop(io);
 return false;
}
static inline bool cb_peripheral_start(const cb_mmio *io,bool board_ready,unsigned budget){
 return cb_peripheral_start_filtered(io,board_ready,budget,false);
}
#endif
