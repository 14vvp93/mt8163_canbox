#ifndef CB_CLOCK_START_H
#define CB_CLOCK_START_H
#include "board.h"
#include "clock_check.h"
static inline bool cb_clock_wait(const cb_mmio *io,uint32_t addr,uint32_t mask,uint32_t value,unsigned budget){
 while(budget--)if((io->read(io->ctx,addr)&mask)==value)return true;
 return false;
}
#define CB_FLASH_ACR UINT32_C(0x40022000)
static inline bool cb_flash_latency(const cb_mmio *io){
 if((io->read(io->ctx,CB_FLASH_ACR)&3u)!=1u)cb_update(io,CB_FLASH_ACR,3u,1u);
 return (io->read(io->ctx,CB_FLASH_ACR)&3u)==1u;
}
/* Requires qualified oscillator and isolated peripherals.
 * No live clock changes while UART/CAN/ADC are in use. */
static inline bool cb_clock_start(const cb_mmio *io,bool qualified,unsigned budget){
 if(!qualified||!budget)return false;
 const uint32_t r=CB_RCC_BASE;
 if(cb_clock_stock_ready(io,r))return (io->read(io->ctx,CB_FLASH_ACR)&3u)==1u;
 cb_update(io,r,1u,1u);
 if(!cb_clock_wait(io,r,2u,2u,budget))return false;
 cb_update(io,r+4,3u,0);
 if(!cb_clock_wait(io,r+4,12u,0,budget))return false;
 cb_update(io,r,1u<<24,0);
 if(!cb_clock_wait(io,r,1u<<25,0,budget))return false;
 cb_update(io,r,1u<<16,1u<<16);
 if(!cb_clock_wait(io,r,1u<<17,1u<<17,budget))return false;
 if(!cb_flash_latency(io))return false;
 cb_update(io,r+4,0x007ffff3u,0x00073c00u);
 cb_update(io,r+0x40,3u,0);
 cb_update(io,r,1u<<24,1u<<24);
 if(!cb_clock_wait(io,r,1u<<25,1u<<25,budget))return false;
 cb_update(io,r+4,3u,3u);
 return cb_clock_wait(io,r+4,12u,12u,budget)&&cb_clock_stock_ready(io,r);
}
#endif
