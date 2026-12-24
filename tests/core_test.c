#include "codec.h"
#include "scheduler.h"
#include "queue.h"
#include <assert.h>
#include <string.h>
int main(void) {
    assert(cb_crc((const uint8_t*)"123456789",9)==0x29b1);
    cb_packet p={0}, q={0}; uint8_t wire[CB_WIRE_MAX];
    for (unsigned len=0;len<=255;++len) {
        p.len=(uint8_t)len; p.type=16; p.seq=42;
        for (unsigned pattern=0;pattern<3;++pattern) {
            for(unsigned i=0;i<len;++i) p.payload[i]=(uint8_t)(pattern==0?0:pattern==1?255:i);
            size_t n=cb_encode(&p,wire,sizeof wire);
            assert(n && cb_decode(wire,n,&q));
            assert(q.len==p.len && q.type==p.type && q.seq==p.seq && !memcmp(p.payload,q.payload,len));
            assert(!cb_decode(wire,n-1,&q));
            cb_rx rx={0};
            for(size_t i=0;i<n;++i) assert(cb_rx_byte(&rx,wire[i],&q)==(i==n-1));
        }
    }
    cb_rx rx={0};
    for(unsigned i=0;i<1000;++i) assert(!cb_rx_byte(&rx,1,&q));
    assert(!cb_rx_byte(&rx,0,&q));
    size_t n=cb_encode(&p,wire,sizeof wire);
    for(size_t i=0;i<n;++i) assert(cb_rx_byte(&rx,wire[i],&q)==(i==n-1));
    wire[1]^=1; assert(!cb_decode(wire,n,&q));
    cb_timer t={UINT32_MAX-4,10}; assert(!cb_due(&t,3)); assert(cb_due(&t,5)); assert(!cb_due(&t,5));
    cb_queue b={0}; uint8_t v;
    for(unsigned i=0;i<CB_QUEUE_CAP;++i) assert(cb_push(&b,(uint8_t)i));
    assert(!cb_push(&b,0));
    for(unsigned i=0;i<CB_QUEUE_CAP;++i) assert(cb_pop(&b,&v)&&v==(uint8_t)i);
    assert(!cb_pop(&b,&v));
    return 0;
}
