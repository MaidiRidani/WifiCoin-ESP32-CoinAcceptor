#include <WiFi.h>
#include <WebServer.h>

// ========================================

#define GATE_PIN 22

const byte coinPin = 4;// PIN & WIFI
// ========================================


const char* WIFI_SSID = "REDMI";
const char* WIFI_PASSWORD = "4sahabat";

// IP ESP32
IPAddress local_IP(10, 255, 146, 146);
IPAddress gateway(10, 255, 146, 1);
IPAddress subnet(255, 255, 255, 0);
WebServer server(80);

// ========================================
// KONFIGURASI GERBANG
// ========================================
//
// HIGH = GERBANG TERBUKA
// LOW  = GERBANG TERTUTUP
//

const int GATE_OPEN = HIGH;
const int GATE_CLOSED = LOW;

// ========================================
// PENGATURAN DETEKSI KOIN
// ========================================

const uint32_t NO_CHANGE_TIMEOUT_MS = 300;

const int MAX_EDGES = 200;

// ========================================
// ANTREAN KOIN
// ========================================

const int MAX_COIN_QUEUE = 50;

struct CoinData {
  String id;
  int value;
};

CoinData coinQueue[MAX_COIN_QUEUE];

volatile int queueCount = 0;

// ========================================
// NOMOR URUT PER NOMINAL
// ========================================
//
// Setiap nominal memiliki urutan sendiri.
//
// 100  -> 01, 02, 03 ... 99, 01 ...
// 200  -> 01, 02, 03 ... 99, 01 ...
// 500  -> 01, 02, 03 ... 99, 01 ...
// 1000 -> 01, 02, 03 ... 99, 01 ...
//

int sequence100  = 1;
int sequence200  = 1;
int sequence500  = 1;
int sequence1000 = 1;

// ========================================
// STATUS ESP32
// ========================================

String coinStatus = "READY";

// ========================================
// STATUS GERBANG
// ========================================

String gateStatus = "OPEN";

// ========================================
// DATA DETEKSI PULSA
// ========================================

struct EdgeEvent {
  char type;
  uint32_t time;
};

EdgeEvent events[MAX_EDGES];
events
volatile int edgeCount = 0;
volatile int fallingCount = 0;
volatile int risingCount = 0;

volatile uint32_t lastChangeTime = 0;
volatile bool signalChanged = false;

// ========================================
// FUNGSI GERBANG
// ========================================

void openGate() {

  digitalWrite(
    GATE_PIN,
    GATE_OPEN
  );

  gateStatus = "OPEN";

  Serial.println(
    "[GATE] OPEN"
  );
}

// ========================================

void closeGate() {

  digitalWrite(
    GATE_PIN,
    GATE_CLOSED
  );

  gateStatus = "CLOSED";

  Serial.println(
    "[GATE] CLOSED"
  );
}

// ========================================
// BUAT NOMOR URUT BERDASARKAN NOMINAL
// ========================================

int getSequence(int value) {

  int sequence = 1;

  if (value == 100) {

    sequence = sequence100;

    sequence100++;

    if (sequence100 > 99) {
      sequence100 = 1;
    }

  } else if (value == 200) {

    sequence = sequence200;

    sequence200++;

    if (sequence200 > 99) {
      sequence200 = 1;
    }

  } else if (value == 500) {

    sequence = sequence500;

    sequence500++;

    if (sequence500 > 99) {
      sequence500 = 1;
    }

  } else if (value == 1000) {

    sequence = sequence1000;

    sequence1000++;

    if (sequence1000 > 99) {
      sequence1000 = 1;
    }
  }

  return sequence;
}

// ========================================
// BUAT ID 1 ANGKA + 1 HURUF
// ========================================

