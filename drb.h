#ifndef DRB_H
#define DRB_H

#include "delta.h"

uint8_t drbOutput[2300];
int drbBitPos = 0;

int drbBitsNeeded(uint16_t value) {
  int b = 1;
  while (value > 1) {
    value = value >> 1;
    b++;
  }
  return b;
}

void drbWriteBits(uint16_t value, int count) {
  for (int k = count - 1; k >= 0; k--) {
    int bit = (value >> k) & 1;
    int byteIndex = drbBitPos >> 3;
    int mask = 1 << (7 - (drbBitPos & 7));
    if (bit == 1) {
      drbOutput[byteIndex] = drbOutput[byteIndex] | mask;
    } else {
      drbOutput[byteIndex] = drbOutput[byteIndex] & ~mask;
    }
    drbBitPos++;
  }
}

int runLengthAt(int i) {
  int count = 1;
  while (i + count < 1024 && samples[i + count] == samples[i] && count < 255) {
    count++;
  }
  return count;
}

int encodeDRB() {
  deltaZigzag();
  drbBitPos = 0;
  int i = 0;
  while (i < 1024) {
    int run = runLengthAt(i);
    if (run >= 2) {
      drbWriteBits(1, 1);
      drbWriteBits(samples[i], 16);
      drbWriteBits(run, 8);
      i = i + run;
    } else {
      int end = i;
      uint16_t maxValue = 0;
      while (end < 1024 && end - i < 64 && runLengthAt(end) == 1) {
        if (samples[end] > maxValue) {
          maxValue = samples[end];
        }
        end++;
      }
      int n = end - i;
      int b = drbBitsNeeded(maxValue);
      drbWriteBits(0, 1);
      drbWriteBits(n - 1, 6);
      drbWriteBits(b, 5);
      for (int k = i; k < end; k++) {
        drbWriteBits(samples[k], b);
      }
      i = end;
    }
  }
  return drbBitPos;
}

#endif