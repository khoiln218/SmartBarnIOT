#include <unity.h>

#include "Control.h"

using namespace control;

namespace {

const Settings SETTINGS = {0.0f, 1200, 1100, 60000};

Inputs inputs(float temperature, int gas = 700) {
  return {true, temperature, true, gas};
}

void expectOutput(Output out, uint8_t heater, uint8_t fan) {
  TEST_ASSERT_EQUAL_UINT8(heater, out.heater);
  TEST_ASSERT_EQUAL_UINT8(fan, out.fan);
}

void test_temperature_boundaries() {
  const float temps[] = {25.0f, 27.9f, 28.0f, 28.9f, 29.0f,
                         30.0f, 30.1f, 31.0f, 31.1f};
  const uint8_t heater[] = {100, 100, 50, 50, 0, 0, 0, 0, 0};
  const uint8_t fan[] = {0, 0, 0, 0, 0, 0, 50, 50, 100};

  Controller rising(SETTINGS);
  for (int i = 0; i < 9; i++) {
    expectOutput(rising.update(inputs(temps[i])), heater[i], fan[i]);
  }
  Controller falling(SETTINGS);
  for (int i = 8; i >= 0; i--) {
    expectOutput(falling.update(inputs(temps[i])), heater[i], fan[i]);
  }
}

void test_gas_overrides_fan_only() {
  Controller c(SETTINGS);
  expectOutput(c.update(inputs(25.0f, 1300)), 100, 100);
}

void test_gas_on_threshold() {
  Controller c(SETTINGS);
  expectOutput(c.update(inputs(29.5f, 900)), 0, 0);
  expectOutput(c.update(inputs(29.5f, 1200)), 0, 0);
  expectOutput(c.update(inputs(29.5f, 1201)), 0, 100);
}

void test_gas_off_threshold() {
  Controller c(SETTINGS);
  c.update(inputs(29.5f, 1300));
  expectOutput(c.update(inputs(29.5f, 1100)), 0, 100);
  expectOutput(c.update(inputs(29.5f, 1099)), 0, 0);
}

void test_fan_returns_to_temperature_level() {
  Controller c(SETTINGS);
  expectOutput(c.update(inputs(30.5f, 1300)), 0, 100);
  expectOutput(c.update(inputs(30.5f, 900)), 0, 50);
}

void test_gas_ignored_while_warming_up() {
  Controller c(SETTINGS);
  expectOutput(c.update({true, 29.5f, false, 3000}), 0, 0);
}

void test_temperature_fault_turns_heater_off() {
  Controller c(SETTINGS);
  c.update(inputs(25.0f));
  expectOutput(c.update({false, 25.0f, true, 700}), 0, 0);
  expectOutput(c.update({false, 25.0f, true, 1300}), 0, 100);
}

void test_hysteresis() {
  Controller c({0.3f, 1200, 1100, 60000});
  c.update(inputs(29.5f));
  expectOutput(c.update(inputs(30.2f)), 0, 0);
  expectOutput(c.update(inputs(30.4f)), 0, 50);
  expectOutput(c.update(inputs(29.8f)), 0, 50);
  expectOutput(c.update(inputs(29.6f)), 0, 0);
}

void test_manual_keeps_current_output() {
  Controller c(SETTINGS);
  c.update(inputs(25.0f));
  c.setMode(Mode::Manual);
  expectOutput(c.update(inputs(35.0f, 3000)), 100, 0);
}

void test_manual_switch_levels_are_exclusive() {
  Controller c(SETTINGS);
  c.update(inputs(29.5f));
  c.setMode(Mode::Manual);
  c.setSwitch(Device::Fan, 50, true);
  c.setSwitch(Device::Fan, 100, true);
  expectOutput(c.output(), 0, 100);
  c.setSwitch(Device::Fan, 50, false);  // công tắc cấp kia tắt theo
  expectOutput(c.output(), 0, 100);
  c.setSwitch(Device::Fan, 100, false);
  expectOutput(c.output(), 0, 0);
  c.setSwitch(Device::Heater, 50, true);
  expectOutput(c.output(), 50, 0);
}

void test_switches_ignored_in_auto() {
  Controller c(SETTINGS);
  c.update(inputs(29.5f));
  c.setSwitch(Device::Heater, 100, true);
  expectOutput(c.update(inputs(29.5f)), 0, 0);
}

void test_back_to_auto_applies_thresholds() {
  Controller c(SETTINGS);
  c.update(inputs(29.5f));
  c.setMode(Mode::Manual);
  c.update(inputs(32.0f));
  c.setMode(Mode::Auto);
  expectOutput(c.output(), 0, 100);
}

void test_offline_returns_to_auto_after_timeout() {
  Controller c(SETTINGS);
  c.setMode(Mode::Manual);
  TEST_ASSERT_FALSE(c.checkOffline(1000, true));
  TEST_ASSERT_FALSE(c.checkOffline(60999, true));
  TEST_ASSERT_TRUE(c.checkOffline(61000, true));
  TEST_ASSERT_TRUE(c.mode() == Mode::Auto);
}

void test_offline_timer_resets_on_reconnect() {
  Controller c(SETTINGS);
  c.setMode(Mode::Manual);
  c.checkOffline(0, true);
  c.checkOffline(30000, false);
  c.checkOffline(40000, true);
  TEST_ASSERT_FALSE(c.checkOffline(70000, true));
  TEST_ASSERT_TRUE(c.mode() == Mode::Manual);
}

}  // namespace

void setUp() {}
void tearDown() {}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_temperature_boundaries);
  RUN_TEST(test_gas_overrides_fan_only);
  RUN_TEST(test_gas_on_threshold);
  RUN_TEST(test_gas_off_threshold);
  RUN_TEST(test_fan_returns_to_temperature_level);
  RUN_TEST(test_gas_ignored_while_warming_up);
  RUN_TEST(test_temperature_fault_turns_heater_off);
  RUN_TEST(test_hysteresis);
  RUN_TEST(test_manual_keeps_current_output);
  RUN_TEST(test_manual_switch_levels_are_exclusive);
  RUN_TEST(test_switches_ignored_in_auto);
  RUN_TEST(test_back_to_auto_applies_thresholds);
  RUN_TEST(test_offline_returns_to_auto_after_timeout);
  RUN_TEST(test_offline_timer_resets_on_reconnect);
  return UNITY_END();
}
