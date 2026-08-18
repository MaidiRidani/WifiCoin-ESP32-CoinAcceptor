#include <WiFi.h>
#include <WebServer.h>
#include <esp_system.h>

// ===============================
// DEBUG MODE
// ===============================
#define LED_PIN 22
#define DEBUG_MODE true

#if DEBUG_MODE

  #define DEBUG_PRINT(x)   Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)

#else

  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)

#endif

const char* WIFI_SSID = "REDMI";
const char* WIFI_PASSWORD = "4sahabat";

WebServer server(80);

const int MAX_PENDING_COINS = 10;

int pendingCoins[MAX_PENDING_COINS];
volatile int pendingCoinCount = 0;


const byte coinPin = 4;

// Jika tidak ada perubahan selama waktu ini,
// dianggap satu rangkaian pulsa sudah selesai.
const uint32_t NO_CHANGE_TIMEOUT_MS = 300;

// Maksimum edge yang dicatat dalam satu transaksi
const int MAX_EDGES = 200;

// ===============================
// DATA EDGE
// ===============================

struct EdgeEvent {
  char type;              // 'F' = Falling, 'R' = Rising
  uint32_t time;          // waktu sejak transaksi dimulai
};

EdgeEvent events[MAX_EDGES];

volatile int edgeCount = 0;
volatile int fallingCount = 0;
volatile int risingCount = 0;

volatile uint32_t lastChangeTime = 0;
volatile bool signalChanged = false;

// ===============================
// Fungsi untuk memasukkan koin ke antrean
// ===============================

void queueCoin(int value) {

  noInterrupts();

  if (pendingCoinCount < MAX_PENDING_COINS) {

    pendingCoins[pendingCoinCount] = value;
    pendingCoinCount++;

  }

  interrupts();

  DEBUG_PRINT("[QUEUE] Coin queued: Rp");
  DEBUG_PRINT(value);
  DEBUG_PRINT(" | Pending: ");
  DEBUG_PRINTLN(pendingCoinCount);
}

// ===============================
// fungsi untuk mengambil koin dari antrean
// ===============================
int getNextCoin() {

  noInterrupts();

  if (pendingCoinCount <= 0) {

    interrupts();

    return 0;
  }

  int value = pendingCoins[0];

  for (int i = 1; i < pendingCoinCount; i++) {
    pendingCoins[i - 1] = pendingCoins[i];
  }

  pendingCoinCount--;

  interrupts();

  return value;
}

void debugPrint(const String& message) {

  if (DEBUG_MODE) {
    DEBUG_PRINT(message);
  }
}

void debugPrintln(const String& message) {

  if (DEBUG_MODE) {
    DEBUG_PRINTLN(message);
  }
}

// ===============================
// FUNGSI TAMPILKAN RUPIAH
// ===============================

void printRupiah(int value) {

  DEBUG_PRINT("Rp ");

  if (value >= 1000) {

    DEBUG_PRINT(value / 1000);
    DEBUG_PRINT(".");

    int remainder = value % 1000;

    if (remainder < 100) {
      DEBUG_PRINT("0");
    }

    if (remainder < 10) {
      DEBUG_PRINT("0");
    }

    DEBUG_PRINTLN(remainder);

  }
  else {

    DEBUG_PRINT(value);
  }
}

// ===============================
// FUNGSI PROSES BEBERAPA KOIN
// ===============================

void processCoins(int totalFalling) {

  int remaining = totalFalling;

  DEBUG_PRINTLN();
  DEBUG_PRINTLN("========== COIN DETECTED ==========");
  digitalWrite(LED_PIN, LOW);
  while (remaining >= 10) {

    DEBUG_PRINT("Anda baru saja memasukkan ");
    printRupiah(1000);

    queueCoin(1000);

    remaining -= 10;
  }

  while (remaining >= 5) {

    DEBUG_PRINT("Anda baru saja memasukkan ");
    printRupiah(500);

    queueCoin(500);

    remaining -= 5;
  }

  while (remaining >= 2) {

    DEBUG_PRINT("Anda baru saja memasukkan ");
    printRupiah(200);

    queueCoin(200);

    remaining -= 2;
  }

  while (remaining >= 1) {

    DEBUG_PRINT("Anda baru saja memasukkan ");
    printRupiah(100);

    queueCoin(100);

    remaining -= 1;
  }

  DEBUG_PRINTLN("===================================");
  delay(8000); 
}


