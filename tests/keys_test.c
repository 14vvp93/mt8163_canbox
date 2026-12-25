#include "keys.h"
#include "../firmware/board/steering_adc.h"
#include <assert.h>
int main(void) {
 const cb_key_band bands[]={{0,10,CB_KEY_NONE},{20,30,CB_KEY_MODE},{30,40,CB_KEY_NEXT}};
 assert(cb_key_classify(25,bands,3)==CB_KEY_MODE);
 assert(cb_key_classify(30,bands,3)==CB_KEY_UNKNOWN);
 assert(cb_key_classify(15,bands,3)==CB_KEY_UNKNOWN);
 cb_keys s={0};cb_key_event e;
 cb_keys_sample(&s,CB_KEY_MODE,0);
 assert(!cb_keys_sample(&s,CB_KEY_MODE,60).pressed);
 cb_keys_sample(&s,CB_KEY_NONE,70);
 cb_keys_sample(&s,CB_KEY_NONE,120);assert(s.initialized);
 cb_keys_sample(&s,CB_KEY_MODE,130);
 assert(!cb_keys_sample(&s,CB_KEY_MODE,179).pressed);
 assert(cb_keys_sample(&s,CB_KEY_MODE,180).pressed==CB_KEY_MODE);
 e=cb_keys_expire(&s,281);assert(e.lost&&e.released==CB_KEY_MODE);
 assert(!cb_keys_sample(&s,CB_KEY_UNKNOWN,282).lost);
 assert(!cb_keys_sample(&s,CB_KEY_MODE,290).pressed);
 assert(!cb_keys_sample(&s,CB_KEY_MODE,350).pressed);
 cb_keys_sample(&s,CB_KEY_NONE,UINT32_MAX-70);
 cb_keys_sample(&s,CB_KEY_NONE,UINT32_MAX-20);assert(s.initialized);
 cb_keys_sample(&s,CB_KEY_VOL_UP,UINT32_MAX-15);
 assert(cb_keys_sample(&s,CB_KEY_VOL_UP,34).pressed==CB_KEY_VOL_UP);
 e=cb_keys_sample(&s,CB_KEY_UNKNOWN,35);assert(e.lost&&e.released==CB_KEY_VOL_UP);
 const uint16_t edges[]={0,111,112,379,380,751,752,1218,1219,1822,1823,2463,2464,3086,3087,4095,4096};
 const uint8_t raw[]={0,0,0x15,0x15,0x14,0x14,0x13,0x13,0x12,0x12,0x11,0x11,0x16,0x16,0,0,0xff};
 for(unsigned i=0;i<sizeof raw;++i)assert(cb_steering_raw(edges[i])==raw[i]);
 assert(cb_steering_key(2176)==CB_KEY_MODE);
 assert(cb_steering_key(1470)==CB_KEY_PREV);
 assert(cb_steering_key(969)==CB_KEY_NEXT);
 assert(cb_steering_key(2752)==CB_KEY_UNKNOWN);
 assert(cb_steering_key(536)==CB_KEY_UNKNOWN);
 assert(cb_steering_key(225)==CB_KEY_UNKNOWN);
 assert(cb_steering_key(4096)==CB_KEY_UNKNOWN);
 return 0;
}
