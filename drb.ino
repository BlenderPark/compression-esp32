#include "drb.h"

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
  volatile int bits = encodeDRB();
  volatile uint8_t firstByte = drbOutput[0];
}