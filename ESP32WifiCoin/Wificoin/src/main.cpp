#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "config.h"
#include "apiserver.h"
#include "coin.h"
#include <gate.h>

volatile bool SIGNALCHANGED = false;
volatile uint32_t LASTCHANGETIME = 0;
volatile int FALLINGCOUNT = 0;
volatile int RISINGCOUNT = 0;
volatile int EDGECOUNT = 0;
uint32_t TIMESTART = 0;
uint32_t TIMELIMIT = 60UL * 1000UL;
bool AKSES_GATE = false;
bool NON_AKSES_GATE = false;
bool MODE_KOIN = false;
bool TOKEN = false;
bool TRIGERCHANGED = false;
int GATEPIN = 22;
int COINPIN = 4;
const char* WIFI_SSID = "REDMI";
const char* WIFI_PASSWORD = "4sahabat";
IPAddress local_IP(172, 21, 128, 146);
IPAddress gateway(172, 21, 128, 1);
IPAddress subnet(255, 255, 255, 0);
WebServer server(80);

EdgeEvent EVENTS[MAX_EDGES];

void setup() {
  Serial.begin(115200);
  WiFi.config(
      local_IP,
      gateway,
      subnet
  );
  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println(
    "[WIFI] Connected!"
  );
  // server.on(
  //   "/api/coin",
  //   HTTP_GET,
  //   handleCoinAPI
  // );
  // server.begin();

  pinMode(
    COINPIN,
    INPUT_PULLUP
  );
  attachInterrupt(
      digitalPinToInterrupt(
      COINPIN
      ),
      coin_isr,
      CHANGE
  );
  Serial.println(
    "[READY] Waiting for signal..."
  );
  pinMode(GATEPIN, OUTPUT);
  digitalWrite(
    GATEPIN,
    GATE_CLOSED
  );
  setupAPI();
  server.begin();

}

void loop(){
  server.handleClient();
  Serial.println(
    "Masuk Loop."
  );
  if(SIGNALCHANGED != TRIGERCHANGED){
    // WAKTUTRIGER = millis();

  }
  if(SIGNALCHANGED == true){
    Serial.println("SIGNALCHANGED true");
    TRIGERCHANGED = true;
    signalchanged();
  }
  if(AKSES_GATE == true){
    Serial.println("AKSES_GATE true");
    aksesGate();}
  else{
    Serial.println(
      "Keluar semua"
    ); 
  }
  Serial.print("GATEPIN = ");
  Serial.println(digitalRead(GATEPIN));
  delay(500);
}
