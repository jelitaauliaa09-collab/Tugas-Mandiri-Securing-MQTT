#include <Arduino.h>
#include "sensor.h"
#include "display.h"
#include "mqtt_handler.h"

static unsigned long lastPublishTime = 0;

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("============================================================");
  Serial.println(" Sistem Deteksi Intensitas Cahaya ESP32 - Secure MQTT");
  Serial.println(" Politeknik Negeri Batam - Praktikum Mandiri Pilihan 1 (IoT)");
  Serial.println("============================================================");

  sensorInit();
  Serial.printf("[SENSOR] LDR siap pada GPIO %u (threshold: %d, invert: %s)\n",
                LDR_PIN, LIGHT_THRESHOLD, LDR_INVERT_LOGIC ? "true" : "false");

  displayInit();
  Serial.printf("[DISPLAY] MAX7219 siap (DIN=%u, CLK=%u, CS=%u)\n",
                MATRIX_DIN_PIN, MATRIX_CLK_PIN, MATRIX_CS_PIN);

  mqttInit();
}

void loop() {
  mqttLoop();

  const unsigned long now = millis();
  if ((now - lastPublishTime) >= MQTT_PUBLISH_INTERVAL_MS) {
    lastPublishTime = now;

    const LightReading reading = sensorRead();
    const char* statusText = sensorStatusToString(reading.status);

    Serial.printf("[SENSOR] Nilai LDR: %d | Status: %s\n", reading.rawValue, statusText);

    displayShowStatus(reading.status);
    mqttPublishLightData(reading);
  }
}
