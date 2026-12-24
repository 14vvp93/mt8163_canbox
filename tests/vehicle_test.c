#include "state.h"
#include <assert.h>
int main(void) {
    cb_vehicle s={0}; cb_can_frame f={.id=0x265,.len=1,.data={0x60}};
    assert(!cb_signal_fresh(&s.turns,0,100));
    assert(cb_vehicle_decode(&s,&f,UINT32_MAX-5));
    assert(s.turns.value==3 && cb_signal_fresh(&s.turns,4,11));
    cb_signal_expire(&s.turns,5,11); assert(!s.turns.valid);
    f.id=0x285; f.data[0]=0x40;
    assert(cb_vehicle_decode(&s,&f,1)&&s.ignition.value==0x40);
    f.data[0]=0x80; assert(!cb_vehicle_decode(&s,&f,2)&&!s.ignition.valid);
    f.id=0x420; f.data[0]=130;
    assert(cb_vehicle_decode(&s,&f,3)&&s.coolant.value==90);
    f.remote=true; assert(!cb_vehicle_decode(&s,&f,4)&&s.coolant.updated==3);
    f.remote=false; f.data[0]=255; assert(!cb_vehicle_decode(&s,&f,5)&&!s.coolant.valid);
    f.len=0; assert(!cb_vehicle_decode(&s,&f,6));
    return 0;
}
