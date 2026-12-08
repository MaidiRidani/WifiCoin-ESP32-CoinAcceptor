#include <Arduino.h>
#include "config.h"
#include "coin.h"

void IRAM_ATTR coin_isr(){

  uint32_t now =
    millis();

  int state =
    digitalRead(
      COINPIN
    );

  if (
    EDGECOUNT <
    MAX_EDGES
  ) {

    if (
      state == LOW
    ) {
        EVENTS[EDGECOUNT].type =
            'F';

        FALLINGCOUNT++;

    } else {

        EVENTS[EDGECOUNT].type =
            'R';

        RISINGCOUNT++;
    }

    EVENTS[EDGECOUNT].time =
      now;

    EDGECOUNT++;
  }

  LASTCHANGETIME =
    now;

  SIGNALCHANGED =
    true;
}


void signalchanged(){
    digitalWrite(
        GATEPIN,
        GATE_CLOSED
    );
    AKSES_GATE = false;
}