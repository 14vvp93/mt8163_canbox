#include "keys.h"
#include "../firmware/board/steering_adc.h"
#include <assert.h>
int main(void) {
 const cb_key_band bands[]={{0,10,CB_KEY_NONE},{20,30,CB_KEY_MODE},{30,40,CB_KEY_NEXT}};
 assert(cb_key_classify(25,bands,3)==CB_KEY_MODE);
 assert(cb_key_classify(30,bands,3)==CB_KEY_UNKNOWN);
 assert(cb_key_classify(15,bands,3)==CB_KEY_UNKNOWN);
 cb_keys s={0};cb_key_event e;
 e=cb_keys_sample(&s,CB_KEY_MODE,0);assert(!e.pressed);
 e=cb_keys_sample(&s,CB_KEY_MODE,29);assert(!e.pressed);
 e=cb_keys_sample(&s,CB_KEY_MODE,30);assert(e.pressed==CB_KEY_MODE);
 e=cb_keys_sample(&s,CB_KEY_MODE,80);assert(!e.pressed);
 e=cb_keys_sample(&s,CB_KEY_NEXT,90);assert(!e.pressed);
 e=cb_keys_sample(&s,CB_KEY_NEXT,120);assert(e.released==CB_KEY_MODE&&e.pressed==CB_KEY_NEXT);
 e=cb_keys_expire(&s,221);assert(e.released==CB_KEY_NEXT&&!s.stable);
 cb_keys_sample(&s,CB_KEY_VOL_UP,UINT32_MAX-15);
 e=cb_keys_sample(&s,CB_KEY_VOL_UP,14);assert(e.pressed==CB_KEY_VOL_UP);
 e=cb_keys_sample(&s,CB_KEY_UNKNOWN,15);assert(e.released==CB_KEY_VOL_UP);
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
