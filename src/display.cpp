#include "display.h"

namespace {

MD_MAX72XX mx(MATRIX_HW_TYPE, MATRIX_DIN_PIN, MATRIX_CLK_PIN, MATRIX_CS_PIN, MATRIX_MAX_DEVICES);

// Pola bitmap 8x8 simbol Matahari (kondisi TERANG)
// ...##...
// .#....#.
// ..####..
// #.####.#
// #.####.#
// ..####..
// .#....#.
// ...##...
constexpr uint8_t SUN_PATTERN[8] = {
  0b00011000,
  0b01000010,
  0b00111100,
  0b10111101,
  0b10111101,
  0b00111100,
  0b01000010,
  0b00011000
};

// Pola bitmap 8x8 simbol Bulan Sabit (kondisi GELAP)
// ..####..
// .###....
// ###.....
// ###.....
// ###.....
// ###.....
// .###....
// ..####..
constexpr uint8_t MOON_PATTERN[8] = {
  0b00111100,
  0b01110000,
  0b11100000,
  0b11100000,
  0b11100000,
  0b11100000,
  0b01110000,
  0b00111100
};

bool hasDisplayedStatus = false;
LightStatus lastDisplayedStatus = LIGHT_DARK;

void drawPattern(const uint8_t pattern[8]) {
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  mx.clear();
  for (uint8_t row = 0; row < 8; row++) {
    mx.setRow(0, row, pattern[row]);
  }
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

}  // namespace

void displayInit() {
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, MATRIX_INTENSITY);
  mx.clear();
  hasDisplayedStatus = false;
}

void displayClear() {
  mx.clear();
  hasDisplayedStatus = false;
}

void displayShowSun() {
  drawPattern(SUN_PATTERN);
}

void displayShowMoon() {
  drawPattern(MOON_PATTERN);
}

void displayShowStatus(LightStatus status) {
  if (hasDisplayedStatus && status == lastDisplayedStatus) {
    return;
  }

  if (status == LIGHT_BRIGHT) {
    displayShowSun();
  } else {
    displayShowMoon();
  }

  lastDisplayedStatus = status;
  hasDisplayedStatus = true;
}
