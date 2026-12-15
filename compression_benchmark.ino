#ifndef DECODERS_H
#define DECODERS_H

#include "raw.h"
#include "delta_rle.h"
#include "delta_bitpack.h"
#include "drb.h"

uint16_t original[1024];
uint16_t reconstructed[1024];
int readPos = 0;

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

void decodeRaw() {
  for (int i = 0; i < 1024; i++) {
    reconstructed[i] = rawOutput[i];
  }
}

void decodeDeltaRLE(int bytes) {
  uint16_t deltas[1024];
  int deltaPos = 0;
  for (int i = 0; i < bytes; i += 3) {
    uint16_t value = ((uint16_t)rleOutput[i] << 8) | rleOutput[i + 1];
    uint8_t count = rleOutput[i + 2];
    for (int j = 0; j < count; j++) {
      deltas[deltaPos++] = value;
    }
  }
  int16_t signedDeltas[1024];
  for (int i = 0; i < 1024; i++) {
    uint16_t z = deltas[i];
    signedDeltas[i] = (int16_t)((z >> 1) ^ -(z & 1));
  }
  reconstructed[0] = deltas[0];
  for (int i = 1; i < 1024; i++) {
    reconstructed[i] = (uint16_t)((int16_t)reconstructed[i - 1] + signedDeltas[i]);
  }
}

uint16_t readBits(int count) {
  uint16_t value = 0;
  for (int k = 0; k < count; k++) {
    int shift = 7 - (readPos & 7);
    int bit = (packOutput[readPos >> 3] >> shift) & 1;
    value = (value << 1) | bit;
    readPos++;
  }
  return value;
}

void decodeDeltaBitpack() {
  uint16_t deltas[1024];
  readPos = 0;
  for (int block = 0; block < 16; block++) {
    int b = readBits(5);
    for (int i = 0; i < 64; i++) {
      deltas[block * 64 + i] = readBits(b);
    }
  }
  reconstructed[0] = deltas[0];
  for (int i = 1; i < 1024; i++) {
    int16_t signedDelta = (int16_t)((deltas[i] >> 1) ^ -(deltas[i] & 1));
    reconstructed[i] = (uint16_t)((int16_t)reconstructed[i - 1] + signedDelta);
  }
}

int drbReadPos = 0;

uint16_t drbReadBits(int count) {
  uint16_t value = 0;
  for (int k = 0; k < count; k++) {
    int shift = 7 - (drbReadPos & 7);
    int bit = (drbOutput[drbReadPos >> 3] >> shift) & 1;
    value = (value << 1) | bit;
    drbReadPos++;
  }
  return value;
}

void decodeDRB() {
  uint16_t deltas[1024];
  drbReadPos = 0;
  int pos = 0;
  while (pos < 1024) {
    int tag = drbReadBits(1);
    if (tag == 1) {
      uint16_t value = drbReadBits(16);
      int count = drbReadBits(8);
      for (int j = 0; j < count; j++) {
        deltas[pos++] = value;
      }
    } else {
      int n = drbReadBits(6) + 1;
      int b = drbReadBits(5);
      for (int j = 0; j < n; j++) {
        deltas[pos++] = drbReadBits(b);
      }
    }
  }
  reconstructed[0] = deltas[0];
  for (int i = 1; i < 1024; i++) {
    int16_t signedDelta = (int16_t)((deltas[i] >> 1) ^ -(deltas[i] & 1));
    reconstructed[i] = (uint16_t)((int16_t)reconstructed[i - 1] + signedDelta);
  }
}

#endif
