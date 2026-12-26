#ifndef CB_CAN_FILTER_H
#define CB_CAN_FILTER_H
#include "can_init.h"
#include "samples.h"
_Static_assert(CB_SAMPLE_COUNT==10,"Update filter bank layout when sample IDs change");
/* Candidate 32-bit identifier-list mode, standard data frames only.
 * Requires isolated transceiver and CAN initialization mode. */
static inline bool cb_can_filter_samples(const cb_mmio *io,uint32_t base) {
 if(!(io->read(io->ctx,base+CB_CAN_MSR)&1u)) return false;
 cb_update(io,base+CB_CAN_FMR,1,1);
 if(!(io->read(io->ctx,base+CB_CAN_FMR)&1u))return false;
 io->write(io->ctx,base+CB_CAN_FA1R,0);
 if(io->read(io->ctx,base+CB_CAN_FA1R)!=0)return false;
 cb_update(io,base+CB_CAN_FM1R,63,63);
 cb_update(io,base+CB_CAN_FS1R,63,63);
 cb_update(io,base+CB_CAN_FFA1R,63,0);
 if((io->read(io->ctx,base+CB_CAN_FM1R)&63u)!=63u||
    (io->read(io->ctx,base+CB_CAN_FS1R)&63u)!=63u||
    (io->read(io->ctx,base+CB_CAN_FFA1R)&63u)!=0)return false;
 for(unsigned i=0;i<CB_SAMPLE_COUNT;++i)
  io->write(io->ctx,base+CB_CAN_FILTER0+4*i,(uint32_t)cb_sample_ids[i]<<21);
 for(unsigned i=0;i<CB_SAMPLE_COUNT;++i)
  if(io->read(io->ctx,base+CB_CAN_FILTER0+4*i)!=((uint32_t)cb_sample_ids[i]<<21)) return false;
 for(unsigned i=10;i<12;++i){
  io->write(io->ctx,base+CB_CAN_FILTER0+4*i,0x79du<<21);
  if(io->read(io->ctx,base+CB_CAN_FILTER0+4*i)!=(0x79du<<21))return false;
 }
 io->write(io->ctx,base+CB_CAN_FA1R,63);
 if(io->read(io->ctx,base+CB_CAN_FA1R)!=63u)return false;
 cb_update(io,base+CB_CAN_FMR,1,0);
 return !(io->read(io->ctx,base+CB_CAN_FMR)&1u);
}
#endif
