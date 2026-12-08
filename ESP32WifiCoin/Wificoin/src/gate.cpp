#include <Arduino.h>
#include "gate.h"
#include "config.h"
#include "coin.h"

void aksesGate(){
    if (!(millis()-TIMESTART>=TIMELIMIT))
    {   Serial.println(TIMESTART);
        Serial.println(millis()-TIMESTART);
        Serial.println("waktu habis");
    }
    else{
        AKSES_GATE = false;
        digitalWrite(
            GATEPIN,
            GATE_CLOSED
        );
        Serial.println("tidak masuk if aksesgate");
    }
    
}