#include <Arduino.h>
#include <math.h>
uint16_t samples[1024];
uint16_t original[1024];
uint16_t reconstructed[1024];

void setup() {
  setCpuFrequencyMhz(240);
  Serial.begin(115200);
  delay(2000);
}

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

void saveOriginal() {
  for (int i = 0; i < 1024; i++) {
    original[i] = samples[i];
  }
}

bool verifyMatch() {
  for (int i = 0; i < 1024; i++) {
    if (reconstructed[i] != original[i]) {
      return false;
    }
  }
  return true;
}

void loop() {
  generateConstant();
  generateEventDriven();
  generateRandom(1);
  generatePeriodic();
  saveOriginal();
  for (int i = 0; i < 1024; i++) {
    reconstructed[i] = samples[i];
  }
  Serial.println(verifyMatch() ? "Baseline PASS" : "Baseline FAIL");
  while(true);
}