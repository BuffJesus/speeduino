# cf6 branch: Speeduino for the Ford 300 / HX40 truck (DropBear v2 + AirBear)

Base: upstream release 202501.7. `upstream` remote = speeduino/speeduino; merge upstream releases, don't copy files.
Reference for ports: github.com/BuffJesus/SpeeduinoAIEdition (do not merge it wholesale).

Rules: one feature per commit, each with tests; `pio run -e teensy41` builds and
`pio test -e megaatmega2560_sim_unittest` stays green (baseline 428 at 202501.7).

## Done
- VSS: atomic snapshot, divide-by-zero guard, 500 us noise filter (+10 tests)
- CAN broadcast skipped when internal CAN is disabled
- DropBear V2 knock input: 34/35/A16 selectable, checked analog translation (+5 tests)
- Flat shift status bit reported (+6 launch/flat shift tests)
- Oil pressure protection timer roll-over fix (+6 tests)
- Boost cut indicator bits restored; engine protection (+15) and idle open-loop (+10) tests. Sim suite: 491

## Next (in order)
2. AirBear link: NO firmware change needed. Stock already runs the TunerStudio protocol on Serial2 (Teensy 4.1,
   115200) when "Enable secondary serial" = On and "Second Serial protocol" = Tuner Studio. Note: once a tuner
   connects over USB ('S' command), TS on the secondary port is blocked until the next power cycle.
   -> put both settings in the base tune.
3. Tuner contract: NO firmware change needed. Bearly Running (D:\Code\SpeedyTuner) reads page sizes and
   ochBlockSize from the firmware's own INI. The 148-byte / 'K' capability contract belonged to the older
   Python tuner and is not ported. Keep reference/speeduino.ini in step with any firmware change.
4. Ford 300 base tune for the HX40G single turbo (old TwinGT28 tune is obsolete)
5. Software knock detection on the DropBear.
   DONE: DSP core (speeduino/knock_dsp.*, +11 tests), not wired in.
   Board facts (DropBear V2 kicad_pcb): Spare Analog 1/2 (connector C2/C3 -> A16/A17) = 180k/348k divider ->
   LMV324 unity buffer -> SP720 clamp -> ADC, NO filter capacitor, so a 5-6 kHz knock signal gets through.
   Input is 0-5 V only: the sensor needs AC coupling + mid-rail bias outside the ECU (about 100 nF in series,
   2 x 47k to 5 V ref and sensor ground), values to be confirmed on the bench.
   Knock frequency for the 4.060 in bore: ~5.6 kHz.
   TODO (needs the board on the bench): timer-driven ADC sampling of A16 during the knock window (>= 30 kHz),
   new knock mode that raises the same knock event as the digital-pulse mode, INI fields (frequency, ratio,
   minimum level), log channel for the per-cylinder level.
6. Electronic throttle: PARKED (user 12-11): cable throttle until a donor-truck pedal + TAC are in hand.
   Research 12-11: the PCM<->TAC UART link has NO public decode (baud/framing/messages unknown;
   truck PCM C1 pins 14/15, circuits 1061/774) -> emulating the PCM needs a logic-analyser capture from a running truck.
   Alternative that needs no decode: drive the 2003-07 8-pin throttle body directly (H-bridge + TP1/TP2, pedal sensors),
   i.e. ETB control inside the firmware. Can be written and simulator-tested now: PID position loop, pedal/TP
   plausibility, failsafe (spring return to rest), all behind a build flag. Needs an external H-bridge on the DropBear.

## Not planned unless needed
16-bit tables, SPI-flash tune storage, Ethernet, DMA, PSRAM logging.
