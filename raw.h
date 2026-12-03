#ifndef RAW_H
#define RAW_H

uint16_t rawOutput[1024];
void encodeRaw() {
  for (int i = 0; i < 1024; i++) {
    rawOutput[i] = samples[i];
  }
  int rawBits = 1024 * 16;
}

#endif