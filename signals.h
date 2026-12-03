#ifndef _SIGNALS_H
#define _SIGNALS_H

uint16_t samples[1024];

void generateConstant() {
  for (int i = 0; i < 1024; i++) {
    samples[i] = 32768;
  }
}

void generateEventDriven() {
  for (int i = 0; i < 1024; i++) {
    if (i % 128 == 0) {
      samples[i] = 49152;
    } else {
      samples[i] = 32768;
    }
  }
}

void generateRandom(int trialNumber) {
  randomSeed(42 + trialNumber - 1);
  for (int i = 0; i < 1024; i++) {
    samples[i] = random(0, 65536);
  }
}

void generatePeriodic() {
  for (int i = 0; i < 1024; i++) {
    samples[i] = 32768 + (int16_t)(8192 * sin(2 * PI * i / 128.0));
  }
}

#endif