// ===============================
// endpoint API
// ===============================
void handleCoin() {

  int value = getNextCoin();

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  DEBUG_PRINT("[HTTP] /api/coin request");

  if (value == 0) {

    DEBUG_PRINTLN(" -> NO COIN");

    server.send(
      200,
      "application/json",
      "{\"coin\":false}"
    );

    return;
  }

  DEBUG_PRINT(" -> COIN Rp");
  DEBUG_PRINTLN(value);

  String json =
    "{\"coin\":true,\"value\":" +
    String(value) +
    "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ===============================
// INTERRUPT
// ===============================

void IRAM_ATTR coinISR() {

  uint32_t now = millis();

  // Baca kondisi pin saat interrupt terjadi
  int state = digitalRead(coinPin);

  if (edgeCount < MAX_EDGES) {

    if (state == LOW) {

      // HIGH -> LOW
      events[edgeCount].type = 'F';
      fallingCount++;

    }
    else {

      // LOW -> HIGH
      events[edgeCount].type = 'R';
      risingCount++;
    }

    events[edgeCount].time = now;
    edgeCount++;
  }

  lastChangeTime = now;
  signalChanged = true;
}


// ===============================
// endpoint status
// ===============================
void handleStatus() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  String json =
    "{"
    "\"connected\":true,"
    "\"ip\":\"" +
    WiFi.localIP().toString() +
    "\","
    "\"pendingCoins\":" +
    String(pendingCoinCount) +
    "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ===============================
// SETUP
// ===============================

void setup() {

  // ===============================
  // SERIAL
  // ===============================
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);
  esp_reset_reason_t reason = esp_reset_reason();

  DEBUG_PRINT("Reset reason: ");

  switch (reason) {

    case ESP_RST_POWERON:
      DEBUG_PRINTLN("POWER ON");
      break;

    case ESP_RST_SW:
      DEBUG_PRINTLN("SOFTWARE RESET");
      break;

    case ESP_RST_PANIC:
      DEBUG_PRINTLN("PANIC / EXCEPTION");
      break;

    case ESP_RST_INT_WDT:
      DEBUG_PRINTLN("INTERRUPT WATCHDOG");
      break;

    case ESP_RST_TASK_WDT:
      DEBUG_PRINTLN("TASK WATCHDOG");
      break;

    case ESP_RST_WDT:
      DEBUG_PRINTLN("OTHER WATCHDOG");
      break;

    case ESP_RST_BROWNOUT:
      DEBUG_PRINTLN("BROWNOUT");
      break;

    default:
      DEBUG_PRINTLN("UNKNOWN");
      break;
  }

  delay(500);

  DEBUG_PRINTLN();
  DEBUG_PRINTLN("==============================");
  DEBUG_PRINTLN("       WIFI COIN TESTER");
  DEBUG_PRINTLN("==============================");
  DEBUG_PRINTLN();


  // ===============================
  // WIFI
  // ===============================

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  DEBUG_PRINT("Connecting to WiFi");

  while (
    WiFi.status() != WL_CONNECTED
  ) {

    delay(500);

    DEBUG_PRINT(".");
  }

  DEBUG_PRINTLN();
  DEBUG_PRINTLN("WiFi connected");

  DEBUG_PRINT("ESP32 IP: ");
  DEBUG_PRINTLN(
    WiFi.localIP()
  );


  // ===============================
  // HTTP API
  // ===============================

  server.on(
    "/api/coin",
    HTTP_GET,
    handleCoin
  );

  server.on(
    "/api/status",
    HTTP_GET,
    handleStatus
  );

  server.begin();

  DEBUG_PRINTLN(
    "HTTP server started"
  );


  // ===============================
  // COIN INPUT
  // ===============================

  pinMode(
    coinPin,
    INPUT_PULLUP
  );

  attachInterrupt(
    digitalPinToInterrupt(coinPin),
    coinISR,
    CHANGE
  );


  DEBUG_PRINTLN();
  DEBUG_PRINTLN("[READY] Waiting for signal...");
}

// ===============================
// LOOP
// ===============================

