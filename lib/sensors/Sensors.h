#pragma once
#include <Arduino.h>

namespace sensors {

void begin();
void update(uint32_t nowMs);

// false khi chưa đọc được lần nào, hoặc lỗi nhiều lần liên tiếp
bool temperatureValid();
float temperature();

// false trong thời gian MQ135 làm nóng
bool gasValid(uint32_t nowMs);
int gas();

// Giả lập lỗi DHT để thử nghiệm
void setDhtFault(bool fault);

}  // namespace sensors
