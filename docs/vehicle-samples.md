# Known CAN sample cache

The previous telemetry implementation (firmware/arm_probe/n12_telemetry.h in the reference repository) supplies ten observed ID/DLC pairs. Cache exact-length standard data frames, track changes and expiration. Raw samples are not decoded engineering values. No reverse, illumination, door or climate bit mapping is asserted by this cache. Caller owns synchronization and periodic expiry. No CAN TX.
