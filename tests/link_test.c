#include "link.h"
#include <assert.h>
static bool feed(cb_link *l,cb_packet *p,uint32_t now) {
    uint8_t wire[CB_WIRE_MAX]; size_t n=cb_encode(p,wire,sizeof wire); bool result=false;
    for(size_t i=0;i<n;++i) if(cb_link_receive(l,wire[i],now)) result=true;
    return result;
}
int main(void) {
    cb_link l={0}; cb_packet p={.type=CB_HELLO,.seq=42};
    assert(feed(&l,&p,UINT32_MAX-10)&&l.ready);
    uint8_t wire[CB_WIRE_MAX]; size_t n=0;
    while(cb_pop(&l.tx,&wire[n])) ++n;
    assert(cb_decode(wire,n,&p)&&p.type==CB_HELLO&&p.seq==42&&p.payload[0]==CB_VERSION);
    p.type=CB_HEARTBEAT; p.len=0;
    assert(!feed(&l,&p,5)&&l.last_rx==5);
    cb_link_expire(&l,3004); assert(l.ready);
    cb_link_expire(&l,3005); assert(!l.ready);
    p.type=CB_HELLO;
    for(unsigned i=0;i<CB_QUEUE_CAP;++i) assert(cb_push(&l.tx,1));
    assert(!feed(&l,&p,4000)&&!l.ready&&l.tx.count==CB_QUEUE_CAP);
    p.len=255; assert(!cb_link_enqueue(&l,&p));
    return 0;
}
