#include "delta_bitpack.h"

void setup() {
  setCpuFrequencyMhz(240);
  delay(2000);
}

void loop() {
  generateConstant();
  generateEventDriven();
  generateRandom(1);
  generatePeriodic();
  volatile uint16_t test = samples[1];
  volatile int bits = encodeDeltaBitPack();
  volatile uint8_t firstByte = packOutput[0];
}