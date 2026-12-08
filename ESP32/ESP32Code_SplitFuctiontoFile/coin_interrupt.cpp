#include "coin_interrupt.h"
// ========================================
// INTERRUPT KOIN
// ========================================

void IRAM_ATTR coinISR() {

  uint32_t now =
    millis();

  int state =
    digitalRead(
      coinPin
    );

  if (
    edgeCount <
    MAX_EDGES
  ) {

    if (
      state == LOW
    ) {

      events[edgeCount].type =
        'F';

      fallingCount++;

    } else {

      events[edgeCount].type =
        'R';

      risingCount++;
    }

    events[edgeCount].time =
      now;

    edgeCount++;
  }

  lastChangeTime =
    now;

  signalChanged =
    true;
}
