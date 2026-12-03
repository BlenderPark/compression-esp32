#include "signals.h"
#include "raw.h"

void setup() {
  setCpuFrequencyMhz(240);
  delay(2000);
}

void loop() {
  generateConstant();
  generateEventDriven();
  generateRandom(1);
  generatePeriodic();
  encodeRaw();
  volatile uint16_t test = samples[1];
}
