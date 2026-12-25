#ifndef CB_IAP_HANDOFF_H
#define CB_IAP_HANDOFF_H
#include "../storage/flash_layout.h"
enum { CB_IAP_MARKER=0x61 };
typedef bool (*cb_iap_prepare_fn)(void *ctx);
typedef bool (*cb_iap_marker_fn)(void *ctx,uint32_t addr,uint32_t value);
typedef void (*cb_iap_reset_fn)(void *ctx);
/* Board callbacks must stop peripherals, qualify flash and verify readback.
 * Never reset after an unsuccessful marker operation. */
static inline bool cb_iap_handoff(bool requested,bool qualified,void *ctx,
 cb_iap_prepare_fn prepare,cb_iap_marker_fn marker,cb_iap_reset_fn reset){
 if(!requested||!qualified||!prepare||!marker||!reset)return false;
 if(!prepare(ctx)||!marker(ctx,CB_BOOT_META_BASE,CB_IAP_MARKER))return false;
 reset(ctx);
 return true;
}
#endif
