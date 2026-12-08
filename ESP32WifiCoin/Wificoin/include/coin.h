#ifndef COIN_H
#define COIN_H
#include <Arduino.h>
#include "config.h"


struct EdgeEvent {
  char type;
  uint32_t time;
};
extern EdgeEvent EVENTS[MAX_EDGES];

void IRAM_ATTR coin_isr();
void signalchanged();

#endif