String generateShortID() {

  const char letters[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

  int number =
    random(0, 10);

  int letterIndex =
    random(
      0,
      sizeof(letters) - 1
    );

  String id = "";

  id += String(number);
  id += letters[letterIndex];

  return id;
}

// ========================================
// CEK APAKAH ID SUDAH ADA
// ========================================

bool isIDAlreadyUsed(
  String id,
  int value
) {

  for (
    int i = 0;
    i < queueCount;
    i++
  ) {

    if (
      coinQueue[i].id == id &&
      coinQueue[i].value == value
    ) {

      return true;
    }
  }

  return false;
}

// ========================================
// BUAT ID KOIN LENGKAP
// ========================================
//
// Format:
//
// URUT + NOMINAL + ID
//
// Contoh:
//
// 01 + 0100 + 7F
//
// = 0101007F
//
// 01 + 0200 + 7F
//
// = 0102007F
//
// Walaupun 7F sama, ID keseluruhan
// tetap berbeda karena nominal berbeda.
//

String generateCoinID(int value) {

  int sequence =
    getSequence(value);

  String shortID;

  bool uniqueFound = false;

  // Coba mencari kombinasi ID
  // yang belum digunakan pada
  // nominal yang sama.
  for (
    int i = 0;
    i < 100;
    i++
  ) {

    shortID =
      generateShortID();

    if (
      !isIDAlreadyUsed(
        shortID,
        value
      )
    ) {

      uniqueFound = true;

      break;
    }
  }

  if (!uniqueFound) {

    Serial.println(
      "[ID] Gagal membuat ID unik!"
    );

    return "";
  }

  // ======================================
  // BAGIAN URUT
  // ======================================

  char sequencePart[3];

  snprintf(
    sequencePart,
    sizeof(sequencePart),
    "%02d",
    sequence
  );

  // ======================================
  // BAGIAN NOMINAL
  // ======================================

  char valuePart[5];

  snprintf(
    valuePart,
    sizeof(valuePart),
    "%04d",
    value
  );

  // ======================================
  // GABUNGKAN
  // ======================================

  String id =
    String(sequencePart) +
    String(valuePart) +
    shortID;

  return id;
}

// ========================================
// TAMPILKAN RUPIAH DI SERIAL
// ========================================

void printRupiah(int value) {

  Serial.print("Rp ");

  if (value >= 1000) {

    Serial.print(value / 1000);
    Serial.print(".");

    int remainder =
      value % 1000;

    if (remainder < 100) {
      Serial.print("0");
    }

    if (remainder < 10) {
      Serial.print("0");
    }

    Serial.println(
      remainder
    );

  } else {

    Serial.println(
      value
    );
  }
}

// ========================================
// MASUKKAN KOIN KE ANTREAN
// ========================================

bool addCoinToQueue(int value) {

  noInterrupts();

  if (
    queueCount >=
    MAX_COIN_QUEUE
  ) {

    interrupts();

    Serial.println(
      "[QUEUE] Antrean penuh!"
    );

    coinStatus =
      "QUEUE_FULL";

    return false;
  }

  interrupts();

  // ======================================
  // BUAT ID
  // ======================================

  String coinID =
    generateCoinID(value);

  if (
    coinID.length() == 0
  ) {

    Serial.println(
      "[QUEUE] Gagal membuat ID!"
    );

    return false;
  }

  // ======================================
  // SIMPAN KE ANTREAN
  // ======================================

  noInterrupts();

  coinQueue[queueCount].id =
    coinID;

  coinQueue[queueCount].value =
    value;

  queueCount++;

  interrupts();

  Serial.println(
    "[QUEUE] Koin masuk antrean"
  );

  Serial.print(
    "  ID      : "
  );

  Serial.println(
    coinID
  );

  Serial.print(
    "  Nilai   : "
  );

  Serial.println(
    value
  );

  Serial.print(
    "  Antrean : "
  );

  Serial.println(
    queueCount
  );

  return true;
}

// ========================================
// AMBIL DATA KOIN PALING DEPAN
// ========================================
//
// Koin TIDAK dihapus.
//
// Koin tetap berada di antrean sampai
// Web mengirim ACK.
//

bool getCoinFromQueue(
  CoinData &coin
) {

  noInterrupts();

  if (
    queueCount <= 0
  ) {

    interrupts();

    return false;
  }

  coin.id =
    coinQueue[0].id;

  coin.value =
    coinQueue[0].value;

  interrupts();

  return true;
}

// ========================================
// HAPUS KOIN BERDASARKAN ID
// ========================================
//
// Fungsi ini hanya menghapus koin jika
// ID benar-benar ditemukan.
//
// Return:
// true  = koin berhasil dihapus
// false = ID tidak ditemukan
//

bool acknowledgeCoin(
  String coinID
) {

  noInterrupts();

  int foundIndex = -1;

  // ======================================
  // CARI ID
  // ======================================

  for (
    int i = 0;
    i < queueCount;
    i++
  ) {

    if (
      coinQueue[i].id ==
      coinID
    ) {

      foundIndex = i;

      break;
    }
  }

  // ======================================
  // ID TIDAK DITEMUKAN
  // ======================================

  if (
    foundIndex == -1
  ) {

    interrupts();

    return false;
  }

  // ======================================
  // GESER ANTREAN
  // ======================================

  for (
    int i = foundIndex;
    i < queueCount - 1;
    i++
  ) {

    coinQueue[i] =
      coinQueue[i + 1];
  }

  queueCount--;

  int newQueueCount =
    queueCount;

  interrupts();

  // ======================================
  // UPDATE STATUS
  // ======================================

  if (
    newQueueCount <
    MAX_COIN_QUEUE
  ) {

    coinStatus =
      "READY";
  }

  // ======================================
  // BUKA GERBANG
  // ======================================
  //
  // PENTING:
  //
  // Gerbang hanya dibuka setelah koin
  // benar-benar berhasil dihapus dari
  // antrean.
  //

  openGate();

  Serial.println();
  Serial.println(
    "[ACK] Koin diterima Web WiFi Coin"
  );

  Serial.print(
    "  ID      : "
  );

  Serial.println(
    coinID
  );

  Serial.print(
    "  Removed : true"
  );

  Serial.println();

  Serial.print(
    "  Antrean : "
  );

  Serial.println(
    newQueueCount
  );

  Serial.println(
    "[GATE] ACK berhasil -> gerbang dibuka"
  );

  return true;
}

// ========================================
// PROSES HASIL PULSA
// ========================================

void processCoins(
  int totalFalling
) {

  int remaining =
    totalFalling;

  bool coinAdded =
    false;

  Serial.println();

  Serial.println(
    "========== COIN DETECTED =========="
  );

  // ======================================
  // 10 PULSA = RP1000
  // ======================================

  while (
    remaining >= 10
  ) {

    Serial.print(
      "Anda baru saja memasukkan "
    );

    printRupiah(
      1000
    );

    if (
      addCoinToQueue(1000)
    ) {

      coinAdded = true;
    }

    remaining -= 10;
  }

  // ======================================
  // 5 PULSA = RP500
  // ======================================

  while (
    remaining >= 5
  ) {

    Serial.print(
      "Anda baru saja memasukkan "
    );

    printRupiah(
      500
    );

    if (
      addCoinToQueue(500)
    ) {

      coinAdded = true;
    }

    remaining -= 5;
  }

  // ======================================
  // 2 PULSA = RP200
  // ======================================

  while (
    remaining >= 2
  ) {

    Serial.print(
      "Anda baru saja memasukkan "
    );

    printRupiah(
      200
    );

    if (
      addCoinToQueue(200)
    ) {

      coinAdded = true;
    }

    remaining -= 2;
  }

  // ======================================
  // 1 PULSA = RP100
  // ======================================

  while (
    remaining >= 1
  ) {

    Serial.print(
      "Anda baru saja memasukkan "
    );

    printRupiah(
      100
    );

    if (
      addCoinToQueue(100)
    ) {

      coinAdded = true;
    }

    remaining -= 1;
  }

  Serial.println(
    "==================================="
  );

  // ======================================
  // JIKA TIDAK ADA KOIN YANG BERHASIL
  // DIBUAT, BUKA KEMBALI GERBANG
  // ======================================

  if (!coinAdded) {

    openGate();
  }
}

// ========================================
// API /api/coin
// ========================================

void handleCoinAPI() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  CoinData coin;

  // Ambil koin pertama
  //
  // TIDAK menghapus koin.
  if (
    !getCoinFromQueue(coin)
  ) {

    String json = "{";

    json +=
      "\"id\":\"\",";

    json +=
      "\"value\":0";

    json += "}";

    server.send(
      200,
      "application/json",
      json
    );

    return;
  }

  Serial.println(
    "[API] /api/coin"
  );

  Serial.print(
    "  ID    : "
  );

  Serial.println(
    coin.id
  );

  Serial.print(
    "  Value : "
  );

  Serial.println(
    coin.value
  );

  String json = "{";

  json +=
    "\"id\":\"";

  json +=
    coin.id;

  json += "\"";

  json +=
    ",\"value\":";

  json +=
    String(coin.value);

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ========================================
// API /api/coin/ack
// ========================================
//
// Contoh:
//
// /api/coin/ack?id=0101007F
//
// Response berhasil:
//
// {
//   "success": true,
//   "id": "0101007F",
//   "removed": true,
//   "queue": 2
// }
//
// Pada titik response ini:
// - ID sudah ditemukan
// - ID sudah dihapus
// - queue sudah diperbarui
// - gerbang sudah dibuka
//

void handleCoinACK() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  // ======================================
  // CEK ID
  // ======================================

  if (
    !server.hasArg("id")
  ) {

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"ID tidak ada\"}"
    );

    return;
  }

  String coinID =
    server.arg("id");

  // ======================================
  // CEK ID KOSONG
  // ======================================

  if (
    coinID.length() == 0
  ) {

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"ID tidak valid\"}"
    );

    return;
  }

  Serial.println();
  Serial.println(
    "[API] ACK REQUEST"
  );

  Serial.print(
    "  ID : "
  );

  Serial.println(
    coinID
  );

  // ======================================
  // HAPUS KOIN
  // ======================================

  bool success =
    acknowledgeCoin(
      coinID
    );

  // ======================================
  // BERHASIL
  // ======================================

  if (success) {

    int currentQueue;

    noInterrupts();

    currentQueue =
      queueCount;

    interrupts();

    String json = "{";

    json +=
      "\"success\":true";

    json +=
      ",\"id\":\"";

    json +=
      coinID;

    json += "\"";

    json +=
      ",\"removed\":true";

    json +=
      ",\"queue\":";

    json +=
      String(currentQueue);

    json += "}";

    server.send(
      200,
      "application/json",
      json
    );

  }

  // ======================================
  // GAGAL
  // ======================================

  else {

    String json = "{";

    json +=
      "\"success\":false";

    json +=
      ",\"id\":\"";

    json +=
      coinID;

    json += "\"";

    json +=
      ",\"removed\":false";

    json +=
      ",\"message\":\"ID tidak ditemukan\"";

    json += "}";

    server.send(
      404,
      "application/json",
      json
    );
  }
}

