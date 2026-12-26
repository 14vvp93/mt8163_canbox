# 0.0.1 activation sequence

CI links both default and fully enabled configurations; neither constitutes hardware qualification. The fully enabled ELF is discarded, not packaged or published.

Before a physical build, record stock backup hash and SWD recovery availability, confirm MCU geometry and isolated current-limited supply. Enable board startup first; confirm UART GET_VERSION and passive CAN. Enable IAP marker programming only after verifying marker address and flash status; enable marker erase separately after page geometry confirmation. Verify repeat IAP entry and stock loader response on the bench. Enable CAN TX and REVERSE only after independent isolated-bus and electrical validation. ILL and ACC are excluded. No vehicle deployment until sleep/current acceptance.
