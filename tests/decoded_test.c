#include "decoded.h"
#include <assert.h>
int main(void) {
 cb_vehicle v={0}; cb_packet p={0};
 cb_decoded_packet(&v,&p,7);
 assert(p.type==0x10 && p.seq==7 && p.len==7 && p.payload[0]==0);
 cb_signal_set(&v.turns,3,1);cb_signal_set(&v.coolant,-20,1);
 cb_decoded_packet(&v,&p,8);
 assert(p.payload[0]==5 && p.payload[1]==3 && p.payload[2]==0);
 assert(p.payload[3]==0 && p.payload[4]==0);
 assert(p.payload[5]==236 && p.payload[6]==255);
 cb_signal_expire(&v.coolant,2001,2000);
 cb_decoded_packet(&v,&p,9);
 assert(p.payload[0]==1 && p.payload[5]==0 && p.payload[6]==0);
 return 0;
}
