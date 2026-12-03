#ifndef RLE_H
#define RLE_H

#include "delta.h"

uint8_t rleOutput[3072];

int encodeDeltaRLE() {
  int rlePos = 0;
  int rleBits = 0;
  deltaZigzag();
  uint16_t currentValue = samples[0];
  uint8_t currentCount = 1;

  for (int i = 1; i < 1024; i++) {
    if (samples[i] == currentValue) {
      if (currentCount == 255) {
        rleOutput[rlePos++] = highByte(currentValue);
        rleOutput[rlePos++] = lowByte(currentValue);
        rleOutput[rlePos++] = currentCount;
        rleBits += 24;
        currentCount = 0;
      }
      currentCount++;
    } else {
      rleOutput[rlePos++] = highByte(currentValue);
      rleOutput[rlePos++] = lowByte(currentValue);
      rleOutput[rlePos++] = currentCount;
      rleBits += 24;
      currentValue = samples[i];
      currentCount = 1;
    }
  }

  rleOutput[rlePos++] = highByte(currentValue);
  rleOutput[rlePos++] = lowByte(currentValue);
  rleOutput[rlePos++] = currentCount;
  rleBits += 24;

  return rleBits;
}

#endif