#ifndef CB_RESET_START_H
#define CB_RESET_START_H
#include "pin_start.h"
enum { CB_ADC_GATE=0x1000u, CB_ADC_CLOCK_MASK=0x3f1ffu,
 CB_ADC_CLOCK_VALUE=0x37122u };
static inline bool cb_reset_pulse(const cb_mmio *io,uint32_t addr,uint32_t mask){
 cb_update(io,addr,mask,mask);
 bool asserted=(io->read(io->ctx,addr)&mask)==mask;
 cb_update(io,addr,mask,0);
 return asserted&&!(io->read(io->ctx,addr)&mask);
}
/* Candidate ADC clocks: HSE/24 = 1 MHz, PLL/4 and HCLK/4 = 9 MHz.
 * Requires isolated interfaces and inactive peripherals. */
static inline bool cb_reset_start(const cb_mmio *io,bool qualified){
 if(!qualified||!cb_bus_clocks(io,true))return false;
 const uint32_t r=CB_RCC_BASE;
 cb_update(io,r+0x14,CB_ADC_GATE,CB_ADC_GATE);
 if(!(io->read(io->ctx,r+0x14)&CB_ADC_GATE))return false;
 if(!cb_reset_pulse(io,r+0x0c,0x4000u)||
    !cb_reset_pulse(io,r+0x10,CB_RCC_CAN)||
    !cb_reset_pulse(io,r+0x28,CB_ADC_GATE))return false;
 cb_update(io,r+0x2c,CB_ADC_CLOCK_MASK,CB_ADC_CLOCK_VALUE);
 return (io->read(io->ctx,r+0x2c)&CB_ADC_CLOCK_MASK)==CB_ADC_CLOCK_VALUE;
}
#endif
