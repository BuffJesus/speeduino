/**
 * @file test_knock_dsp.cpp
 * @brief Software knock detection signal-processing core
 */
#include <unity.h>
#include <math.h>
#include "../test_utils.h"
#include "knock_dsp.h"

static const float FS = 40000.0f;   // sample rate
static const float FC = 5560.0f;    // 4.060 in bore
static const float PI_F = 3.14159265f;

static float run_tone(float toneHz, float amplitude, int16_t bias, uint16_t samples)
{
  KnockWindow w;
  knockBiquadBandpass(w.filter, FC, 4.0f, FS);
  knockWindowBegin(w);
  for (uint16_t i = 0U; i < samples; i++)
  {
    float v = amplitude * sinf(2.0f * PI_F * toneHz * (float)i / FS);
    knockWindowSample(w, (int16_t)(bias + (int16_t)v));
  }
  return knockWindowLevel(w);
}

static void test_knock_bore_frequency(void)
{
  TEST_ASSERT_FLOAT_WITHIN(20.0f, 6662.0f, knockBoreFrequencyHz(86.0f));       // textbook 86 mm bore ~6.6 kHz
  TEST_ASSERT_FLOAT_WITHIN(20.0f, 5556.0f, knockBoreFrequencyHz(103.124f));    // 4.060 in bore
  TEST_ASSERT_EQUAL_FLOAT(0.0f, knockBoreFrequencyHz(0.0f));
}

static void test_knock_empty_window_is_zero(void)
{
  KnockWindow w;
  knockBiquadBandpass(w.filter, FC, 4.0f, FS);
  knockWindowBegin(w);
  TEST_ASSERT_EQUAL_FLOAT(0.0f, knockWindowLevel(w));
}

static void test_knock_in_band_tone_passes(void)
{
  // Amplitude 200 -> RMS 141; the window includes the filter's rise so expect somewhat less
  float level = run_tone(FC, 200.0f, 2048, 400U);
  TEST_ASSERT_TRUE(level > 110.0f);
  TEST_ASSERT_TRUE(level < 150.0f);
}

static void test_knock_low_frequency_rejected(void)
{
  TEST_ASSERT_TRUE(run_tone(500.0f, 200.0f, 2048, 400U) < 12.0f);   // valvetrain / mechanical rumble
}

static void test_knock_high_frequency_rejected(void)
{
  TEST_ASSERT_TRUE(run_tone(16000.0f, 200.0f, 2048, 400U) < 25.0f); // injector / ignition hash
}

static void test_knock_bias_voltage_ignored(void)
{
  TEST_ASSERT_TRUE(run_tone(FC, 0.0f, 2048, 200U) < 0.01f);         // pure DC bias: no step ringing
  float lowBias  = run_tone(FC, 200.0f, 500, 400U);
  float highBias = run_tone(FC, 200.0f, 3500, 400U);
  TEST_ASSERT_FLOAT_WITHIN(1.0f, lowBias, highBias);
}

static void test_knock_window_begin_clears_state(void)
{
  KnockWindow w;
  knockBiquadBandpass(w.filter, FC, 4.0f, FS);
  knockWindowBegin(w);
  for (uint16_t i = 0U; i < 100U; i++) { knockWindowSample(w, (int16_t)((i & 1U) ? 3000 : 1000)); }
  TEST_ASSERT_TRUE(knockWindowLevel(w) > 1.0f);
  knockWindowBegin(w);
  for (uint16_t i = 0U; i < 100U; i++) { knockWindowSample(w, 2048); }
  TEST_ASSERT_TRUE(knockWindowLevel(w) < 0.01f);
}

static void test_knock_detector_first_window_never_knocks(void)
{
  KnockDetector d; knockDetectorReset(d);
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, 0U, 500.0f, 3.0f, 5.0f));
}

static void test_knock_detector_spike_is_knock_and_floor_holds(void)
{
  KnockDetector d; knockDetectorReset(d);
  for (uint8_t i = 0U; i < 20U; i++) { TEST_ASSERT_FALSE(knockDetectorUpdate(d, 2U, 20.0f, 3.0f, 5.0f)); }
  TEST_ASSERT_TRUE(knockDetectorUpdate(d, 2U, 90.0f, 3.0f, 5.0f));
  TEST_ASSERT_TRUE(d.noiseFloor[2] < 21.0f);                         // one knock barely moves the floor
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, 2U, 22.0f, 3.0f, 5.0f));
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, 2U, 59.0f, 3.0f, 5.0f));  // just under 3x
}

static void test_knock_detector_follows_engine_noise(void)
{
  KnockDetector d; knockDetectorReset(d);
  (void)knockDetectorUpdate(d, 0U, 10.0f, 3.0f, 5.0f);
  // Noise rising gradually with rpm (5 % per window) must never be called knock
  float level = 10.0f;
  for (uint8_t i = 0U; i < 60U; i++) { level *= 1.05f; TEST_ASSERT_FALSE(knockDetectorUpdate(d, 0U, level, 3.0f, 5.0f)); }
  TEST_ASSERT_TRUE(d.noiseFloor[0] > 80.0f);
}

static void test_knock_detector_min_level_and_cylinders(void)
{
  KnockDetector d; knockDetectorReset(d);
  (void)knockDetectorUpdate(d, 0U, 0.5f, 3.0f, 5.0f);
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, 0U, 4.0f, 3.0f, 5.0f));   // 8x the floor but below the absolute minimum
  (void)knockDetectorUpdate(d, 1U, 50.0f, 3.0f, 5.0f);
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, 1U, 60.0f, 3.0f, 5.0f));  // cylinder 1 has its own, louder floor
  TEST_ASSERT_TRUE(knockDetectorUpdate(d, 0U, 60.0f, 3.0f, 5.0f));   // same level is knock on quiet cylinder 0
  TEST_ASSERT_FALSE(knockDetectorUpdate(d, KNOCK_DSP_MAX_CYL, 9999.0f, 3.0f, 5.0f)); // out of range: ignored
}

void test_knock_dsp(void)
{
  RUN_TEST(test_knock_bore_frequency);
  RUN_TEST(test_knock_empty_window_is_zero);
  RUN_TEST(test_knock_in_band_tone_passes);
  RUN_TEST(test_knock_low_frequency_rejected);
  RUN_TEST(test_knock_high_frequency_rejected);
  RUN_TEST(test_knock_bias_voltage_ignored);
  RUN_TEST(test_knock_window_begin_clears_state);
  RUN_TEST(test_knock_detector_first_window_never_knocks);
  RUN_TEST(test_knock_detector_spike_is_knock_and_floor_holds);
  RUN_TEST(test_knock_detector_follows_engine_noise);
  RUN_TEST(test_knock_detector_min_level_and_cylinders);
}