// ========================================
// API /api/status
// ========================================

void handleStatusAPI() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  // ======================================
  // SALIN DATA ANTREAN
  // ======================================

  int currentQueue;

  String queueIDs[MAX_COIN_QUEUE];

  int queueValues[MAX_COIN_QUEUE];

  noInterrupts();

  currentQueue =
    queueCount;

  for (
    int i = 0;
    i < currentQueue;
    i++
  ) {

    queueIDs[i] =
      coinQueue[i].id;

    queueValues[i] =
      coinQueue[i].value;
  }

  interrupts();

  // ======================================
  // CEK STATUS ANTREAN
  // ======================================

  if (
    currentQueue >=
    MAX_COIN_QUEUE
  ) {

    coinStatus =
      "QUEUE_FULL";
  }

  // ======================================
  // BUAT JSON
  // ======================================

  String json = "{";

  // Jumlah antrean
  json +=
    "\"queue\":";

  json +=
    String(currentQueue);

  // Status
  json +=
    ",\"status\":\"";

  json +=
    coinStatus;

  json += "\"";

  // Maksimum antrean
  json +=
    ",\"max_queue\":";

  json +=
    String(MAX_COIN_QUEUE);

  // ======================================
  // STATUS GERBANG
  // ======================================

  json +=
    ",\"gate\":\"";

  json +=
    gateStatus;

  json += "\"";

  // ======================================
  // DAFTAR KOIN
  // ======================================

  json +=
    ",\"coins\":[";

  for (
    int i = 0;
    i < currentQueue;
    i++
  ) {

    if (i > 0) {
      json += ",";
    }

    json += "{";

    json +=
      "\"id\":\"";

    json +=
      queueIDs[i];

    json += "\"";

    json +=
      ",\"value\":";

    json +=
      String(queueValues[i]);

    json += "}";
  }

  json += "]";

  json += "}";

  // ======================================
  // KIRIM RESPONSE
  // ======================================

  server.send(
    200,
    "application/json",
    json
  );
}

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

