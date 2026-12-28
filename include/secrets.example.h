#ifndef SECRETS_EXAMPLE_H
#define SECRETS_EXAMPLE_H

// Template kredensial WiFi dan MQTT Broker.
// Salin file ini menjadi "include/secrets.h" lalu isi nilai sebenarnya.
// File "include/secrets.h" sudah masuk .gitignore agar tidak ter-commit ke GitHub.

// Kredensial jaringan WiFi (harus satu jaringan dengan laptop yang menjalankan Mosquitto)
#define WIFI_SSID "NAMA_WIFI_ANDA"
#define WIFI_PASSWORD "PASSWORD_WIFI_ANDA"

// Konfigurasi broker privat Mosquitto
#define MQTT_BROKER_IP "192.168.1.100"
#define MQTT_BROKER_PORT 1883

// Kredensial autentikasi MQTT (harus sesuai dengan file passwd Mosquitto)
#define MQTT_USERNAME "user1"
#define MQTT_PASSWORD "PASSWORD_MQTT_ANDA"

// Identitas unik client ESP32 pada broker MQTT
#define MQTT_CLIENT_ID "ESP32-Light-Monitor-01"

#endif
