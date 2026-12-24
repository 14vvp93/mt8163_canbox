#include "samples.h"
#include <assert.h>
int main(void) {
    cb_samples s={0}; cb_can_frame f={0};
    for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) {
        f.id=cb_sample_ids[i]; f.len=cb_sample_lengths[i]; f.data[0]=(uint8_t)i;
        assert(cb_samples_observe(&s,&f,UINT32_MAX-5));
        assert(s.slots[i].valid && s.slots[i].dirty);
        s.slots[i].dirty=false;
        assert(cb_samples_observe(&s,&f,UINT32_MAX-4) && !s.slots[i].dirty);
        --f.len; assert(!cb_samples_observe(&s,&f,0)); ++f.len;
        f.remote=true; assert(!cb_samples_observe(&s,&f,0)); f.remote=false;
    }
    cb_samples_expire(&s,4,10); assert(s.slots[0].valid);
    cb_samples_expire(&s,5,10);
    for(unsigned i=0;i<CB_SAMPLE_COUNT;++i) assert(!s.slots[i].valid && s.slots[i].dirty);
    assert(cb_samples_observe(&s,&f,6));
    return 0;
}