// ========================================
// SETUP
// ========================================

void setup() {

  // ======================================
  // GERBANG
  // ======================================
  delay(5000);
  Serial.println("masuk setup");
  pinMode(
    GATE_PIN,
    OUTPUT
  );

  // Kondisi awal:
  // GERBANG TERBUKA
  openGate();

  // ======================================
  // SERIAL
  // ======================================

  Serial.begin(
    115200
  );

  // ======================================
  // COIN PIN
  // ======================================

  pinMode(
    coinPin,
    INPUT_PULLUP
  );

  // ======================================
  // RANDOM SEED
  // ======================================

  randomSeed(
    esp_random()
  );

  // ======================================
  // WIFI
  // ======================================

  Serial.println();

  Serial.println(
    "=============================="
  );

  Serial.println(
    "       WIFI COIN TESTER"
  );

  Serial.println(
    "=============================="
  );

  Serial.println();

  Serial.print(
    "[WIFI] Connecting to "
  );

  Serial.println(
    WIFI_SSID
  );

  if (
    !WiFi.config(
      local_IP,
      gateway,
      subnet
    )
  ) {

    Serial.println(
      "[WIFI] Static IP configuration failed!"
    );
  }

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  while (
    WiFi.status() !=
    WL_CONNECTED
  ) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println(
    "[WIFI] Connected!"
  );

  Serial.print(
    "[WIFI] IP Address: "
  );

  Serial.println(
    WiFi.localIP()
  );

  // ======================================
  // API SERVER
  // ======================================

  server.on(
    "/api/coin",
    HTTP_GET,
    handleCoinAPI
  );

  server.on(
    "/api/coin/ack",
    HTTP_GET,
    handleCoinACK
  );

  server.on(
    "/api/status",
    HTTP_GET,
    handleStatusAPI
  );

  server.begin();

  Serial.println();

  Serial.println(
    "[SERVER] HTTP server started"
  );

  Serial.println(
    "[SERVER] API:"
  );

  Serial.println(
    "  /api/coin"
  );

  Serial.println(
    "  /api/coin/ack?id=ID"
  );

  Serial.println(
    "  /api/status"
  );

  // ======================================
  // INTERRUPT
  // ======================================

  attachInterrupt(
    digitalPinToInterrupt(
      coinPin
    ),
    coinISR,
    CHANGE
  );

  Serial.println();

  Serial.println(
    "[READY] Waiting for signal..."
  );

  Serial.println(
    "[GATE] OPEN"
  );
  delay(10000);
  Serial.println("setup selesai");
}

