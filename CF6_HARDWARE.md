# CF6 truck: planned engine hardware and the tune settings it implies

Status 2026-12-11: plan from the owner, nothing bought/fixed unless marked. Ford 300 (4.9 L I6, firing order
1-5-3-6-2-4), CF6 cast head, HX40G turbo, 8-10 psi to start. ECU = DropBear V2 (Teensy 4.1) + AirBear.

| Item | Plan | Tune setting / consequence | Open |
|---|---|---|---|
| Crank trigger | 36-1 wheel | Trigger pattern "Missing Tooth", 36 teeth, 1 missing, crank speed | wheel diameter, tooth size, trigger angle (measure with timing light) |
| Crank sensor | from a Vortec-era Chevy 350 (3-wire Hall expected) | Hall input, pull-up on the board, trigger edge to be found on the bench | confirm it resolves the 36-1 teeth (made for a coarse 4x reluctor): spin test before the bracket is final |
| Cam trigger | one ferrous screw in the cam gear, sensor through the timing cover | Secondary trigger "Single tooth cam" -> full sequential | sensor type; screw must stand proud of / be the only ferrous target on the gear; must not fall in the crank gap |
| Coils | GM D581 (LS truck, built-in igniter), one per cylinder | 6 ignition channels, sequential spark, output "Going Low" (NOT inverted for smart coils - check before powering), dwell ~3-4.5 ms to be confirmed from a D581 dwell table | dwell table source |
| Injectors | not chosen (14 mm O-ring bosses in the manifold) | 6 channels sequential; size from power target (roughly 60-80 lb/h class for ~450 hp on gasoline at 6 inj) | size, impedance (high-Z only), dead times |
| MAP | DropBear MAP card v0.3 = NXP MPXH6250A (20-250 kPa abs) | MAP calibration "MPXH6250A"; ceiling ~21 psi boost | fine to 10 psi and to ~20 psi; no headroom above that |
| Wideband | 14point7 Spartan 3 v2 | O2 type wideband, linear 0 V = lambda 0.68 (AFR 10), 5 V = lambda 1.36 (AFR 20) (default scaling) | confirm against the unit's own manual; heater ground at the ECU ground point |
| Idle valve | GM IAC in the 92 mm LS-style throttle body, 4 wire | 4-wire GM IAC = bipolar STEPPER, not PWM: idle "Stepper", needs the DRV8825 stepper driver module fitted on the DropBear (outputs Stepper-A2/B2 etc.) | step time / home steps for this valve |
| Throttle | cable, progressive cam; TPS on the body | TPS calibration closed/WOT | electronic throttle parked (see roadmap) |
| CLT / IAT | GM 5.3 sensors | Calibrate thermistor tables with the "GM" presets, 2490 ohm bias | - |
| Knock sensor | Bosch-type flat-response (donut) sensor | Stock firmware needs a conditioned signal: digital pulse or 0-5 V level from an external knock module on pin 34/35 or A16 (now selectable). Raw sensor straight to the ECU does NOT work | conditioning circuit or module; software knock (roadmap 5) |
| AirBear | wireless bridge on Serial2 | "Enable secondary serial" On, protocol "Tuner Studio" | - |
| Transmission | M5OD-R2, clutch switch | launch / flat shift input optional | gearing, tire size (also for VSS pulses/km) |
