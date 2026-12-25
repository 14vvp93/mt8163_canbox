#include "codec.h"
#include <assert.h>
#include <string.h>
static uint32_t rng=0x9e3779b9u;
static uint8_t next(void){
 rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return (uint8_t)rng;
}
int main(void){
 cb_rx rx={0};cb_packet p={0},out={0};
 uint8_t wire[CB_WIRE_MAX];
 for(unsigned i=0;i<200000;++i){
  (void)cb_rx_byte(&rx,next(),&out);
  assert(rx.len<=sizeof rx.data);
 }
 for(unsigned i=0;i<4096;++i){
  p.type=next();p.seq=next();p.len=next();
  for(unsigned j=0;j<p.len;++j)p.payload[j]=next();
  size_t n=cb_encode(&p,wire,sizeof wire);
  assert(n&&n<=sizeof wire);
  (void)cb_rx_byte(&rx,0,&out);
  int result=0;
  for(size_t j=0;j<n;++j)result=cb_rx_byte(&rx,wire[j],&out);
  assert(result==1&&out.type==p.type&&out.seq==p.seq&&out.len==p.len);
  assert(!memcmp(p.payload,out.payload,p.len));
 }
 return 0;
}
