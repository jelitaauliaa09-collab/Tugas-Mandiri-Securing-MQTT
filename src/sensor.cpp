#include "sensor.h"

void sensorInit() {
  pinMode(LDR_PIN, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(LDR_PIN, ADC_11db);
}

int sensorReadRaw() {
  long total = 0;
  for (uint8_t i = 0; i < LDR_SAMPLE_COUNT; i++) {
    total += analogRead(LDR_PIN);
    delay(2);
  }
  return static_cast<int>(total / LDR_SAMPLE_COUNT);
}

LightStatus sensorClassify(int rawValue) {
  if (LDR_INVERT_LOGIC) {
    return (rawValue <= LIGHT_THRESHOLD) ? LIGHT_BRIGHT : LIGHT_DARK;
  }
  return (rawValue >= LIGHT_THRESHOLD) ? LIGHT_BRIGHT : LIGHT_DARK;
}

LightReading sensorRead() {
  LightReading reading;
  reading.rawValue = sensorReadRaw();
  reading.status = sensorClassify(reading.rawValue);
  return reading;
}

const char* sensorStatusToString(LightStatus status) {
  return (status == LIGHT_BRIGHT) ? "TERANG" : "GELAP";
}
