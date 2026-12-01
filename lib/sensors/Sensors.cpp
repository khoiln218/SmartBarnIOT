#include "Sensors.h"

#include <DHT.h>

#include "app_config.h"

namespace sensors {
namespace {

#ifdef SIMULATION
DHT dht(config::PIN_DHT, DHT22);  // Wokwi không có DHT11
#else
DHT dht(config::PIN_DHT, DHT11);
#endif

float lastTemperature = NAN;
uint8_t failures = 0;
bool dhtFault = false;
int lastGas = 0;
uint32_t startMs = 0;
uint32_t lastDhtMs = 0;
uint32_t lastGasMs = 0;

void readDht() {
  const float value = dhtFault ? NAN : dht.readTemperature();
  if (isnan(value)) {
    if (failures < config::DHT_MAX_FAILURES) failures++;
  } else {
    failures = 0;
    lastTemperature = value;
  }
}

void readGas() {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < config::GAS_SAMPLES; i++) {
    sum += analogRead(config::PIN_GAS);
  }
  lastGas = sum / config::GAS_SAMPLES;
}

}  // namespace

void begin() {
  dht.begin();
  analogReadResolution(12);
  startMs = millis();
  lastDhtMs = startMs;
  lastGasMs = startMs;
  readGas();
}

void update(uint32_t nowMs) {
  if (nowMs - lastDhtMs >= config::DHT_INTERVAL_MS) {
    lastDhtMs = nowMs;
    readDht();
  }
  if (nowMs - lastGasMs >= config::GAS_INTERVAL_MS) {
    lastGasMs = nowMs;
    readGas();
  }
}

bool temperatureValid() {
  return !isnan(lastTemperature) && failures < config::DHT_MAX_FAILURES;
}

float temperature() { return lastTemperature; }

bool gasValid(uint32_t nowMs) {
  static bool warmedUp = false;
  if (!warmedUp && nowMs - startMs >= config::GAS_WARMUP_MS) warmedUp = true;
  return warmedUp;
}

int gas() { return lastGas; }

void setDhtFault(bool fault) { dhtFault = fault; }

}  // namespace sensors
