#ifndef KNOCK_DSP_H
#define KNOCK_DSP_H
/** @file
 * Software knock detection, signal-processing core (hardware independent, host/simulator testable).
 *
 * Intended use (Teensy 4.1 / DropBear, raw knock sensor AC-coupled and biased onto a spare analog input):
 * during each cylinder's knock window the ADC is sampled at a fixed rate, every sample goes through
 * knockWindowSample(), and at the end of the window knockWindowLevel() gives the band-limited RMS level.
 * knockDetectorUpdate() compares that level with the cylinder's own running noise floor.
 * Nothing here touches pins, timers or the ADC.
 */
#include <stdint.h>

#define KNOCK_DSP_MAX_CYL 8U

/** Second order band-pass section (RBJ cookbook, 0 dB peak gain), transposed direct form II. */
struct KnockBiquad
{
  float b0, b2;      // b1 is always 0 for this band-pass
  float a1, a2;
  float z1, z2;
};

/** One knock window: filter state plus energy accumulator. */
struct KnockWindow
{
  KnockBiquad filter;
  float sumSq;
  float offset;      // first sample of the window, removed so the bias voltage does not ring the filter
  uint16_t count;
};

/** Per-cylinder running noise floor. */
struct KnockDetector
{
  float noiseFloor[KNOCK_DSP_MAX_CYL];
  bool seeded[KNOCK_DSP_MAX_CYL];
};

/** First circumferential cylinder resonance, the usual knock frequency estimate: f[kHz] = 900 / (pi * bore/2 [mm]). */
float knockBoreFrequencyHz(float boreMm);

/** Set band-pass coefficients. centreHz must be below sampleHz/2. Does not clear the filter state. */
void knockBiquadBandpass(KnockBiquad &f, float centreHz, float q, float sampleHz);

/** Start a new window (clears filter state and accumulator, keeps coefficients). */
void knockWindowBegin(KnockWindow &w);

/** Feed one raw ADC sample. */
void knockWindowSample(KnockWindow &w, int16_t adc);

/** Band-limited RMS of the window in ADC counts (0 if no samples). */
float knockWindowLevel(const KnockWindow &w);

void knockDetectorReset(KnockDetector &d);

/**
 * Compare a window level with the cylinder's noise floor.
 * @param ratio     knock when level > noiseFloor * ratio (typical 2..4)
 * @param minLevel  and level > minLevel (absolute floor, ADC counts) so a silent engine never "knocks"
 * @return true when this window counts as a knock event
 * The floor follows quiet windows quickly (1/16) and knocking windows very slowly (1/256), so sustained
 * knock cannot raise its own threshold quickly, but a real change in engine noise is still learnt.
 */
bool knockDetectorUpdate(KnockDetector &d, uint8_t cylinder, float level, float ratio, float minLevel);

#endif
