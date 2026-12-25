#ifndef CB_TELEMETRY_H
#define CB_TELEMETRY_H
#include "samples.h"
#include "codec.h"
enum { CB_SAMPLE_PACKET=0x15, CB_TELEMETRY_INTERVAL=50, CB_TELEMETRY_REFRESH=500, CB_TELEMETRY_TTL=2000 };
typedef struct { uint32_t last, sent[CB_SAMPLE_COUNT]; bool started, seen[CB_SAMPLE_COUNT]; uint8_t cursor,seq; } cb_telemetry;
typedef bool (*cb_packet_sink)(void *,const cb_packet *);
static inline bool cb_telemetry_offer(cb_telemetry *t,cb_samples *s,uint32_t now,bool ready,cb_packet_sink sink,void *ctx) {
    cb_samples_expire(s,now,CB_TELEMETRY_TTL);
    if(!ready || !sink || (t->started && (uint32_t)(now-t->last)<CB_TELEMETRY_INTERVAL)) return false;
    for(unsigned k=0;k<CB_SAMPLE_COUNT;++k) {
        unsigned i=(t->cursor+k)%CB_SAMPLE_COUNT;
        cb_sample *v=&s->slots[i];
        if(!v->valid && !v->dirty) continue;
        if(!v->dirty && t->seen[i] && (uint32_t)(now-t->sent[i])<CB_TELEMETRY_REFRESH) continue;
        cb_packet p={.type=CB_SAMPLE_PACKET,.seq=t->seq,.len=8};
        p.payload[0]=(uint8_t)cb_sample_ids[i]; p.payload[1]=(uint8_t)(cb_sample_ids[i]>>8);
        p.payload[2]=v->valid; p.payload[3]=v->valid?cb_sample_lengths[i]:0;
        for(unsigned j=0;j<4;++j) p.payload[4+j]=(uint8_t)(v->updated>>(8*j));
        if(v->valid) { memcpy(p.payload+8,v->data,cb_sample_lengths[i]); p.len+=cb_sample_lengths[i]; }
        t->last=now; t->started=true;
        if(!sink(ctx,&p)) {
            t->cursor=(uint8_t)((i+1)%CB_SAMPLE_COUNT);
            return false;
        }
        ++t->seq; t->seen[i]=true; t->sent[i]=now; v->dirty=false;
        t->cursor=(uint8_t)((i+1)%CB_SAMPLE_COUNT); return true;
    }
    return false;
}
static inline void cb_telemetry_resync(cb_telemetry *t,cb_samples *s) {
    for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) { t->seen[i]=false; s->slots[i].dirty=true; }
}
#endif
