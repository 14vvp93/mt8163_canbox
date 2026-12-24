#include "decoded_service.h"
#include <assert.h>
static bool sink(void *ctx,const cb_packet *p) { unsigned *n=ctx;assert(p->type==0x10);++*n;return *n!=2; }
int main(void) {
 cb_decoded_service s={0};cb_vehicle v={0};unsigned n=0;
 assert(!cb_decoded_offer(&s,&v,0,false,sink,&n));
 assert(cb_decoded_offer(&s,&v,0,true,sink,&n));
 cb_signal_set(&v.turns,1,1);
 assert(!cb_decoded_offer(&s,&v,19,true,sink,&n));
 assert(!cb_decoded_offer(&s,&v,20,true,sink,&n));
 assert(cb_decoded_offer(&s,&v,40,true,sink,&n));
 assert(!cb_decoded_offer(&s,&v,539,true,sink,&n));
 assert(cb_decoded_offer(&s,&v,540,true,sink,&n));
 s.valid=false;
 assert(cb_decoded_offer(&s,&v,560,true,sink,&n));
 return 0;
}
