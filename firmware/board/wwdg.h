#ifndef CB_WWDG_H
#define CB_WWDG_H
#include "clock_check.h"
#include "board.h"
#define CB_WWDG_BASE UINT32_C(0x40002c00)
enum { CB_WWDG_CONFIG=0x1feu, CB_WWDG_RELOAD=126u };
/* Isolated startup only. Never reset an already running watchdog. */
static inline bool cb_wwdg_start(const cb_mmio *io,bool qualified){
 if(!qualified||!cb_clock_stock_ready(io,CB_RCC_BASE))return false;
 cb_update(io,CB_RCC_BASE+0x1c,0x800u,0x800u);
 if(!(io->read(io->ctx,CB_RCC_BASE+0x1c)&0x800u))return false;
 if(io->read(io->ctx,CB_WWDG_BASE)&0x80u)return false;
 cb_update(io,CB_WWDG_BASE+4,0x3ffu,CB_WWDG_CONFIG);
 if((io->read(io->ctx,CB_WWDG_BASE+4)&0x3ffu)!=CB_WWDG_CONFIG)return false;
 io->write(io->ctx,CB_WWDG_BASE+8,0);
 io->write(io->ctx,CB_WWDG_BASE,0x80u|CB_WWDG_RELOAD);
 return (io->read(io->ctx,CB_WWDG_BASE)&0x80u)!=0;
}
/* Single owner; healthy is supplied by the runtime, not an ISR. */
static inline bool cb_wwdg_feed(const cb_mmio *io,bool healthy){
 if(!healthy)return false;
 if((io->read(io->ctx,CB_WWDG_BASE+4)&0x3ffu)!=CB_WWDG_CONFIG)return false;
 uint32_t ctrl=io->read(io->ctx,CB_WWDG_BASE),count=ctrl&127u;
 if(!(ctrl&0x80u)||count<65u||count>=126u)return false;
 io->write(io->ctx,CB_WWDG_BASE,0x80u|CB_WWDG_RELOAD);
 return true;
}
#endif
