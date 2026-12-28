#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

// ============================================================================
// KONFIGURASI SENSOR LDR (mudah diubah saat kalibrasi di laboratorium)
// ============================================================================

// Pin ADC input untuk sensor LDR (GPIO 34 = ADC1_CH6, aman dipakai bersama WiFi).
// Pastikan output pembagi tegangan menggunakan sumber 3.3V (maks. input ESP32: 3.3V).
constexpr uint8_t LDR_PIN = 34;

// Batas ambang (threshold) pembacaan ADC 12-bit ESP32 (rentang 0 - 4095).
// Sesuaikan nilai ini berdasarkan hasil pembacaan Serial Monitor saat uji TERANG vs GELAP.
constexpr int LIGHT_THRESHOLD = 2000;

// Arah logika sensor LDR:
// - false: nilai ADC >= LIGHT_THRESHOLD dianggap TERANG (LDR ke 3.3V, resistor tetap ke GND).
// - true : nilai ADC <= LIGHT_THRESHOLD dianggap TERANG (LDR ke GND, resistor tetap ke 3.3V / modul LDR umum).
// Diubah ke true agar: GELAP (nilai ADC tinggi) = bulan, TERANG (nilai ADC rendah) = matahari.
constexpr bool LDR_INVERT_LOGIC = true;

// Jumlah sampel rata-rata untuk menstabilkan pembacaan analog.
constexpr uint8_t LDR_SAMPLE_COUNT = 10;

// ============================================================================
// TIPE DATA & FUNGSI
// ============================================================================

enum LightStatus {
  LIGHT_DARK = 0,
  LIGHT_BRIGHT = 1
};

struct LightReading {
  int rawValue;
  LightStatus status;
};

void sensorInit();
int sensorReadRaw();
LightStatus sensorClassify(int rawValue);
LightReading sensorRead();
const char* sensorStatusToString(LightStatus status);

#endif
