# CAN receive baseline

Candidate N32 bxCAN-compatible register layout, FIFO0 receive only. Decode standard and extended identifiers, RTR and DLC, reject DLC > 8, clear unused payload, release FIFO exactly once. Bus-off status reader and independent default-deny TX gate. No TX backend, controller initialization, physical filter programming or automatic recovery. Mock tests do not establish hardware semantics. Controller silent mode must be verified before any vehicle connection.
