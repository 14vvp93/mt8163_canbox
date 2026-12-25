#include "can_filter.h"
#include "can_service.h"
#include <assert.h>
typedef struct { uint32_t r[256]; bool stuck; unsigned writes; } mock;
static uint32_t rd(void *p,uint32_t a) { return ((mock*)p)->r[a/4]; }
static void wr(void *p,uint32_t a,uint32_t v) {
    mock *m=p; ++m->writes;
    if(a==CB_CAN_RF0) { m->r[a/4]&=~(v&16u); if(v&32u) m->r[a/4]&=~3u; return; }
    m->r[a/4]=v;
    if(a==CB_CAN_MCR && !m->stuck) m->r[CB_CAN_MSR/4]=v&1;
}
static void sink(void *p,const cb_can_frame *f) { unsigned *n=p; assert(f->id==0x433); ++*n; }
int main(void) {
    mock m={0}; cb_mmio io={&m,rd,wr};
    assert(!cb_can_init_passive(&io,0,0,0)&&!m.writes);
    m.stuck=true; assert(!cb_can_init_passive(&io,0,0x003c0007,3));
    m.stuck=false; assert(cb_can_init_passive(&io,0,0x003c0007,3));
    assert(m.r[CB_CAN_BTR_REG/4]==0x803c0007);
    assert(m.r[CB_CAN_FA1R/4]==1 && m.r[CB_CAN_IER/4]==0);
    assert(cb_can_init_filtered(&io,0,0x003c0007,3,cb_can_filter_samples));
    assert(m.r[CB_CAN_FA1R/4]==31 && m.r[CB_CAN_MSR/4]==0);
    cb_can_stats s={0}; cb_tx_gate g={true,true,false}; unsigned n=0;
    m.r[CB_CAN_ESR/4]=4; m.r[CB_CAN_RF0/4]=17;
    m.r[CB_CAN_RX0/4]=0x433u<<21;
    cb_can_poll(&io,0,&s,&g,sink,&n,4);
    assert(s.bus_off && s.overruns==1 && s.frames==1 && n==1 && !cb_tx_allowed(&g));
    return 0;
}
