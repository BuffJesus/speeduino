#include <math.h>
#include "knock_dsp.h"

static const float KNOCK_DSP_PI = 3.14159265f;

float knockBoreFrequencyHz(float boreMm)
{
  if (boreMm <= 0.0f) { return 0.0f; }
  return 900000.0f / (KNOCK_DSP_PI * 0.5f * boreMm);
}

void knockBiquadBandpass(KnockBiquad &f, float centreHz, float q, float sampleHz)
{
  const float w0 = 2.0f * KNOCK_DSP_PI * centreHz / sampleHz;
  const float alpha = sinf(w0) / (2.0f * q);
  const float a0 = 1.0f + alpha;
  f.b0 = alpha / a0;
  f.b2 = -alpha / a0;
  f.a1 = (-2.0f * cosf(w0)) / a0;
  f.a2 = (1.0f - alpha) / a0;
}

void knockWindowBegin(KnockWindow &w)
{
  w.filter.z1 = 0.0f;
  w.filter.z2 = 0.0f;
  w.sumSq = 0.0f;
  w.offset = 0.0f;
  w.count = 0U;
}

void knockWindowSample(KnockWindow &w, int16_t adc)
{
  if (w.count == 0U) { w.offset = (float)adc; }
  const float x = (float)adc - w.offset;
  KnockBiquad &f = w.filter;
  const float y = (f.b0 * x) + f.z1;
  f.z1 = f.z2 - (f.a1 * y);
  f.z2 = (f.b2 * x) - (f.a2 * y);
  w.sumSq += y * y;
  if (w.count < UINT16_MAX) { w.count++; }
}

float knockWindowLevel(const KnockWindow &w)
{
  if (w.count == 0U) { return 0.0f; }
  return sqrtf(w.sumSq / (float)w.count);
}

void knockDetectorReset(KnockDetector &d)
{
  for (uint8_t i = 0U; i < KNOCK_DSP_MAX_CYL; i++) { d.noiseFloor[i] = 0.0f; d.seeded[i] = false; }
}

bool knockDetectorUpdate(KnockDetector &d, uint8_t cylinder, float level, float ratio, float minLevel)
{
  if (cylinder >= KNOCK_DSP_MAX_CYL) { return false; }
  if (!d.seeded[cylinder])
  {
    d.noiseFloor[cylinder] = level;
    d.seeded[cylinder] = true;
    return false; // Never call knock on the first window: there is nothing to compare it with yet
  }
  const bool knock = (level > (d.noiseFloor[cylinder] * ratio)) && (level > minLevel);
  const float rate = knock ? (1.0f / 256.0f) : (1.0f / 16.0f);
  d.noiseFloor[cylinder] += (level - d.noiseFloor[cylinder]) * rate;
  return knock;
}
