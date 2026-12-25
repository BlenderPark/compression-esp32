#include "decoders.h"

const bool RUN_SEED_TEST = true;

const char* algNames[] = {"Raw", "Delta-RLE", "Delta-Bitpack", "DRB"};
const char* sigNames[] = {"Constant", "Event-Driven", "Random", "Periodic"};

void setup() {
  setCpuFrequencyMhz(240);
  Serial.begin(115200);
  delay(2000);
  Serial.println("algorithm,signal,trial,bits,encode_us");
}

void makeSignal(int sig, int trial) {
  if (sig == 0) generateConstant();
  if (sig == 1) generateEventDriven();
  if (sig == 2) generateRandom(trial);
  if (sig == 3) generatePeriodic();
}

void runOne(int alg, int sig, int trial, bool record) {
  makeSignal(sig, trial);
  saveOriginal();
  int bits = 0;
  unsigned long start = 0;
  unsigned long elapsed = 0;

  if (alg == 0) {
    start = micros();
    bits = encodeRaw();
    elapsed = micros() - start;
    decodeRaw();
  }
  if (alg == 1) {
    start = micros();
    bits = encodeDeltaRLE();
    elapsed = micros() - start;
    decodeDeltaRLE(bits / 8);
  }
  if (alg == 2) {
    start = micros();
    bits = encodeDeltaBitpack();
    elapsed = micros() - start;
    decodeDeltaBitpack();
  }
  if (alg == 3) {
    start = micros();
    bits = encodeDRB();
    elapsed = micros() - start;
    decodeDRB();
  }

  if (!verifyMatch()) {
    Serial.println("VERIFY FAILED");
    while (true);
  }

  if (record) {
    Serial.print(algNames[alg]);
    Serial.print(",");
    Serial.print(sigNames[sig]);
    Serial.print(",");
    Serial.print(trial);
    Serial.print(",");
    Serial.print(bits);
    Serial.print(",");
    Serial.println(elapsed);
    Serial.flush();
  }
}

void loop() {
  if (RUN_SEED_TEST) {
    generateRandom(1);
    Serial.print("trial 1: ");
    Serial.print(samples[0]);
    Serial.print(" ");
    Serial.println(samples[1]);

    generateRandom(1);
    Serial.print("trial 1 again: ");
    Serial.print(samples[0]);
    Serial.print(" ");
    Serial.println(samples[1]);

    generateRandom(2);
    Serial.print("trial 2: ");
    Serial.print(samples[0]);
    Serial.print(" ");
    Serial.println(samples[1]);

    while (true);
  }

  for (int sig = 0; sig < 4; sig++) {
    for (int alg = 0; alg < 4; alg++) {
      runOne(alg, sig, 0, false);
      for (int trial = 1; trial <= 10; trial++) {
        runOne(alg, sig, trial, true);
      }
    }
  }
  Serial.println("DONE");
  while (true);
}
