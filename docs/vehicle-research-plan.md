# Offline vehicle research

Pinned archive 14vvp93/mt8163_canbus@d3259d47ec9b751276d6289e1ab2ff789207048e. Audit owner captures for per-ID/DLC coverage, varying bit masks and candidate distance/fuel counter deltas. This is distinct from previous display/startup correlation. Sequence gaps and direction are not accounted for by this census; do not calibrate from adjacent rows alone. No vehicle operations.

Static climate evidence supports B0 bits 6/4/2 and airflow code ((B2&5)<<4)|((B3>>4)&8), codes 10,18,08,48,40 hex. Physical names remain candidates. Alternate body 43E mapping: B4 bits 4,5,2,3 map to status bits 7,6,5,4; B4 bit0 OR B5 bit7 maps bit3; B4 bit1 maps bit2. Keep independent sources. No final hardware filter until display feedback 401 and wake dependencies are resolved.
