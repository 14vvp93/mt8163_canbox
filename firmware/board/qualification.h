#ifndef CB_QUALIFICATION_H
#define CB_QUALIFICATION_H
/* Explicit build-time gates. Default image must remain non-deployable. */
#ifndef CB_BOARD_QUALIFIED
#define CB_BOARD_QUALIFIED 0
#endif
#ifndef CB_IAP_QUALIFIED
#define CB_IAP_QUALIFIED 0
#endif
#ifndef CB_IAP_GEOMETRY_QUALIFIED
#define CB_IAP_GEOMETRY_QUALIFIED 0
#endif
#ifndef CB_CAN_TX_QUALIFIED
#define CB_CAN_TX_QUALIFIED 0
#endif
#ifndef CB_REVERSE_QUALIFIED
#define CB_REVERSE_QUALIFIED 0
#endif
#if !CB_BOARD_QUALIFIED && (CB_IAP_QUALIFIED || CB_CAN_TX_QUALIFIED || CB_REVERSE_QUALIFIED)
#error Board qualification required
#endif
#if CB_IAP_GEOMETRY_QUALIFIED && !CB_IAP_QUALIFIED
#error IAP qualification required
#endif
#endif
