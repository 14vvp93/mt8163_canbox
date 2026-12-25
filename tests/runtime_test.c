#include "runtime.h"
#include "../firmware/core/iap_entry.h"
#include <assert.h>
#include "../firmware/core/iap_handoff.h"
static unsigned stage;
static bool prepare(void *ctx){(void)ctx;assert(stage==0);stage=1;return true;}
static bool marker(void *ctx,uint32_t addr,uint32_t value){assert(stage==1&&addr==CB_BOOT_META_BASE&&value==0x61);stage=2;return *(bool*)ctx;}
static void reset(void *ctx){(void)ctx;assert(stage==2);stage=3;}
typedef struct { uint32_t regs[256]; } mock;
static uint32_t rd(void *ctx,uint32_t a) { return ((mock*)ctx)->regs[a/4]; }
static void wr(void *ctx,uint32_t a,uint32_t v) {
    mock *m=ctx;
    if(a==CB_CAN_RF0 && (v&CB_CAN_RELEASE)) m->regs[a/4]=0;
    else m->regs[a/4]=v;
}
int main(void) {
    cb_runtime r={0}; mock m={0}; cb_mmio io={&m,rd,wr};
    m.regs[CB_CAN_RF0/4]=1; m.regs[CB_CAN_RX0/4]=0x265u<<21;
    m.regs[CB_CAN_RX0/4+1]=2; m.regs[CB_CAN_RX0/4+2]=0x60;
    cb_runtime_step(&r,&io,0,0x300,1);
    assert(r.can.frames==1 && r.vehicle.turns.valid && r.vehicle.turns.value==3);
    assert(!r.link.tx.count && !cb_tx_allowed(&r.gate));
    r.link.ready=true; r.link.last_rx=1;
    cb_runtime_step(&r,&io,0,0x300,2);
    assert(r.link.tx.count>0);
    cb_runtime_step(&r,&io,0,0x300,2001);
    assert(!r.vehicle.turns.valid && !r.samples.slots[2].valid);
    cb_runtime_step(&r,&io,0,0x300,3001); assert(!r.link.ready);
    cb_link l={0}; cb_packet p={.type=0x15,.len=255};
    assert(cb_link_enqueue(&l,&p) && l.tx.count>256);
    cb_can_frame f={.id=0x433,.len=8,.data={0,0,0,2}};
    r.now=4000;cb_runtime_frame(&r,&f);
    r.now=4500;cb_runtime_frame(&r,&f);
    assert(r.reverse_seen&&!r.link.reverse.active);
    f.len=7;cb_runtime_frame(&r,&f);assert(!r.reverse_seen);
    f=(cb_can_frame){.id=0x420,.len=8,.data={80,0,1}};
    cb_runtime_frame(&r,&f);assert(r.fuel.seen);
    f.data[0]=255;cb_runtime_frame(&r,&f);assert(!r.fuel.seen);
    f.data[0]=80;cb_runtime_frame(&r,&f);assert(r.fuel.seen);
    f=(cb_can_frame){.id=0x285,.len=3,.data={0x40}};
    cb_runtime_frame(&r,&f);assert(!r.fuel.seen);
    f.data[0]=0;r.now=5000;cb_runtime_frame(&r,&f);
    assert(cb_sleep_candidate(&r.sleep,10000,false,false));
    f.id=0x777;r.now=9000;cb_runtime_frame(&r,&f);
    assert(!cb_sleep_candidate(&r.sleep,10000,false,false));
    assert(cb_sleep_candidate(&r.sleep,14000,false,false));
    f.id=0x285;f.len=2;r.now=14001;cb_runtime_frame(&r,&f);
    assert(!cb_sleep_candidate(&r.sleep,20000,false,false));
    cb_iap_entry e={0};
    assert(!cb_iap_byte(&e,0xd9,0));
    assert(!cb_iap_byte(&e,0x46,1));
    assert(!cb_iap_byte(&e,0x8c,2));
    assert(cb_iap_byte(&e,0xee,3));
    assert(!cb_iap_byte(&e,0xd9,4));
    assert(!cb_iap_byte(&e,0x46,105));
    assert(!cb_iap_byte(&e,0x8c,106));
    assert(!cb_iap_byte(&e,0xee,107));
    assert(!cb_iap_byte(&e,0xd9,108));
    assert(!cb_iap_byte(&e,0xd9,109));
    assert(!cb_iap_byte(&e,0x46,110));
    assert(!cb_iap_byte(&e,0x8c,111));
    assert(cb_iap_byte(&e,0xee,112));
    bool ok=false;
    assert(!cb_iap_handoff(true,false,&ok,prepare,marker,reset)&&stage==0);
    assert(!cb_iap_handoff(false,true,&ok,prepare,marker,reset)&&stage==0);
    assert(!cb_iap_handoff(true,true,&ok,prepare,marker,reset)&&stage==2);
    stage=0;ok=true;
    assert(cb_iap_handoff(true,true,&ok,prepare,marker,reset)&&stage==3);
    return 0;
}
