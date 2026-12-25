# Steering ADC input

Selector 4 uses the recovered 12-bit thresholds from the previous working minimal firmware (firmware/minimal_trip/keys.c and docs/research/recovery/N12_ADC_KEY_STATE.md in mt8163_canbus). The new board classifier preserves all raw codes, including both idle ranges, and rejects samples above 4095.

MODE 11, PREV 12 and NEXT 13 are established by the previous trip core. Raw 14, 15 and 16 remain unmapped until physical identity is confirmed. No guessed media mapping. Unknown input cancels gestures.

Previous firmware sampled every 10 ms with 50 ms debounce. Current generic debounce remains 30 ms until the timing change is tested across consumers. No hardware ADC register writes or runtime activation in this change.
