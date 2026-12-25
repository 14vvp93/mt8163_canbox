#ifndef CB_CAN_TX_H
#define CB_CAN_TX_H
#include "can.h"
#include "tx_gate.h"
/* Candidate bxCAN mailbox 0 layout; hardware qualification required. */
enum { CB_TX_TSR=8, CB_TX_MB0=0x180, CB_TX_RQCP=1, CB_TX_OK=2,
 CB_TX_ABORT=1u<<7, CB_TX_EMPTY=1u<<26 };
typedef enum { CB_TX_DENIED, CB_TX_BUSY, CB_TX_PENDING, CB_TX_COMPLETE, CB_TX_FAILED } cb_tx_result;
typedef struct { bool pending,aborting; } cb_can_tx;
static inline void cb_can_tx_abort(cb_can_tx *s,const cb_mmio *io,uint32_t base,cb_tx_gate *g) {
 cb_tx_fault(g);
 if(s->pending&&!s->aborting){s->aborting=true;io->write(io->ctx,base+CB_TX_TSR,CB_TX_ABORT);}
}
static inline bool cb_can_tx_abort_done(cb_can_tx *s,const cb_mmio *io,uint32_t base) {
 if(!s->pending)return true;
 if(!s->aborting)return false;
 uint32_t status=io->read(io->ctx,base+CB_TX_TSR);
 if(!(status&CB_TX_EMPTY))return false;
 if(status&CB_TX_RQCP)io->write(io->ctx,base+CB_TX_TSR,CB_TX_RQCP);
 s->pending=false;s->aborting=false;return true;
}
static inline cb_tx_result cb_can_tx_poll(cb_can_tx *s,const cb_mmio *io,uint32_t base,cb_tx_gate *g) {
 if(!s->pending)return CB_TX_DENIED;
 if(!cb_tx_allowed(g)||cb_can_bus_off(io,base)) {
  cb_can_tx_abort(s,io,base,g);return CB_TX_FAILED;
 }
 uint32_t status=io->read(io->ctx,base+CB_TX_TSR);
 if(!(status&CB_TX_RQCP))return CB_TX_PENDING;
 io->write(io->ctx,base+CB_TX_TSR,CB_TX_RQCP);s->pending=false;
 if(status&CB_TX_OK)return CB_TX_COMPLETE;
 cb_tx_fault(g);return CB_TX_FAILED;
}
static inline cb_tx_result cb_can_tx_submit(cb_can_tx *s,const cb_mmio *io,uint32_t base,cb_tx_gate *g,const cb_can_frame *f) {
 if(!cb_tx_allowed(g))return CB_TX_DENIED;
 if(cb_can_bus_off(io,base)){cb_can_tx_abort(s,io,base,g);return CB_TX_FAILED;}
 if(f->extended||f->remote||f->id>0x7ff||f->len>8)return CB_TX_DENIED;
 if(s->pending||!(io->read(io->ctx,base+CB_TX_TSR)&CB_TX_EMPTY))return CB_TX_BUSY;
 uint32_t lo=0,hi=0,a=base+CB_TX_MB0;
 for(unsigned i=0;i<f->len;++i) {
  if(i<4)lo|=(uint32_t)f->data[i]<<(8*i);
  else hi|=(uint32_t)f->data[i]<<(8*(i-4));
 }
 io->write(io->ctx,base+CB_TX_TSR,CB_TX_RQCP);
 io->write(io->ctx,a+4,f->len);
 io->write(io->ctx,a+8,lo);io->write(io->ctx,a+12,hi);
 s->pending=true;
 io->write(io->ctx,a,(f->id<<21)|1u);
 return CB_TX_PENDING;
}
#endif
