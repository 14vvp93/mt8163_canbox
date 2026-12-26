#include "link.h"
#include <assert.h>
static bool feed(cb_link *l,cb_packet *p,uint32_t now) {
    uint8_t wire[CB_WIRE_MAX]; size_t n=cb_encode(p,wire,sizeof wire); bool result=false;
    for(size_t i=0;i<n;++i) if(cb_link_receive(l,wire[i],now)) result=true;
    return result;
}
int main(void) {
    cb_link version_link={0};
    cb_packet query={.type=CB_GET_VERSION,.seq=17};
    assert(!feed(&version_link,&query,0)&&!version_link.ready);
    uint8_t version_wire[CB_WIRE_MAX];size_t vn=0;
    while(cb_pop(&version_link.tx,&version_wire[vn]))++vn;
    assert(cb_decode(version_wire,vn,&query)&&query.type==CB_GET_VERSION&&query.seq==17&&query.len==13);
    const uint8_t expected[]={CB_FW_MAJOR,CB_FW_MINOR,CB_FW_PATCH,CB_VERSION,1,'R','Z','-','M','Z','D','0','5'};
    for(unsigned i=0;i<sizeof expected;++i)assert(query.payload[i]==expected[i]);
    query.len=1;assert(!feed(&version_link,&query,1)&&!version_link.tx.count);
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
    l=(cb_link){0};
    p=(cb_packet){.type=CB_CONFIG,.seq=9,.len=3,.payload={1,100,0}};
    assert(!feed(&l,&p,0)&&!l.reverse.configured&&!l.tx.count);
    l.ready=true;
    assert(!feed(&l,&p,1)&&l.reverse.configured&&l.reverse.delay_ms==100);
    n=0;while(cb_pop(&l.tx,&wire[n]))++n;
    cb_packet reply;
    assert(cb_decode(wire,n,&reply)&&reply.type==CB_ACK&&reply.seq==9);
    p.payload[1]=11;
    assert(!feed(&l,&p,2)&&l.reverse.delay_ms==100);
    n=0;while(cb_pop(&l.tx,&wire[n]))++n;
    assert(cb_decode(wire,n,&reply)&&reply.type==CB_ERROR);
    p=(cb_packet){.type=CB_CLOCK_SET,.seq=10,.len=2,.payload={23,59}};
    assert(!feed(&l,&p,2));
    n=0;while(cb_pop(&l.tx,&wire[n]))++n;
    assert(cb_decode(wire,n,&reply)&&reply.type==CB_ERROR&&reply.seq==10&&reply.len==2&&reply.payload[0]==CB_CLOCK_SET&&reply.payload[1]==2);
    p.payload[0]=24;
    assert(!feed(&l,&p,2));
    n=0;while(cb_pop(&l.tx,&wire[n]))++n;
    assert(cb_decode(wire,n,&reply)&&reply.type==CB_ERROR&&reply.payload[1]==1);
    p=(cb_packet){.type=CB_CONFIG,.seq=9,.len=3,.payload={1,200,0}};
    for(unsigned i=0;i<CB_QUEUE_CAP;++i)assert(cb_push(&l.tx,1));
    assert(!feed(&l,&p,3)&&l.reverse.delay_ms==100);
    l=(cb_link){0};
    p=(cb_packet){.type=0x15,.len=16};
    for(unsigned i=0;i<CB_LINK_RAW_LIMIT;++i)assert(cb_push(&l.tx,1));
    assert(!cb_link_raw_enqueue(&l,&p));
    assert(cb_link_data_enqueue(&l,&p));
    while(l.tx.count<CB_LINK_DATA_LIMIT)assert(cb_push(&l.tx,1));
    assert(!cb_link_data_enqueue(&l,&p));
    p=(cb_packet){.type=CB_HELLO,.len=0};
    assert(feed(&l,&p,10)&&l.ready);
    return 0;
}
