#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>
#include "sensor.h"

// ============================================================================
// KONFIGURASI KOMUNIKASI MQTT (mudah disesuaikan)
// ============================================================================

// Topic pengiriman payload JSON sensor cahaya.
// Sesuai wildcard pengujian modul: sensor/cahaya/#
constexpr const char* MQTT_TOPIC_DATA = "sensor/cahaya/data";

// Interval pengiriman data sensor ke broker (dalam milidetik).
constexpr unsigned long MQTT_PUBLISH_INTERVAL_MS = 2000;

// Interval percobaan koneksi ulang ke broker MQTT & WiFi (dalam milidetik).
constexpr unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000;
constexpr unsigned long WIFI_RECONNECT_INTERVAL_MS = 10000;

// Batas waktu tunggu koneksi awal WiFi saat perangkat menyala (dalam milidetik).
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 15000;

// ============================================================================
// FUNGSI KOMUNIKASI MQTT
// ============================================================================

void mqttInit();
bool mqttIsConnected();
void mqttLoop();
bool mqttPublishLightData(const LightReading& reading);

#endif
