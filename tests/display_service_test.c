#include "display_service.h"
#include <assert.h>
static uint32_t regs[128];static unsigned writes;
static uint32_t rd(void *c,uint32_t a){(void)c;return regs[a/4];}
static void wr(void *c,uint32_t a,uint32_t v){(void)c;if(a==CB_TX_TSR&&v==CB_TX_RQCP)regs[a/4]&=~(CB_TX_RQCP|CB_TX_OK);else if(a==CB_TX_MB0&&(v&1u)){regs[a/4]=v;regs[CB_TX_TSR/4]&=~CB_TX_EMPTY;}else regs[a/4]=v;++writes;}
int main(void){
 cb_display_service s={0};cb_tx_gate g={0};cb_mmio io={0,rd,wr};
 cb_display_step(&s,&io,0,&g,0);assert(!writes);
 cb_trip_schedule_start(&s.schedule,0);g.active=g.qualified=true;
 regs[CB_TX_TSR/4]=CB_TX_EMPTY;
 cb_display_step(&s,&io,0,&g,0);assert(s.tx.pending&&!s.schedule.startup);
 regs[CB_TX_TSR/4]=CB_TX_RQCP|CB_TX_OK|CB_TX_EMPTY;
 cb_display_step(&s,&io,0,&g,1);assert(s.schedule.startup==1&&!s.tx.pending);
 regs[CB_TX_TSR/4]=CB_TX_EMPTY;
 cb_display_step(&s,&io,0,&g,213);
 regs[CB_TX_TSR/4]=CB_TX_RQCP|CB_TX_OK|CB_TX_EMPTY;
 cb_display_step(&s,&io,0,&g,214);assert(s.schedule.startup==2);
 cb_display_key(&s,CB_KEY_MODE,true,215);
 cb_display_event(&s,(cb_key_event){.released=CB_KEY_MODE,.lost=true},1800);assert(s.pending==CB_TRIP_EXIT&&!s.control.held);
 cb_display_step(&s,&io,0,&g,216);assert(s.tx.pending&&!s.schedule.active);
 cb_display_step(&s,&io,0,&g,296);assert(s.fault&&g.fault&&!s.schedule.enabled);
 s=(cb_display_service){0};g=(cb_tx_gate){.active=true,.qualified=true};
 cb_trip_schedule_start(&s.schedule,0);s.schedule.startup=2;
 cb_display_event(&s,(cb_key_event){.pressed=CB_KEY_MODE},0);
 assert(s.control.held==CB_KEY_MODE);
 cb_display_event(&s,(cb_key_event){.released=CB_KEY_MODE},1500);
 assert(s.pending==CB_TRIP_ENTER);
 cb_display_action(&s,CB_TRIP_PAGE);assert(s.fault);
 cb_display_step(&s,&io,0,&g,1501);assert(g.fault&&!s.schedule.enabled);
 s=(cb_display_service){0};cb_trip_schedule_start(&s.schedule,0);
 cb_display_action(&s,CB_TRIP_ENTER);assert(s.pending==CB_TRIP_ENTER);
 cb_display_action(&s,CB_TRIP_EXIT);assert(s.pending==CB_TRIP_EXIT&&!s.fault);
 return 0;
}
