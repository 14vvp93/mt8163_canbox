#ifndef CB_PIN_START_H
#define CB_PIN_START_H
#include "board.h"
#include "clock_check.h"
/* Stock-derived gates. ADC clock divider and reset are separate prerequisites. */
enum { CB_RCC_APB2_ENABLE=0x18, CB_RCC_APB1_ENABLE=0x1c,
 CB_RCC_GPIO_AF_UART=0x4005, CB_RCC_CAN=1u<<25 };
static inline bool cb_bus_clocks(const cb_mmio *io,bool qualified){
 if(!qualified||!cb_clock_stock_ready(io,CB_RCC_BASE))return false;
 cb_update(io,CB_RCC_BASE+CB_RCC_APB2_ENABLE,CB_RCC_GPIO_AF_UART,CB_RCC_GPIO_AF_UART);
 cb_update(io,CB_RCC_BASE+CB_RCC_APB1_ENABLE,CB_RCC_CAN,CB_RCC_CAN);
 return (io->read(io->ctx,CB_RCC_BASE+CB_RCC_APB2_ENABLE)&CB_RCC_GPIO_AF_UART)==CB_RCC_GPIO_AF_UART &&
 (io->read(io->ctx,CB_RCC_BASE+CB_RCC_APB1_ENABLE)&CB_RCC_CAN)==CB_RCC_CAN;
}
/* Caller isolates external interfaces and holds peripherals inactive. */
static inline bool cb_bus_pins(const cb_mmio *io,bool qualified){
 if(!qualified)return false;
 const uint32_t a=CB_GPIOA_BASE;
 const uint32_t modes=(3u<<18)|(3u<<20)|(3u<<22)|(3u<<24);
 const uint32_t afmask=0xffffu<<4;
 const uint32_t af=(4u<<4)|(4u<<8)|(1u<<12)|(1u<<16);
 const uint32_t mode=(2u<<18)|(2u<<20)|(2u<<24);
 cb_update(io,a,modes,0);
 cb_update(io,a+0x0c,modes,1u<<20);
 cb_update(io,a+4,15u<<9,0);
 cb_update(io,a+0x24,afmask,af);
 cb_update(io,a+0x2c,modes,(1u<<20)|(1u<<24));
 cb_update(io,a,modes,mode);
 return (io->read(io->ctx,a)&modes)==mode &&
 (io->read(io->ctx,a+0x24)&afmask)==af &&
 (io->read(io->ctx,a+0x0c)&modes)==(1u<<20);
}
#endif
