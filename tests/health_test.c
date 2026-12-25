#include "health.h"
#include "clock_check.h"
#include <assert.h>
typedef struct { uint32_t ctrl,cfg; } mock;
static uint32_t rd(void *ctx,uint32_t a) { mock *m=ctx;return a==0?m->ctrl:m->cfg; }
static void wr(void *ctx,uint32_t a,uint32_t v) { (void)ctx;(void)a;(void)v;assert(0); }
int main(void) {
    mock m={0x030355c3,0x00073c0f}; cb_mmio io={&m,rd,wr};
    assert(cb_clock_stock_ready(&io,0)); m.ctrl^=0x02000000;
    assert(!cb_clock_stock_ready(&io,0)); m.ctrl^=0x02000000; m.cfg^=4;
    assert(!cb_clock_stock_ready(&io,0));
    cb_health h={.last=UINT32_MAX-20};
    cb_health_mark(&h,CB_HEALTH_ALL); assert(!cb_health_feed_due(&h,10));
    assert(cb_health_feed_due(&h,30)); cb_health_fed(&h,30); assert(!cb_health_feed_due(&h,80));
    cb_health_mark(&h,CB_HEALTH_ALL); assert(cb_health_feed_due(&h,80)); cb_health_fed(&h,80);
    assert(!cb_health_feed_due(&h,171)&&h.fault);
    cb_health_mark(&h,CB_HEALTH_ALL); assert(!cb_health_feed_due(&h,400));
    return 0;
}
