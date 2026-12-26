#ifndef CB_LINK_H
#define CB_LINK_H
#include "codec.h"
#include "fw_version.h"
#include "queue.h"
#include "uart.h"
#include "../power/reverse.h"
enum { CB_HELLO=1, CB_HEARTBEAT=2, CB_GET_VERSION=3, CB_LINK_TIMEOUT=3000, CB_CLOCK_SET=0x22, CB_CONFIG=0x30, CB_ACK=0x7e, CB_ERROR=0x7f };
typedef struct { cb_rx rx; cb_queue tx; uint32_t last_rx; bool ready; uint32_t faults; cb_reverse reverse; } cb_link;
static inline bool cb_link_enqueue(void *ctx,const cb_packet *p) {
    cb_link *l=ctx; uint8_t wire[CB_WIRE_MAX];
    size_t n=cb_encode(p,wire,sizeof wire);
    if(!n || n>CB_QUEUE_CAP-l->tx.count) return false;
    for(size_t i=0;i<n;++i) cb_push(&l->tx,wire[i]);
    return true;
}
/* Keep control-response capacity available under telemetry backpressure. */
enum { CB_LINK_DATA_LIMIT=CB_QUEUE_CAP/2, CB_LINK_RAW_LIMIT=CB_QUEUE_CAP/4 };
static inline bool cb_link_data_enqueue(void *ctx,const cb_packet *p) {
    cb_link *l=ctx;
    if(l->tx.count>=CB_LINK_DATA_LIMIT) return false;
    return cb_link_enqueue(ctx,p);
}
static inline bool cb_link_raw_enqueue(void *ctx,const cb_packet *p) {
    cb_link *l=ctx;
    if(l->tx.count>=CB_LINK_RAW_LIMIT) return false;
    return cb_link_enqueue(ctx,p);
}
static inline void cb_link_expire(cb_link *l,uint32_t now) {
    if(l->ready && (uint32_t)(now-l->last_rx)>=CB_LINK_TIMEOUT) l->ready=false;
}
/* Return true only for a successfully acknowledged HELLO (resync event). */
static inline bool cb_link_receive(cb_link *l,uint8_t byte,uint32_t now) {
    cb_packet p;
    if(!cb_rx_byte(&l->rx,byte,&p)) return false;
    if(p.type==CB_HELLO && p.len==0) {
        cb_packet reply={.type=CB_HELLO,.seq=p.seq,.len=1,.payload={CB_VERSION}};
        l->ready=false;
        if(!cb_link_enqueue(l,&reply)) return false;
        l->ready=true; l->last_rx=now; return true;
    }
    if(p.type==CB_GET_VERSION && p.len==0) {
        cb_packet reply={.type=CB_GET_VERSION,.seq=p.seq,.len=13,
            .payload={CB_FW_MAJOR,CB_FW_MINOR,CB_FW_PATCH,CB_VERSION,1,'R','Z','-','M','Z','D','0','5'}};
        (void)cb_link_enqueue(l,&reply);
    }
    if(l->ready && p.type==CB_CLOCK_SET) {
        bool valid=p.len==2 && p.payload[0]<24 && p.payload[1]<60;
        cb_packet reply={.type=CB_ERROR,.seq=p.seq,.len=2,.payload={CB_CLOCK_SET,valid?2:1}};
        (void)cb_link_enqueue(l,&reply);
    }
    if(l->ready && p.type==CB_CONFIG) {
        uint16_t ms=p.len==3?(uint16_t)(p.payload[1]|((uint16_t)p.payload[2]<<8)):0;
        bool ok=p.len==3 && p.payload[0]==1 && ms<=CB_REVERSE_MAX_MS && ms%CB_REVERSE_STEP_MS==0;
        cb_packet reply={.type=ok?CB_ACK:CB_ERROR,.seq=p.seq,.len=2,.payload={CB_CONFIG,ok?0:1}};
        if(cb_link_enqueue(l,&reply) && ok) (void)cb_reverse_configure(&l->reverse,ms);
    }
    if(l->ready && p.type==CB_HEARTBEAT && p.len==0) l->last_rx=now;
    return false;
}
static inline bool cb_link_poll(cb_link *l,const cb_mmio *io,uint32_t base,uint32_t now,unsigned budget) {
    bool resync=false; cb_link_expire(l,now);
    for(unsigned i=0;i<budget;++i) {
        uint8_t byte; cb_uart_rx result=cb_uart_read(io,base,&byte);
        if(result==CB_UART_EMPTY) break;
        if(result==CB_UART_FAULT) { ++l->faults; l->rx.len=0; l->rx.discard=1; continue; }
        if(cb_link_receive(l,byte,now)) resync=true;
    }
    for(unsigned i=0;i<budget && l->tx.count;++i) {
        uint8_t byte=l->tx.data[l->tx.head];
        if(!cb_uart_write(io,base,byte)) break;
        cb_pop(&l->tx,&byte);
    }
    return resync;
}
#endif
