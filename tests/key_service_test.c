#include "key_service.h"
#include <assert.h>
static cb_packet packet;
static bool accept=true;
static bool sink(void *ctx,const cb_packet *p) { (void)ctx;if(!accept)return false;packet=*p;return true; }
int main(void) {
 cb_key_service s={0};
 cb_key_service_sample(&s,CB_KEY_NONE,0);
 cb_key_service_sample(&s,CB_KEY_NONE,50);
 cb_key_service_sample(&s,CB_KEY_VOL_UP,60);
 cb_key_service_sample(&s,CB_KEY_VOL_UP,110);
 assert(cb_key_service_offer(&s,110,true,sink,0));
 assert(packet.type==0x14&&packet.payload[0]==CB_KEY_VOL_UP&&packet.payload[2]==CB_KEY_VOL_UP);
 assert(!cb_key_service_offer(&s,120,true,sink,0));
 cb_key_service_sample(&s,CB_KEY_VOL_UP,180);
 assert(cb_key_service_offer(&s,210,true,sink,0)&&packet.payload[2]==0);
 accept=false;
 assert(!cb_key_service_offer(&s,281,true,sink,0));
 accept=true;
 assert(cb_key_service_offer(&s,282,true,sink,0)&&packet.payload[1]==0&&packet.payload[3]==2);
 cb_key_service_sample(&s,CB_KEY_UNKNOWN,283);
 assert(!cb_key_service_offer(&s,283,true,sink,0));
 cb_key_service_sample(&s,CB_KEY_MODE,290);
 cb_key_service_sample(&s,CB_KEY_MODE,350);
 assert(!cb_key_service_offer(&s,350,true,sink,0));
 cb_key_service_sample(&s,CB_KEY_NONE,360);
 cb_key_service_sample(&s,CB_KEY_NONE,410);
 cb_key_service_sample(&s,CB_KEY_MODE,420);
 cb_key_service_sample(&s,CB_KEY_MODE,470);
 assert(cb_key_service_offer(&s,470,true,sink,0)&&packet.payload[2]==CB_KEY_MODE);
 cb_key_service_sample(&s,CB_KEY_UNKNOWN,471);
 assert(cb_key_service_offer(&s,471,true,sink,0)&&packet.payload[3]==2);
 return 0;
}
