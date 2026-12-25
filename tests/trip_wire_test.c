#include "trip_wire.h"
#include <assert.h>
int main(void) {
 cb_can_frame f=cb_trip_wire_control(CB_WIRE_MENU);
 assert(f.id==0x28f&&f.len==8&&!memcmp(f.data,(uint8_t[]){0x80,0,0,0,0x20,0,0,0},8));
 f=cb_trip_wire_control(CB_WIRE_IDLE);assert(f.data[4]==0xa0);
 f=cb_trip_wire_control(CB_WIRE_INFO);assert(f.data[4]==0x28&&f.data[7]==0x10);
 f=cb_trip_wire_control(CB_WIRE_CLOCK);assert(f.data[4]==0x30&&f.data[7]==8);
 f=cb_trip_wire_text(false,"TripComputer");assert(f.id==0x290&&!memcmp(f.data,"\xc0TripCom",8));
 f=cb_trip_wire_text(true,"TripComputer");assert(f.id==0x291&&f.data[0]==0x87&&!memcmp(f.data+1,"puter",5)&&!f.data[6]&&!f.data[7]);
 f=cb_trip_wire_radio();assert(f.id==0x50c&&f.len==3&&f.data[0]==0x11&&f.data[1]==2&&!f.data[2]);
 return 0;
}
