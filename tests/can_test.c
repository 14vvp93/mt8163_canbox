#include "can.h"
#include "tx_gate.h"
#include <assert.h>
typedef struct { uint32_t r[128]; unsigned writes; } mock;
static uint32_t rd(void *p,uint32_t a) { return ((mock*)p)->r[a/4]; }
static void wr(void *p,uint32_t a,uint32_t v) { mock *m=p; m->r[a/4]=v; ++m->writes; }
int main(void) {
    mock m={0}; cb_mmio io={&m,rd,wr}; cb_can_frame f={0};
    assert(cb_can_read(&io,0,&f)==CB_CAN_EMPTY && !m.writes);
    m.r[CB_CAN_RF0/4]=1; m.r[CB_CAN_RX0/4]=0x433u<<21;
    m.r[CB_CAN_RX0/4+1]=8; m.r[CB_CAN_RX0/4+2]=0x04030201; m.r[CB_CAN_RX0/4+3]=0x08070605;
    assert(cb_can_read(&io,0,&f)==CB_CAN_FRAME && f.id==0x433 && f.len==8 && !f.extended);
    for(unsigned i=0;i<8;++i) assert(f.data[i]==i+1);
    assert(m.r[CB_CAN_RF0/4]==CB_CAN_RELEASE);
    m.r[CB_CAN_RF0/4]=1; m.r[CB_CAN_RX0/4]=(0x1234567u<<3)|6; m.r[CB_CAN_RX0/4+1]=3;
    assert(cb_can_read(&io,0,&f)==CB_CAN_FRAME && f.extended && f.remote && f.id==0x1234567);
    for(unsigned i=0;i<8;++i) assert(!f.data[i]);
    m.r[CB_CAN_RF0/4]=1; m.r[CB_CAN_RX0/4+1]=9;
    assert(cb_can_read(&io,0,&f)==CB_CAN_INVALID && m.writes==3);
    assert(!cb_can_bus_off(&io,0)); m.r[CB_CAN_ESR/4]=4; assert(cb_can_bus_off(&io,0));
    cb_tx_gate g={0}; assert(!cb_tx_allowed(&g)); g.qualified=true; g.active=true;
    assert(cb_tx_allowed(&g)); cb_tx_fault(&g); g.active=true; assert(!cb_tx_allowed(&g));
    return 0;
}
