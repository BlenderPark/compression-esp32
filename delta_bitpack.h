#ifndef BITPACK_H
#define BITPACK_H

#include "delta.h"

uint8_t packOutput[2058];
int bitPos = 0;

int bitsNeeded(uint16_t value) {
  int b = 1;
  while (value > 1) {
    value = value >> 1;
    b++;
  }
  return b;
}

void writeBits(uint16_t value, int count) {
  for (int k = count - 1; k >= 0; k--) {
    int bit = (value >> k) & 1;
    int byteIndex = bitPos >> 3;
    int mask = 1 << (7 - (bitPos & 7));
    if (bit == 1) {
      packOutput[byteIndex] = packOutput[byteIndex] | mask;
    } else {
      packOutput[byteIndex] = packOutput[byteIndex] & ~mask;
    }
    bitPos++;
  }
}

int encodeDeltaBitPack() {
  deltaZigzag();
  bitPos = 0;

  for (int block = 0; block < 16; block++) {
    int start = block * 64;

    uint16_t maxValue = 0;
    for (int i = start; i < start + 64; i++) {
      if (samples[i] > maxValue) {
        maxValue = samples[i];
      }
    }

    int b = bitsNeeded(maxValue);
    writeBits(b, 5);

    for (int i = start; i < start + 64; i++) {
      writeBits(samples[i], b);
    }
  }
  return bitPos;
}

#endif