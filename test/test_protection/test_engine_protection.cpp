#include <unity.h>
#include "../test_utils.h"
#include "globals.h"
#include "engineProtection.h"
#include "test_engine_protection.h"

// protectionTimerElapsed: 8-bit 100 ms counters, must survive counter roll-over
static void test_protection_timer_not_yet_elapsed(void) { TEST_ASSERT_FALSE(protectionTimerElapsed(55U, 50U, 10U)); }
static void test_protection_timer_just_elapsed(void)    { TEST_ASSERT_TRUE(protectionTimerElapsed(60U, 50U, 10U)); }
static void test_protection_timer_well_past(void)       { TEST_ASSERT_TRUE(protectionTimerElapsed(80U, 50U, 10U)); }
static void test_protection_timer_zero_delay(void)      { TEST_ASSERT_TRUE(protectionTimerElapsed(7U, 7U, 0U)); }

// Start at 250, 1.0 s delay: target is 260 which an 8-bit counter never reaches.
// 202501.7 compared uint8 now >= uint16 (start + delay) here, so oil protection never tripped.
static void test_protection_timer_wraparound_not_yet(void) { TEST_ASSERT_FALSE(protectionTimerElapsed(3U, 250U, 10U)); }
static void test_protection_timer_wraparound_elapsed(void) { TEST_ASSERT_TRUE(protectionTimerElapsed(4U, 250U, 10U)); }

void testEngineProtection(void)
{
    RUN_TEST(test_protection_timer_not_yet_elapsed);
    RUN_TEST(test_protection_timer_just_elapsed);
    RUN_TEST(test_protection_timer_well_past);
    RUN_TEST(test_protection_timer_zero_delay);
    RUN_TEST(test_protection_timer_wraparound_not_yet);
    RUN_TEST(test_protection_timer_wraparound_elapsed);
}
