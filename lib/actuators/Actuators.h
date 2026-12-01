#pragma once
#include <Arduino.h>

namespace actuators {

void begin();

// Công suất 0–100 %. Gọi liên tục trong loop().
void apply(uint8_t heaterPercent, uint8_t fanPercent, uint32_t nowMs);

}  // namespace actuators
