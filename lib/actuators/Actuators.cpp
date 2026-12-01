#include "Actuators.h"

#include "app_config.h"

namespace actuators {
namespace {

uint8_t lastFanPercent = 0;
bool kicking = false;
uint32_t kickStartMs = 0;

uint32_t toDuty(uint8_t percent) {
  const uint32_t maxDuty = (1u << config::PWM_RESOLUTION_BITS) - 1;
  return (percent * maxDuty + 50) / 100;
}

void attach(uint8_t pin, uint8_t channel, uint32_t frequency) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttachChannel(pin, frequency, config::PWM_RESOLUTION_BITS, channel);
#else
  ledcSetup(channel, frequency, config::PWM_RESOLUTION_BITS);
  ledcAttachPin(pin, channel);
#endif
}

void write(uint8_t pin, uint8_t channel, uint8_t percent) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  (void)channel;
  ledcWrite(pin, toDuty(percent));
#else
  (void)pin;
  ledcWrite(channel, toDuty(percent));
#endif
}

}  // namespace

void begin() {
  attach(config::PIN_HEATER, config::HEATER_CHANNEL, config::HEATER_PWM_HZ);
  attach(config::PIN_FAN, config::FAN_CHANNEL, config::FAN_PWM_HZ);
  write(config::PIN_HEATER, config::HEATER_CHANNEL, 0);
  write(config::PIN_FAN, config::FAN_CHANNEL, 0);
}

void apply(uint8_t heaterPercent, uint8_t fanPercent, uint32_t nowMs) {
  write(config::PIN_HEATER, config::HEATER_CHANNEL, heaterPercent);

  // Quạt đang đứng yên cần chạy 100% một lúc rồi mới hạ xuống
  if (lastFanPercent == 0 && fanPercent > 0 && fanPercent < 100) {
    kicking = true;
    kickStartMs = nowMs;
  }
  if (fanPercent == 0 || nowMs - kickStartMs >= config::FAN_KICKSTART_MS) {
    kicking = false;
  }
  lastFanPercent = fanPercent;

  write(config::PIN_FAN, config::FAN_CHANNEL, kicking ? 100 : fanPercent);
}

}  // namespace actuators
