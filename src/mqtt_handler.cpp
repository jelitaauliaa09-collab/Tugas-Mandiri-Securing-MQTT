#include "mqtt_handler.h"

#include <WiFi.h>
#include <PubSubClient.h>
#include "secrets.h"

namespace {

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

unsigned long lastMqttReconnectAttempt = 0;
unsigned long lastWifiReconnectAttempt = 0;

const char* mqttStateDescription(int state) {
  switch (state) {
    case -4: return "Connection timeout";
    case -3: return "Connection lost";
    case -2: return "Connect failed (cek IP broker, port 1883, atau firewall)";
    case -1: return "Disconnected";
    case 0:  return "Connected";
    case 1:  return "Bad protocol";
    case 2:  return "Bad client ID";
    case 3:  return "Broker unavailable";
    case 4:  return "Bad credentials (username atau password salah)";
    case 5:  return "Not authorized (autentikasi ditolak oleh broker)";
    default: return "Unknown error";
  }
}

void connectWiFiInitial() {
  Serial.printf("[WiFi] Menghubungkan ke SSID: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt) < WIFI_CONNECT_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("[WiFi] Terhubung. IP ESP32: %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("[WiFi] Belum terhubung (timeout). Percobaan ulang akan dilakukan otomatis.");
    lastWifiReconnectAttempt = millis();
  }
}

void attemptMqttConnect() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  Serial.printf("[MQTT] Menghubungkan ke %s:%u sebagai '%s'...\n",
                MQTT_BROKER_IP, MQTT_BROKER_PORT, MQTT_USERNAME);

  // Autentikasi wajib menggunakan username dan password dari include/secrets.h
  if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
    Serial.println("[MQTT] Terhubung dengan autentikasi berhasil.");
  } else {
    const int rc = mqttClient.state();
    Serial.printf("[MQTT] Gagal terhubung (rc=%d): %s\n", rc, mqttStateDescription(rc));
  }
}

}  // namespace

void mqttInit() {
  connectWiFiInitial();
  mqttClient.setServer(MQTT_BROKER_IP, MQTT_BROKER_PORT);
  mqttClient.setKeepAlive(30);
}

bool mqttIsConnected() {
  return (WiFi.status() == WL_CONNECTED) && mqttClient.connected();
}

void mqttLoop() {
  const unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    if ((now - lastWifiReconnectAttempt) >= WIFI_RECONNECT_INTERVAL_MS) {
      lastWifiReconnectAttempt = now;
      Serial.println("[WiFi] Koneksi terputus, mencoba menghubungkan ulang...");
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    return;
  }

  if (!mqttClient.connected()) {
    if ((now - lastMqttReconnectAttempt) >= MQTT_RECONNECT_INTERVAL_MS) {
      lastMqttReconnectAttempt = now;
      attemptMqttConnect();
    }
    return;
  }

  mqttClient.loop();
}

bool mqttPublishLightData(const LightReading& reading) {
  if (!mqttIsConnected()) {
    Serial.println("[MQTT] Lewati publish: belum terhubung ke broker.");
    return false;
  }

  char payload[64];
  const char* statusText = sensorStatusToString(reading.status);
  snprintf(payload, sizeof(payload),
           "{\"nilai_cahaya\":%d,\"status\":\"%s\"}",
           reading.rawValue, statusText);

  const bool published = mqttClient.publish(MQTT_TOPIC_DATA, payload);
  if (published) {
    Serial.printf("[MQTT] Publish [%s]: %s\n", MQTT_TOPIC_DATA, payload);
  } else {
    Serial.printf("[MQTT] Gagal publish ke [%s]\n", MQTT_TOPIC_DATA);
  }

  return published;
}