// ========================================
// LOOP
// ========================================

void loop() {
  delay(2000);
  Serial.println("masuk Loop");
  // ======================================
  // HTTP SERVER
  // ======================================

  server.handleClient();

  static bool doing =
    false;

  static uint32_t
    readyMessageTime = 0;

  // ======================================
  // MENUNGGU KOIN
  // ======================================

  if (!doing) {

    if (
      millis() -
      readyMessageTime >=
      1000
    ) {

      Serial.println(
        "[READY] Waiting for signal..."
      );

      readyMessageTime =
        millis();
    }

    noInterrupts();

    bool changed =
      signalChanged;

    interrupts();

    if (changed) {

      doing =
        true;

      coinStatus =
        "DETECTING";

      // ==================================
      // TUTUP GERBANG SEGERA
      // ==================================
      //
      // Begitu sinyal koin terdeteksi,
      // gerbang langsung ditutup.
      //

      closeGate();

      noInterrupts();

      signalChanged =
        false;

      interrupts();

      Serial.println();

      Serial.println(
        "********************************"
      );

      Serial.println(
        "[DOING] Signal detected!"
      );

      Serial.println(
        "********************************"
      );

      Serial.println();

      Serial.println(
        "Monitoring signal..."
      );

      Serial.println();
    }
  }

  // ======================================
  // SEDANG MEMPROSES KOIN
  // ======================================

  if (doing) {

    noInterrupts();

    uint32_t lastChange =
      lastChangeTime;

    int totalEdges =
      edgeCount;

    int totalFalling =
      fallingCount;

    int totalRising =
      risingCount;

    interrupts();

    // ====================================
    // TIDAK ADA PERUBAHAN 300ms
    // ====================================

    if (
      totalEdges > 0 &&
      millis() -
      lastChange >=
      NO_CHANGE_TIMEOUT_MS
    ) {

      doing =
        false;

      Serial.println();

      Serial.println(
        "================================"
      );

      Serial.println(
        "[FINISHED]"
      );

      Serial.println(
        "================================"
      );

      Serial.print(
        "Tidak ada perubahan selama "
      );

      Serial.print(
        NO_CHANGE_TIMEOUT_MS
      );

      Serial.println(
        " ms."
      );

      Serial.println();

      Serial.println(
        "========== HASIL =========="
      );

      Serial.print(
        "Total Edge : "
      );

      Serial.println(
        totalEdges
      );

      Serial.print(
        "Falling    : "
      );

      Serial.println(
        totalFalling
      );

      Serial.print(
        "Rising     : "
      );

      Serial.println(
        totalRising
      );

      // ==================================
      // MASUKKAN KOIN KE ANTREAN
      // ==================================

      processCoins(
        totalFalling
      );

      // ==================================
      // RESET DATA DETEKSI
      // ==================================

      noInterrupts();

      if (
        queueCount <
        MAX_COIN_QUEUE
      ) {

        coinStatus =
          "READY";
      }

      edgeCount =
        0;

      fallingCount =
        0;

      risingCount =
        0;

      signalChanged =
        false;

      lastChangeTime =
        0;

      interrupts();

      readyMessageTime =
        millis();
    }
  }
}