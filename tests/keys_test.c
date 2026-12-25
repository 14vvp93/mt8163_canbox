#include "keys.h"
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
 return 0;
}
