#include "can_filter.h"
#include "idle.h"
#include <assert.h>
typedef struct { uint32_t reg[256]; uint32_t reject; } mock;
static uint32_t rd(void *c,uint32_t a) { return ((mock*)c)->reg[a/4]; }
static void wr(void *c,uint32_t a,uint32_t v) { mock *m=c;if(a!=m->reject)m->reg[a/4]=v; }
int main(void) {
 mock m={0}; cb_mmio io={&m,rd,wr};
 assert(!cb_can_filter_samples(&io,0));
 m.reg[CB_CAN_MSR/4]=1;
 assert(cb_can_filter_samples(&io,0));
 assert(m.reg[CB_CAN_FA1R/4]==31);
 for(unsigned i=0;i<10;++i) assert(m.reg[CB_CAN_FILTER0/4+i]==((uint32_t)cb_sample_ids[i]<<21));
 mock bad={0};cb_mmio bad_io={&bad,rd,wr};
 bad.reg[CB_CAN_MSR/4]=1;bad.reject=CB_CAN_FS1R;
 assert(!cb_can_filter_samples(&bad_io,0));
 assert(bad.reg[CB_CAN_FA1R/4]==0 && (bad.reg[CB_CAN_FMR/4]&1u));
 cb_idle p={0}; assert(!cb_idle_candidate(&p,6000,false,false,true));
 cb_idle_activity(&p,UINT32_MAX-100);
 assert(cb_idle_candidate(&p,5000,false,false,true));
 assert(!cb_idle_candidate(&p,5000,true,false,true));
 assert(!cb_idle_candidate(&p,5000,false,true,true));
 assert(!cb_idle_candidate(&p,5000,false,false,false));
 return 0;
}
