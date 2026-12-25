#include <assert.h>
#include "settings.h"
#include "ignition.h"
int main(void){
 uint8_t data[CB_SETTINGS_SIZE];cb_reverse r={0};
 assert(cb_settings_encode(data,2000));
 assert(cb_settings_decode(data,&r)&&r.delay_ms==2000);
 for(unsigned i=0;i<CB_SETTINGS_SIZE;++i){
  data[i]^=1;assert(!cb_settings_decode(data,&r));data[i]^=1;
 }
 assert(!cb_settings_encode(data,11));
 cb_signal s={0};
 assert(cb_power_observe(&s,0,100)==CB_POWER_UNKNOWN);
 cb_signal_set(&s,0x40,UINT32_MAX-10);
 assert(cb_power_observe(&s,5,100)==CB_POWER_ACC);
 assert(cb_power_observe(&s,89,100)==CB_POWER_UNKNOWN);
 cb_signal_set(&s,0x60,100);
 assert(cb_power_observe(&s,100,100)==CB_POWER_IGN);
 cb_signal_set(&s,0,101);
 assert(cb_power_observe(&s,101,100)==CB_POWER_OFF);
 return 0;
}
