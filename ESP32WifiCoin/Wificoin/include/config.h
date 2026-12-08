
#ifndef CONFIG_H
#define CONFIG_H
#include <Arduino.h>

extern String USERID;
extern String GATEREQ;
extern volatile bool SIGNALCHANGED;
extern volatile uint32_t LASTCHANGETIME;
extern  uint32_t WAKTUTRIGER;
extern volatile int FALLINGCOUNT;
extern volatile int RISINGCOUNT;
extern volatile int EDGECOUNT;
constexpr  int MAX_EDGES = 200;
extern int COINCOUNT;
extern uint32_t TIMELIMIT;
extern bool TOKEN;
extern bool TRIGERCHANGED;
extern int DURASI_TOKEN;
extern int GATEPIN;
extern int COINPIN;
extern bool AKSES_GATE;
extern uint32_t TIMESTART;
extern bool MODE_KOIN;
extern bool NON_AKSES_GATE;
extern bool MULAI_INTERNET;
constexpr int GATE_OPEN = HIGH;
constexpr int GATE_CLOSED = LOW;


#endif