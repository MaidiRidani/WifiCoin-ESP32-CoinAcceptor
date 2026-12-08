#include <Arduino.h>
#include "apiserver.h"
#include <WebServer.h>
#include <WiFi.h>
#include "config.h"
#include <gate.h>

extern WebServer server;
void handleaksesgate() {
    AKSES_GATE = true;
    digitalWrite(
    GATEPIN,
    GATE_OPEN
  );
    MODE_KOIN = true;
    TIMESTART = millis();
    String USERID = server.arg("id");
    String GATEREQ = server.arg("gate");

    Serial.println(USERID);
    Serial.println(GATEREQ);
    server.send(
        200,
        "application/json",
        "{\"success\":true,\"active\":false,\"active_user\":null,\"message\":\"Akses diterima\"}"
    );

    // server.send(
    //     200,
    //     "application/json",
    //     "{\"success\":false,\"active\":true,\"active_user\":\"USER456\",\"message\":\"Mesin sedang digunakan\"}"
    // );

    

}
void handlenonaksesgate() {
    digitalWrite(
        GATEPIN,
        GATE_CLOSED
    );
    AKSES_GATE = false;
    server.send(
        200,
        "text/plain",
        "AKSES_GATE = false"
    );
}

void setupAPI(){
    server.on(
        "/api/aksesgate",
        HTTP_GET,
        handleaksesgate
    );
    server.on(
        "/api/nonaksesgate",
        HTTP_GET,
        handlenonaksesgate
    );

}