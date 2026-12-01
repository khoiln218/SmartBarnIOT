#include "Control.h"

namespace control {

TempState classify(float t) {
  if (t < 28.0f) return TempState::Cold;
  if (t < 29.0f) return TempState::Cool;
  if (t <= 30.0f) return TempState::Optimal;
  if (t <= 31.0f) return TempState::Warm;
  return TempState::Hot;
}

Output outputFor(TempState state) {
  switch (state) {
    case TempState::Cold:
      return {100, 0};
    case TempState::Cool:
      return {50, 0};
    case TempState::Warm:
      return {0, 50};
    case TempState::Hot:
      return {0, 100};
    default:
      return {0, 0};
  }
}

Controller::Controller(const Settings& settings) : settings_(settings) {}

void Controller::updateTempState(const Inputs& in) {
  if (!in.tempValid) {
    tempState_ = TempState::Unknown;
    return;
  }

  const TempState raw = classify(in.temperature);
  if (tempState_ == TempState::Unknown) {
    tempState_ = raw;
  } else if (raw > tempState_) {
    // Đang nóng lên: chỉ đổi khi vượt ngưỡng thêm một khoảng trễ
    const TempState next = classify(in.temperature - settings_.tempHysteresis);
    if (next > tempState_) tempState_ = next;
  } else if (raw < tempState_) {
    const TempState next = classify(in.temperature + settings_.tempHysteresis);
    if (next < tempState_) tempState_ = next;
  }
}

void Controller::updatePollution(const Inputs& in) {
  if (!in.gasValid) {
    polluted_ = false;
  } else if (in.gas > settings_.gasOn) {
    polluted_ = true;
  } else if (in.gas < settings_.gasOff) {
    polluted_ = false;
  }
}

Output Controller::autoOutput() const {
  Output out = outputFor(tempState_);
  if (polluted_) out.fan = 100;
  return out;
}

Output Controller::update(const Inputs& inputs) {
  updateTempState(inputs);
  updatePollution(inputs);
  output_ = (mode_ == Mode::Auto) ? autoOutput() : manual_;
  return output_;
}

void Controller::setMode(Mode mode) {
  if (mode == mode_) return;
  mode_ = mode;
  if (mode_ == Mode::Manual) {
    manual_ = output_;
  } else {
    output_ = autoOutput();
  }
}

void Controller::setSwitch(Device device, uint8_t level, bool on) {
  if (mode_ != Mode::Manual) return;

  uint8_t& target = (device == Device::Heater) ? manual_.heater : manual_.fan;
  if (on) {
    target = level;  // hai cấp loại trừ nhau
  } else if (target == level) {
    target = 0;
  }
  output_ = manual_;
}

bool Controller::checkOffline(uint32_t nowMs, bool offline) {
  if (mode_ != Mode::Manual || !offline) {
    offlineTiming_ = false;
    return false;
  }
  if (!offlineTiming_) {
    offlineTiming_ = true;
    offlineSinceMs_ = nowMs;
    return false;
  }
  if (nowMs - offlineSinceMs_ < settings_.manualOfflineTimeoutMs) return false;

  offlineTiming_ = false;
  setMode(Mode::Auto);
  return true;
}

}  // namespace control
