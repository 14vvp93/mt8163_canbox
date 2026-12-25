#include "telemetry.h"
#include <assert.h>
typedef struct { cb_packet p; bool accept; } mock;
static bool sink(void *ctx,const cb_packet *p) { mock *m=ctx; m->p=*p; return m->accept; }
int main(void) {
    cb_samples s={0}; cb_telemetry t={0}; mock m={0};
    cb_can_frame f={.id=0x201,.len=8,.data={42}};
    assert(cb_samples_observe(&s,&f,0));
    assert(!cb_telemetry_offer(&t,&s,0,true,sink,&m)&&s.slots[0].dirty);
    m.accept=true;
    assert(!cb_telemetry_offer(&t,&s,49,true,sink,&m));
    assert(cb_telemetry_offer(&t,&s,50,true,sink,&m));
    assert(m.p.seq==0 && m.p.len==16 && m.p.payload[8]==42);
    assert(!cb_telemetry_offer(&t,&s,549,true,sink,&m));
    assert(cb_telemetry_offer(&t,&s,550,true,sink,&m));
    assert(!cb_telemetry_offer(&t,&s,2000,false,sink,&m)&&!s.slots[0].valid);
    assert(cb_telemetry_offer(&t,&s,2000,true,sink,&m)&&m.p.len==8&&!m.p.payload[2]);
    cb_telemetry_resync(&t,&s);
    for(unsigned i=0;i<10;++i) assert(cb_telemetry_offer(&t,&s,2050+i*50,true,sink,&m));
    return 0;
}
