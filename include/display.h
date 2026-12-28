#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <MD_MAX72XX.h>
#include "sensor.h"

// ============================================================================
// KONFIGURASI LED MATRIX 8x8 MAX7219 (mudah diubah sesuai modul hardware)
// ============================================================================

// Tipe modul hardware LED Matrix MAX7219.
// Umumnya modul 8x8 berwarna biru/hijau menggunakan FC16_HW.
// Jika simbol tampak terbalik/terputar, coba ganti ke:
// MD_MAX72XX::GENERIC_HW, MD_MAX72XX::PAROLA_HW, atau MD_MAX72XX::ICSTATION_HW.
constexpr MD_MAX72XX::moduleType_t MATRIX_HW_TYPE = MD_MAX72XX::FC16_HW;

// Jumlah modul LED Matrix 8x8 yang terhubung secara seri.
constexpr uint8_t MATRIX_MAX_DEVICES = 1;

// Konfigurasi pin koneksi MAX7219 ke ESP32.
constexpr uint8_t MATRIX_DIN_PIN = 23;
constexpr uint8_t MATRIX_CLK_PIN = 18;
constexpr uint8_t MATRIX_CS_PIN  = 5;

// Tingkat kecerahan LED Matrix (0 = paling redup, 15 = paling terang).
constexpr uint8_t MATRIX_INTENSITY = 4;

// ============================================================================
// FUNGSI TAMPILAN
// ============================================================================

void displayInit();
void displayClear();
void displayShowSun();
void displayShowMoon();
void displayShowStatus(LightStatus status);

#endif