void loop() {
// ==========================================
// HANDLE HTTP REQUEST
// ==========================================
  server.handleClient();
  digitalWrite(LED_PIN, HIGH);
  static bool doing = false;
  static uint32_t readyMessageTime = 0;
  static uint32_t ipMessageTime = 0;


  // ===============================
  // CETAK IP SETIAP 10 DETIK
  // ===============================

  if (
    millis() - ipMessageTime >= 10000
  ) {

    DEBUG_PRINT("[WIFI] IP Address: ");
    DEBUG_PRINTLN(
      WiFi.localIP()
    );

    ipMessageTime = millis();
  }

  // ==========================================
  // MODE READY
  // ==========================================

  if (!doing) {

    // Tampilkan READY setiap 1 detik
    if (millis() - readyMessageTime >= 1000) {

      debugPrintln("[READY] Waiting for signal...");

      readyMessageTime = millis();
    }

    // Ada perubahan?
    noInterrupts();

    bool changed = signalChanged;

    interrupts();

    if (changed) {

      doing = true;

      noInterrupts();

      signalChanged = false;

      interrupts();

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("********************************");
      DEBUG_PRINTLN("[DOING] Signal detected!");
      DEBUG_PRINTLN("********************************");

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("Monitoring signal...");
      DEBUG_PRINTLN();
    }
  }

  // ==========================================
  // MODE DOING
  // ==========================================

  if (doing) {

    noInterrupts();

    uint32_t lastChange = lastChangeTime;
    int totalEdges = edgeCount;
    int totalFalling = fallingCount;
    int totalRising = risingCount;

    interrupts();

    // ==========================================
    // CEK APAKAH SUDAH TIDAK ADA PERUBAHAN
    // ==========================================

    if (totalEdges > 0 &&
        millis() - lastChange >= NO_CHANGE_TIMEOUT_MS) {

      doing = false;

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("================================");
      DEBUG_PRINTLN("[FINISHED]");
      DEBUG_PRINTLN("================================");

      DEBUG_PRINT("Tidak ada perubahan selama ");
      DEBUG_PRINT(NO_CHANGE_TIMEOUT_MS);
      DEBUG_PRINT(" ms");

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("========== HASIL ==========");

      DEBUG_PRINT("Total Edge : ");
      DEBUG_PRINTLN(totalEdges);

      DEBUG_PRINT("Falling    : ");
      DEBUG_PRINTLN(totalFalling);

      DEBUG_PRINT("Rising     : ");
      DEBUG_PRINTLN(totalRising);

      // ==========================================
      // VALIDASI RISING vs FALLING
      // ==========================================

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("========== SIGNAL VALIDATION ==========");

      if (totalRising == totalFalling) {

        DEBUG_PRINTLN("[OK] Rising dan falling selaras.");

      }
      else {

        DEBUG_PRINTLN("[WARNING] Rising dan falling tidak selaras!");
        DEBUG_PRINTLN("[WARNING] Terdeteksi ketidakstabilan pada sinyal Rising.");
        DEBUG_PRINTLN("[INFO] Falling tetap digunakan sebagai acuan mutlak nilai koin.");

        DEBUG_PRINT("[INFO] Selisih Falling dan Rising: ");

        if (totalFalling > totalRising) {
          DEBUG_PRINTLN(totalFalling - totalRising);
        }
        else {
          DEBUG_PRINTLN(totalRising - totalFalling);
        }
      }

      DEBUG_PRINTLN("=======================================");

      // ==========================================
      // PROSES SEMUA KOIN
      // FALLING = ACUAN MUTLAK
      // ==========================================

      processCoins(totalFalling);

      // ==========================================
      // TAMPILKAN URUTAN SIGNAL
      // ==========================================

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("========== EDGE SEQUENCE ==========");

      // Ambil jumlah edge terlebih dahulu
      int count;

      noInterrupts();

      count = edgeCount;

      interrupts();


      // Cetak tanpa mematikan interrupt
      for (int i = 0; i < count; i++) {

        char type;
        uint32_t eventTime;

        noInterrupts();

        type = events[i].type;
        eventTime = events[i].time;

        interrupts();


        DEBUG_PRINT(i + 1);
        DEBUG_PRINT(". ");

        if (type == 'F') {
          DEBUG_PRINT("FALLING");
        }
        else {
          DEBUG_PRINT("RISING ");
        }

        DEBUG_PRINT("  @ ");
        DEBUG_PRINT(eventTime);
        DEBUG_PRINTLN(" ms");
      }

      // ==========================================
      // GAMBAR BENTUK SINYAL
      // ==========================================

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("========== WAVEFORM ==========");

      DEBUG_PRINTLN(
        "HIGH  ────────┐      ┌───────┐      ┌───────"
      );

      DEBUG_PRINTLN(
        "              │      │       │      │"
      );

      DEBUG_PRINTLN(
        "LOW   ────────└──────┘       └──────┘"
      );

      DEBUG_PRINTLN();
      DEBUG_PRINTLN("Edge:");

      int waveformCount;

      noInterrupts();

      waveformCount = edgeCount;

      interrupts();

      for (int i = 0; i < waveformCount; i++) {

        char type;

        noInterrupts();

        type = events[i].type;

        interrupts();

        if (type == 'F') {
          DEBUG_PRINT("↓");
        }
        else {
          DEBUG_PRINT("↑");
        }

        if (i < waveformCount - 1) {
          DEBUG_PRINT("────");
        }
      }

      DEBUG_PRINTLN();

      DEBUG_PRINTLN(
        "F = Falling, R = Rising"
      );

      DEBUG_PRINTLN();
      DEBUG_PRINTLN();
      DEBUG_PRINTLN("================================");
      DEBUG_PRINTLN("Returning to READY...");
      DEBUG_PRINTLN("================================");
      DEBUG_PRINTLN();

      // ==========================================
      // RESET DATA
      // ==========================================

      noInterrupts();

      edgeCount = 0;
      fallingCount = 0;
      risingCount = 0;
      signalChanged = false;
      lastChangeTime = 0;

      interrupts();

      readyMessageTime = millis();
      
    }
  }
}