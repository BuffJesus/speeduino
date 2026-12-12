/**
 * @file test_knock_pin.cpp
 * @brief knock_pin INI index -> analog pin translation (analog knock mode)
 */
#include <unity.h>
#include "../test_utils.h"
#include "globals.h"
#include "sensors.h"

extern uint8_t knockAnalogPinFromIndex(uint8_t knockPinIndex);

static void test_knock_index_47_is_A0(void)  { TEST_ASSERT_EQUAL_UINT8(A0,  knockAnalogPinFromIndex(47U)); }
static void test_knock_index_62_is_A15(void) { TEST_ASSERT_EQUAL_UINT8(A15, knockAnalogPinFromIndex(62U)); }
static void test_knock_digital_index_falls_back(void) { TEST_ASSERT_EQUAL_UINT8(A15, knockAnalogPinFromIndex(20U)); }
static void test_knock_index_zero_falls_back(void)    { TEST_ASSERT_EQUAL_UINT8(A15, knockAnalogPinFromIndex(0U)); }

static void test_knock_index_63_A16_only_where_supported(void)
{
#if BOARD_MAX_ADC_PINS >= 16
  TEST_ASSERT_EQUAL_UINT8(A16, knockAnalogPinFromIndex(63U));   // DropBear V2 Spare Analog 1
#else
  TEST_ASSERT_EQUAL_UINT8(A15, knockAnalogPinFromIndex(63U));   // no A16 on this board: never a digital pin
#endif
}

void test_knock_pin(void)
{
  RUN_TEST(test_knock_index_47_is_A0);
  RUN_TEST(test_knock_index_62_is_A15);
  RUN_TEST(test_knock_digital_index_falls_back);
  RUN_TEST(test_knock_index_zero_falls_back);
  RUN_TEST(test_knock_index_63_A16_only_where_supported);
}
