#pragma once
#include <Arduino.h>

namespace display {

struct View {
  bool tempValid;
  float temperature;
  bool gasValid;
  int gas;
  bool manual;
  bool polluted;
  uint8_t heater;
  uint8_t fan;
};

void begin();
void show(const View& view);

}  // namespace display
