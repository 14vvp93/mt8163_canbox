#ifndef CB_TRIP_WIRE_H
#define CB_TRIP_WIRE_H
#include "can.h"
#include <string.h>
enum { CB_TRIP_PERIOD=212, CB_TRIP_LONG_GROUPS=10, CB_TRIP_SHORT_REPEAT=70, CB_TRIP_SHORT_RELEASE=30, CB_RADIO_PERIOD=620 };
typedef enum { CB_WIRE_IDLE, CB_WIRE_MENU, CB_WIRE_INFO, CB_WIRE_CLOCK } cb_trip_wire_mode;
static inline cb_can_frame cb_trip_wire_control(cb_trip_wire_mode mode) {
 cb_can_frame f={0};f.id=0x28f;f.len=8;f.data[0]=0x80;
 f.data[4]=mode==CB_WIRE_IDLE?0xa0:mode==CB_WIRE_MENU?0x20:mode==CB_WIRE_INFO?0x28:0x30;
 f.data[7]=mode==CB_WIRE_INFO?0x10:mode==CB_WIRE_CLOCK?8:0;
 return f;
}
static inline cb_can_frame cb_trip_wire_text(bool second,const char text[12]) {
 cb_can_frame f={0};f.id=second?0x291:0x290;f.len=8;f.data[0]=second?0x87:0xc0;
 memcpy(f.data+1,text+(second?7:0),second?5:7);return f;
}
static inline cb_can_frame cb_trip_wire_radio(void) {
 cb_can_frame f={0};f.id=0x50c;f.len=3;f.data[0]=0x11;f.data[1]=2;return f;
}
#endif
