#include "key_service.h"
#include <assert.h>
static cb_packet packet;
static bool accept=true;
static bool sink(void *ctx,const cb_packet *p) { (void)ctx;if(!accept)return false;packet=*p;return true; }
int main(void) {
 cb_key_service s={0};
 cb_key_service_sample(&s,CB_KEY_VOL_UP,0);
 cb_key_service_sample(&s,CB_KEY_VOL_UP,30);
 assert(cb_key_service_offer(&s,30,true,sink,0));
 assert(packet.type==0x14&&packet.payload[0]==CB_KEY_VOL_UP&&packet.payload[2]==CB_KEY_VOL_UP);
 assert(!cb_key_service_offer(&s,40,true,sink,0));
 cb_key_service_sample(&s,CB_KEY_VOL_UP,100);
 assert(cb_key_service_offer(&s,130,true,sink,0)&&packet.payload[2]==0);
 accept=false;
 assert(!cb_key_service_offer(&s,201,true,sink,0));
 accept=true;
 assert(cb_key_service_offer(&s,202,true,sink,0)&&packet.payload[1]==0&&packet.payload[3]==2);
 cb_key_service_resync(&s);
 assert(cb_key_service_offer(&s,203,true,sink,0)&&packet.payload[3]==2);
 cb_key_service_sample(&s,CB_KEY_MODE,210);
 cb_key_service_sample(&s,CB_KEY_MODE,240);
 assert(cb_key_service_offer(&s,240,true,sink,0)&&packet.payload[2]==CB_KEY_MODE);
 cb_key_service_sample(&s,CB_KEY_UNKNOWN,241);
 assert(cb_key_service_offer(&s,241,true,sink,0)&&packet.payload[1]==0&&packet.payload[3]==2);
 return 0;
}
