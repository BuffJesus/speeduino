# cf6 branch: Speeduino for the Ford 300 / HX40 truck (DropBear v2 + AirBear)

Base: upstream release 202501.7. `upstream` remote = speeduino/speeduino; merge upstream releases, don't copy files.
Reference for ports: github.com/BuffJesus/SpeeduinoAIEdition (do not merge it wholesale).

Rules: one feature per commit, each with tests; `pio run -e teensy41` builds and
`pio test -e megaatmega2560_sim_unittest` stays green (baseline 428 at 202501.7).

## Done
- VSS: atomic snapshot, divide-by-zero guard, 500 us noise filter (+10 tests)
- CAN broadcast skipped when internal CAN is disabled

## Next (in order)
1. DropBear knock input pin mapping (AIEdition knock_digital_pin / knock_analog_pin split)
2. Test-only suites from AIEdition: engine protection, launch/flat shift, idle open-loop
3. AirBear Serial2 transport (Teensy 4.1)
4. Capability query ('K') + live-data contract the tuner app needs, aligned with upstream LOG_ENTRY_SIZE changes
5. Ford 300 base tune for the HX40G single turbo (old TwinGT28 tune is obsolete)
6. Software knock detection on the DropBear (windowed ADC + band-pass, rusEFI-style)
7. GM TAC module (2003-05 truck) electronic throttle link: capture real PCM<->TAC traffic first

## Not planned unless needed
16-bit tables, SPI-flash tune storage, Ethernet, DMA, PSRAM logging.
