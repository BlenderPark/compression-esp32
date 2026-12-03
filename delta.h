#ifndef DELTA_H
#define DELTA_H

#include "signals.h"

uint16_t transformed[1024];

void deltaZigzag() {
  transformed[0] = samples[0];

  for (int i = 1; i < 1024; i++) {
    int16_t error = (int16_t)samples[i] - (int16_t)samples[i - 1];
    transformed[i] = (uint16_t)((error << 1) ^ (error >> 15));
  }

  for (int i = 0; i < 1024; i++) {
    samples[i] = transformed[i];
  }
}

#endif