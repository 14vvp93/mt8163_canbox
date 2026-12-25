#ifndef CB_TX_GATE_H
#define CB_TX_GATE_H
#include <stdbool.h>
/* Candidate backend remains disconnected from runtime. Fault is latched until explicit reset. */
typedef struct { bool qualified, active, fault; } cb_tx_gate;
static inline void cb_tx_fault(cb_tx_gate *g) { g->fault=true; g->active=false; }
static inline bool cb_tx_allowed(const cb_tx_gate *g) {
    return g->qualified && g->active && !g->fault;
}
#endif
