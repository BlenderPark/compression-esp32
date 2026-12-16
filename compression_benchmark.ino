#include "decoders.h"

const char* algNames[] = {"Raw", "Delta-RLE", "Delta-Bitpack", "DRB"};
const char* sigNames[] = {"Constant", "Event-Driven", "Random", "Periodic"};

void setup() {
  setCpuFrequencyMhz(240);
  Serial.begin(115200);
  delay(2000);
}

void makeSignal(int sig, int trial) {
  if (sig == 0) generateConstant();
  if (sig == 1) generateEventDriven();
  if (sig == 2) generateRandom(trial);
  if (sig == 3) generatePeriodic();
}

void runOne(int alg, int sig, int trial) {
  makeSignal(sig, trial);
  saveOriginal();
  int bits = 0;
  if (alg == 0) {
    bits = encodeRaw();
    decodeRaw();
  }
  if (alg == 1) {
    bits = encodeDeltaRLE();
    decodeDeltaRLE(bits / 8);
  }
  if (alg == 2) {
    bits = encodeDeltaBitpack();
    decodeDeltaBitpack();
  }
  if (alg == 3) {
    bits = encodeDRB();
    decodeDRB();
  }
  Serial.print(algNames[alg]);
  Serial.print(",");
  Serial.print(sigNames[sig]);
  Serial.print(",");
  Serial.print(bits);
  Serial.println(verifyMatch() ? ",PASS" : ",FAIL");
}

void loop() {
  for (int sig = 0; sig < 4; sig++) {
    for (int alg = 0; alg < 4; alg++) {
      runOne(alg, sig, 1);
    }
  }
  while(true);
}
