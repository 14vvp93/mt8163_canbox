#include "cortex.h"
#include <assert.h>
typedef struct { uint32_t a[8],v[8]; unsigned n; } mock;
static uint32_t rd(void *ctx,uint32_t a) { (void)ctx;(void)a;return 0; }
static void wr(void *ctx,uint32_t a,uint32_t v) { mock *m=ctx;assert(m->n<8);m->a[m->n]=a;m->v[m->n++]=v; }
int main(void) {
    mock m={0}; cb_mmio io={&m,rd,wr};
    assert(!cb_nvic_enable(&io,112)&&!cb_systick_start(&io,999)&&m.n==0);
    assert(cb_nvic_enable(&io,37)&&m.a[0]==0xe000e104u&&m.v[0]==32);
    assert(cb_nvic_disable(&io,37)&&m.a[1]==0xe000e184u&&m.v[1]==32);
    assert(cb_nvic_clear(&io,37)&&m.a[2]==0xe000e284u&&m.v[2]==32);
    assert(cb_systick_start(&io,36000000)&&m.n==7);
    assert(m.a[3]==0xe000e010u&&m.v[3]==0);
    assert(m.a[4]==0xe000e014u&&m.v[4]==35999);
    assert(m.a[5]==0xe000e018u&&m.v[5]==0);
    assert(m.a[6]==0xe000e010u&&m.v[6]==7);
    return 0;
}
