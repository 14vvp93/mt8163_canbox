#ifndef CB_REVERSE_OUTPUT_H
#define CB_REVERSE_OUTPUT_H
#include "pin_start.h"
/* PB0 logical high follows stock. External polarity must be qualified. */
static inline void cb_reverse_output(const cb_mmio *io,bool active){
 io->write(io->ctx,CB_GPIOB_BASE+0x18,active?1u:1u<<16);
}
static inline bool cb_reverse_output_start(const cb_mmio *io,bool qualified){
 if(!qualified)return false;
 cb_update(io,CB_RCC_BASE+CB_RCC_APB2_ENABLE,8u,8u);
 if(!(io->read(io->ctx,CB_RCC_BASE+CB_RCC_APB2_ENABLE)&8u))return false;
 cb_update(io,CB_GPIOB_BASE,3u,0);
 cb_reverse_output(io,false);
 cb_update(io,CB_GPIOB_BASE+4,1u,0);
 cb_update(io,CB_GPIOB_BASE+0x0c,3u,0);
 cb_update(io,CB_GPIOB_BASE,3u,1u);
 if((io->read(io->ctx,CB_GPIOB_BASE)&3u)!=1u){
  cb_reverse_output(io,false);
  return false;
 }
 return true;
}
#endif
