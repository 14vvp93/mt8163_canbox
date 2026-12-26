#ifndef CB_IRQ_RUNTIME_H
#define CB_IRQ_RUNTIME_H
#include "runtime.h"
#include "irq_rx.h"
#include "iap_entry.h"
typedef struct {
 cb_runtime app;
 cb_irq_rx rx;
 cb_uart_ring tx;
 unsigned can_loss,uart_loss;
 bool reset_pending;
 cb_iap_entry iap;
 bool iap_requested;
} cb_irq_runtime;
static inline void cb_irq_runtime_tx(cb_irq_runtime *r,const cb_mmio *io,uint32_t base) {
 if(!(io->read(io->ctx,base+CB_UART_STS)&CB_UART_TXE)) return;
 uint8_t v;
 if(cb_uart_ring_pop(&r->tx,&v)) io->write(io->ctx,base+CB_UART_DAT,v);
 /* Caller owns TXE interrupt enable/disable and wakeup handshake. */
}
static inline void cb_irq_runtime_step(cb_irq_runtime *r,const cb_mmio *io,uint32_t base,uint32_t now) {
 cb_runtime *a=&r->app; a->now=now;
 if(r->iap_requested)return;
 unsigned loss=atomic_load(&r->rx.can_dropped)+atomic_load(&r->rx.can_invalid);
 bool overrun=(io->read(io->ctx,base+CB_CAN_RF0)&16u)!=0;
 if(overrun) { ++a->can.overruns; io->write(io->ctx,base+CB_CAN_RF0,16u); }
 if(cb_can_bus_off(io,base)) { a->can.bus_off=true; cb_tx_fault(&a->gate); }
 cb_can_event f;
 if(loss!=r->can_loss || overrun || a->can.bus_off) {
  r->can_loss=loss;
  cb_fuel_break(&a->fuel);
  a->reverse_seen=false;
  a->illumination.valid=false;
  (void)cb_reverse_step(&a->link.reverse,now,false,false);
  memset(&a->vehicle,0,sizeof a->vehicle);
  for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) { a->samples.slots[i].valid=false; a->samples.slots[i].dirty=true; }
  for(unsigned i=0;i<32&&cb_can_ring_pop(&r->rx.can,&f);++i) {}
 } else {
  for(unsigned i=0;i<8&&cb_can_ring_pop(&r->rx.can,&f);++i) { ++a->can.frames; a->now=f.tick; cb_runtime_frame(a,&f.frame); }
 }
 a->now=now;
 if(a->fuel.seen && (uint32_t)(now-a->fuel.tick)>250) cb_fuel_break(&a->fuel);
 cb_signal_expire(&a->vehicle.turns,now,CB_TELEMETRY_TTL);
 cb_signal_expire(&a->vehicle.ignition,now,CB_TELEMETRY_TTL);
 cb_signal_expire(&a->vehicle.coolant,now,CB_TELEMETRY_TTL);
 cb_domains_expire(&a->vehicle,now,CB_TELEMETRY_TTL);
 bool was_ready=a->link.ready;
 cb_link_expire(&a->link,now);
 if(was_ready&&!a->link.ready) r->reset_pending=true;
 loss=atomic_load(&r->rx.uart_dropped)+atomic_load(&r->rx.uart_fault);
 uint8_t v;
 if(loss!=r->uart_loss) {
  r->iap=(cb_iap_entry){0};
  r->uart_loss=loss; r->reset_pending=true; a->link.ready=false; ++a->link.faults;
  a->link.rx.len=0; a->link.rx.discard=1;
  for(unsigned i=0;i<512&&cb_uart_ring_pop(&r->rx.uart,&v);++i) {}
 } else if(!r->reset_pending) {
  for(unsigned i=0;i<32&&cb_uart_ring_pop(&r->rx.uart,&v);++i){
   /* Legacy raw entry is accepted only outside an active Android session. */
   if(!a->link.ready && (r->iap.matched || (!a->link.rx.len || a->link.rx.discard))){
    if(cb_iap_byte(&r->iap,v,now)){r->iap_requested=true;return;}
   }else r->iap=(cb_iap_entry){0};
   if(cb_link_receive(&a->link,v,now)) { cb_telemetry_resync(&a->telemetry,&a->samples); a->decoded.valid=false; a->fuel_service.attempted=false; a->domains.valid=0; cb_key_service_resync(&a->keys); }
  }
 }
 if((uint32_t)(now-a->reverse_tick)>=CB_REVERSE_TTL_MS) a->reverse_seen=false;
 if(!a->reverse_seen || a->can.bus_off)
     (void)cb_reverse_step(&a->link.reverse,now,false,false);
 if(r->reset_pending) return;
 cb_decoded_offer(&a->decoded,&a->vehicle,now,a->link.ready,cb_link_data_enqueue,&a->link);
 cb_key_service_offer(&a->keys,now,a->link.ready,cb_link_data_enqueue,&a->link);
 cb_domain_offer(&a->domains,&a->vehicle,now,a->link.ready,cb_link_data_enqueue,&a->link);
 cb_fuel_offer(&a->fuel_service,&a->fuel,now,a->link.ready,cb_link_data_enqueue,&a->link);
 cb_telemetry_offer(&a->telemetry,&a->samples,now,a->link.ready,cb_link_raw_enqueue,&a->link);
 for(unsigned i=0;i<32&&a->link.tx.count;++i) {
  v=a->link.tx.data[a->link.tx.head];
  if(!cb_uart_ring_push(&r->tx,v)) break;
  cb_pop(&a->link.tx,&v);
 }
}
#endif
