#ifndef CB_CAN_INIT_H
#define CB_CAN_INIT_H
#include "can.h"
/* Candidate register map. Caller must isolate the transceiver during qualification. */
enum { CB_CAN_MCR=0, CB_CAN_MSR=4, CB_CAN_IER=0x14, CB_CAN_BTR_REG=0x1c,
       CB_CAN_FMR=0x200, CB_CAN_FM1R=0x204, CB_CAN_FS1R=0x20c,
       CB_CAN_FFA1R=0x214, CB_CAN_FA1R=0x21c, CB_CAN_FILTER0=0x240 };
#define CB_CAN_SILENT (UINT32_C(1)<<31)
static inline bool cb_can_wait(const cb_mmio *io,uint32_t addr,uint32_t mask,bool set,unsigned budget) {
    while(budget--) if(((io->read(io->ctx,addr)&mask)!=0)==set) return true;
    return false;
}
/* No automatic retry. On failure caller must keep transceiver isolated. */
typedef bool (*cb_can_filter_setup)(const cb_mmio *,uint32_t);
static inline bool cb_can_init_filtered(const cb_mmio *io,uint32_t base,uint32_t timing,unsigned budget,cb_can_filter_setup filter) {
    if(!budget || (timing&~UINT32_C(0x037f03ff))) return false;
    cb_update(io,base+CB_CAN_MCR,3,1);
    if(!cb_can_wait(io,base+CB_CAN_MSR,1,true,budget)) return false;
    io->write(io->ctx,base+CB_CAN_IER,0);
    io->write(io->ctx,base+CB_CAN_BTR_REG,timing|CB_CAN_SILENT);
    if(io->read(io->ctx,base+CB_CAN_BTR_REG)!=(timing|CB_CAN_SILENT)) return false;
    if(filter){
        if(!filter(io,base))return false;
    }else{
    cb_update(io,base+CB_CAN_FMR,1,1);
    cb_update(io,base+CB_CAN_FA1R,1,0);
    cb_update(io,base+CB_CAN_FM1R,1,0);
    cb_update(io,base+CB_CAN_FS1R,1,1);
    cb_update(io,base+CB_CAN_FFA1R,1,0);
    io->write(io->ctx,base+CB_CAN_FILTER0,0);
    io->write(io->ctx,base+CB_CAN_FILTER0+4,0);
    cb_update(io,base+CB_CAN_FA1R,1,1);
    cb_update(io,base+CB_CAN_FMR,1,0);
    }
    cb_update(io,base+CB_CAN_MCR,1,0);
    return cb_can_wait(io,base+CB_CAN_MSR,1,false,budget);
}
static inline bool cb_can_init_passive(const cb_mmio *io,uint32_t base,uint32_t timing,unsigned budget){
 return cb_can_init_filtered(io,base,timing,budget,0);
}
#endif
