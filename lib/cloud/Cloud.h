#pragma once
#include <Arduino.h>

#include "Control.h"

namespace cloud {

void begin(control::Controller& controller);
void update(uint32_t nowMs);

// false khi chưa điền BLYNK_AUTH_TOKEN
bool enabled();
bool connected();

// Giả lập mất mạng để thử nghiệm
void setForcedOffline(bool offline);
bool forcedOffline();

void sendSensors(bool tempValid, float temperature, bool gasValid, int gas);

// Đồng bộ chế độ, công tắc và trạng thái; chỉ gửi giá trị đã thay đổi
void publishState();

}  // namespace cloud
