#include <WiFi.h>
#include <WebServer.h>

// ========================================
// PIN & WIFI
// ========================================

#define GATE_PIN 22
void IRAM_ATTR coinISR();
const byte coinPin = 4;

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
// PENTING:
// Gate TIDAK dibuka otomatis saat boot.
// ========================================

const int GATE_OPEN = HIGH;
const int GATE_CLOSED = LOW;

// ========================================
// PENGATURAN DETEKSI KOIN
// ========================================

const uint32_t NO_CHANGE_TIMEOUT_MS = 300;

const int MAX_EDGES = 200;

// ========================================
// SESI AKSES MESIN
// ========================================
//
// Satu user hanya boleh menggunakan mesin
// pada satu waktu.
//
// Timeout hanya mengakhiri SESI dan menutup
// gate. Queue koin tidak disentuh.
//
// ACK tetap dapat dilakukan setelah timeout.
// ========================================

bool coinMachineActive = false;

String activeCoinUserId = "";

unsigned long coinMachineStartTime = 0;

// ========================================
// STATUS FINISH / INVALIDASI SESI
// ========================================
//
// Digunakan untuk memastikan bahwa proses
// deteksi koin dari sesi lama tidak dapat
// membuka gate atau memasukkan koin setelah
// user menekan tombol SELESAI.
//
// FALSE = sesi normal
// TRUE  = sesi sudah di-FINISH dan proses
//         lama harus diabaikan
// ========================================

bool coinSessionFinished = false;

const unsigned long COIN_MACHINE_DURATION = 60000;

// ========================================
// ANTREAN KOIN
// ========================================

const int MAX_COIN_QUEUE = 50;

struct CoinData {

  String id;

  int value;

  String userId;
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
// ========================================

int sequence100  = 1;
int sequence200  = 1;
int sequence500  = 1;
int sequence1000 = 1;

// ========================================
// STATUS ESP32
// ========================================

String coinStatus = "READY";

// ========================================
// STATUS GERBANGvoid setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("ESP32 TEST");
  Serial.println("Hello World!");
// }

void loop() {
  Serial.println("ESP32 berjalan...");
  delay(1000);
}
// ========================================

String gateStatus = "CLOSED";

// ========================================
// DATA DETEKSI PULSA
// ========================================

struct EdgeEvent {

  char type;

  uint32_t time;
};

EdgeEvent events[MAX_EDGES];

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
  Serial.print("[GATE] OPEN -> GPIO22 = ");
  Serial.println(digitalRead(GATE_PIN));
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
  Serial.print("[GATE] CLOSED -> GPIO22 = ");
  Serial.println(digitalRead(GATE_PIN));
}

// ========================================
// RESET DETEKSI KOIN
// ========================================
//
// Digunakan ketika:
// - FINISH ditekan
// - sesi berakhir
// - timeout
//
// Fungsi ini HANYA membersihkan buffer
// deteksi pulsa yang belum selesai.
//
// TIDAK menghapus coinQueue.
//
// ========================================

void resetCoinDetector() {

  noInterrupts();

  edgeCount = 0;
  fallingCount = 0;
  risingCount = 0;

  lastChangeTime = 0;

  signalChanged = false;

  interrupts();

  Serial.println(
    "[COIN DETECTOR] Detector reset."
  );
}

// ========================================
// CEK APAKAH SESI MASIH AKTIF
// ========================================

bool isCoinSessionActive() {

  return coinMachineActive;
}

// ========================================
// CEK TIMEOUT SESI
// ========================================
//
// Fungsi ini TIDAK menghapus queue.
//
// Timeout hanya:
// - menutup gate
// - mengakhiri sesi
// - mengosongkan activeCoinUserId
//
// ACK terhadap queue tetap diperbolehkan.
// ========================================

void checkCoinMachineTimeout() {

  if (!coinMachineActive) {
    return;
  }

  unsigned long elapsed =
    millis() - coinMachineStartTime;

  if (
    elapsed >=
    COIN_MACHINE_DURATION
  ) {

    String timeoutUser =
      activeCoinUserId;

    Serial.println();
    Serial.println(
      "[COIN ACCESS]"
    );

    Serial.print(
      "User: "
    );

    Serial.println(
      timeoutUser
    );

    Serial.println(
      "Gate: CLOSE"
    );

    Serial.println(
      "Status: TIMEOUT"
    );

    // ====================================
    // TUTUP GATE
    // ====================================

    // ====================================
    // INVALIDASI SESI
    // ====================================

    coinSessionFinished =
      true;

    // ====================================
    // TUTUP GATE
    // ====================================
    coinSessionFinished = true;

    detachInterrupt(
      digitalPinToInterrupt(coinPin)
    );
    closeGate();

    // ====================================
    // AKHIRI SESI
    // ====================================

    coinMachineActive =
      false;

    activeCoinUserId =
      "";

    coinMachineStartTime =
      0;

    // ====================================
    // BERSIHKAN BUFFER DETEKSI
    // ====================================

    resetCoinDetector();

    Serial.println(
      "[COIN ACCESS] Detection buffer cleared."
    );

    Serial.println(
      "[COIN ACCESS] Session invalidated."
    );

    Serial.println(
      "[COIN ACCESS] Session ended."
    );

    Serial.println(
      "[COIN ACCESS] Queue tetap dipertahankan."
    );

    Serial.println(
      "[COIN ACCESS] ACK tetap diperbolehkan."
    );
  }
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
// ========================================

String generateCoinID(int value) {

  int sequence =
    getSequence(value);

  String shortID;

  bool uniqueFound = false;

  // ======================================
  // CARI ID UNIK
  // ======================================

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

    Serial.print(
      value / 1000
    );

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
//
// userId diambil dari activeCoinUserId
// pada saat koin dibuat.
//
// Jika sesi sudah timeout, koin seharusnya
// tidak boleh mulai masuk karena gate sudah
// tertutup.
//
// ========================================

bool addCoinToQueue(
  int value,
  String userId
) {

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
  // VALIDASI USER
  // ======================================

  if (
    userId.length() == 0
  ) {

    Serial.println(
      "[QUEUE] User ID kosong!"
    );

    return false;
  }

  // ======================================
  // BUAT ID KOIN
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

  coinQueue[queueCount].userId =
    userId;

  queueCount++;

  interrupts();

  // ======================================
  // SERIAL
  // ======================================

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
    "  User ID : "
  );

  Serial.println(
    userId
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
// Koin tetap berada di queue sampai ACK.
// ========================================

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

  coin.userId =
    coinQueue[0].userId;

  interrupts();

  return true;
}

// ========================================
// HAPUS KOIN BERDASARKAN ID
// ========================================
//
// ACK tetap bekerja walaupun sesi user
// sudah timeout.
//
// Jika sesi masih aktif:
//     ACK -> gate OPEN
//
// Jika sesi sudah timeout:
//     ACK -> queue dihapus
//     gate TIDAK dibuka
// ========================================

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
  // SIMPAN DATA SEBELUM DIHAPUS
  // ======================================

  String acknowledgedUser =
    coinQueue[foundIndex].userId;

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
  // SERIAL ACK
  // ======================================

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
    "  User ID : "
  );

  Serial.println(
    acknowledgedUser
  );

  Serial.println(
    "  Removed : true"
  );

  Serial.print(
    "  Antrean : "
  );

  Serial.println(
    newQueueCount
  );

  // ======================================
  // GATE
  // ======================================
  //
  // Gate hanya dibuka apabila:
  //
  // 1. sesi masih aktif
  // 2. user koin adalah active user
  //
  // Dengan demikian ACK koin lama setelah
  // timeout tidak membuka gate.
  // ======================================

  if (
    coinMachineActive &&
    activeCoinUserId ==
    acknowledgedUser
  ) {

    openGate();

    Serial.println(
      "[GATE] ACK berhasil -> gerbang dibuka"
    );

  } else {

    Serial.println(
      "[GATE] ACK berhasil tetapi sesi sudah tidak aktif."
    );

    Serial.println(
      "[GATE] Gate tetap CLOSED."
    );
  }

  return true;
}

// ========================================
// PROSES HASIL PULSA
// ========================================

void processCoins(
  int totalFalling
) {

  // ========================================
  // VALIDASI SESI
  // ========================================
  //
  // Jangan pernah memproses hasil deteksi
  // apabila sesi sudah selesai.
  //
  // Ini melindungi sistem dari kondisi:
  //
  // koin masuk
  // ↓
  // ESP32 sedang menghitung pulsa
  // ↓
  // user tekan FINISH
  // ↓
  // deteksi selesai
  // ↓
  // hasil lama mencoba dimasukkan ke queue
  // ========================================

  if (
    !coinMachineActive ||
    coinSessionFinished ||
    activeCoinUserId.length() == 0
  ) {

    Serial.println();
    Serial.println(
      "[QUEUE] Deteksi diabaikan."
    );

    Serial.println(
      "[QUEUE] Session sudah tidak valid."
    );

    Serial.println(
      "[QUEUE] Tidak ada koin yang dimasukkan."
    );

    closeGate();

    return;
  }

  int remaining =
    totalFalling;

  bool coinAdded =
    false;

  // ======================================
  // SIMPAN USER SESSION
  // ======================================
  //
  // Penting:
  //
  // Semua koin hasil satu deteksi memakai
  // user ID yang aktif pada saat deteksi.
  // ======================================

  String sessionUserId =
    activeCoinUserId;

  Serial.println();

  Serial.println(
    "========== COIN DETECTED =========="
  );

  Serial.print(
    "Session User : "
  );

  Serial.println(
    sessionUserId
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
      addCoinToQueue(
        1000,
        sessionUserId
      )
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
      addCoinToQueue(
        500,
        sessionUserId
      )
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
      addCoinToQueue(
        200,
        sessionUserId
      )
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
      addCoinToQueue(
        100,
        sessionUserId
      )
    ) {

      coinAdded = true;
    }

    remaining -= 1;
  }

  Serial.println(
    "==================================="
  );

  // ======================================
  // JIKA TIDAK ADA KOIN BERHASIL
  // ======================================
  //
  // Karena gate sudah ditutup saat signal
  // terdeteksi, buka kembali hanya jika
  // sesi masih aktif.
  // ======================================

  if (!coinAdded) {

    if (
      coinMachineActive &&
      activeCoinUserId ==
      sessionUserId
    ) {

      openGate();

    } else {

      closeGate();
    }
  }
}

// ========================================
// API AKSES MESIN
// ========================================
//
// GET:
// /api/coin/access?id=ABC123&gate=OPEN
//
// ========================================

void handleCoinAccess() {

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

  String userId =
    server.arg("id");

  // ======================================
  // CEK GATE
  // ======================================

  if (
    !server.hasArg("gate")
  ) {

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"Parameter gate tidak ada\"}"
    );

    return;
  }

  String requestedGate =
    server.arg("gate");

  // ======================================
  // VALIDASI ID
  // ======================================

  if (
    userId.length() == 0
  ) {

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"ID tidak valid\"}"
    );

    return;
  }

  // ======================================
  // HANYA TERIMA OPEN
  // ======================================

  if (
    requestedGate != "OPEN"
  ) {

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"Gate request tidak valid\"}"
    );

    return;
  }

  Serial.println();
  Serial.println(
    "========================================"
  );

  Serial.println(
    "[COIN ACCESS] REQUEST"
  );

  Serial.print(
    "User: "
  );

  Serial.println(
    userId
  );

  Serial.print(
    "Gate: "
  );

  Serial.println(
    requestedGate
  );

  // ======================================
  // CEK APAKAH MESIN SEDANG AKTIF
  // ======================================

  if (coinMachineActive) {

    // ====================================
    // USER YANG SAMA
    // ====================================

    if (
      activeCoinUserId ==
      userId
    ) {

      Serial.println(
        "[COIN ACCESS] Status: ALREADY ACTIVE"
      );

      Serial.println(
        "[COIN ACCESS] Timer TIDAK di-reset."
      );

      String json = "{";

      json +=
        "\"success\":true";

      json +=
        ",\"id\":\"";

      json +=
        userId;

      json += "\"";

      json +=
        ",\"gate\":\"OPEN\"";

      json +=
        ",\"message\":\"Mesin sudah digunakan oleh user ini\"";

      json += "}";

      server.send(
        200,
        "application/json",
        json
      );

      return;
    }

    // ====================================
    // USER BERBEDA
    // ====================================

    Serial.println(
      "[COIN ACCESS] Status: DENIED"
    );

    Serial.print(
      "Active User: "
    );

    Serial.println(
      activeCoinUserId
    );

    String json = "{";

    json +=
      "\"success\":false";

    json +=
      ",\"id\":\"";

    json +=
      userId;

    json += "\"";

    json +=
      ",\"active\":true";

    json +=
      ",\"active_user\":\"";

    json +=
      activeCoinUserId;

    json += "\"";

    json +=
      ",\"message\":\"Mesin sedang digunakan oleh ";

    json +=
      activeCoinUserId;

    json += "\"";

    json += "}";

    server.send(
      200,
      "application/json",
      json
    );

    return;
  }

  // ======================================
  // MULAI SESI BARU
  // ======================================
  //
  // Setiap sesi baru harus menghapus status
  // invalidasi dari sesi sebelumnya.
  //
  // Dengan demikian sesi baru benar-benar
  // dimulai dari kondisi bersih.
  // ======================================

  activeCoinUserId = userId;

  coinMachineActive = true;

  coinSessionFinished = false;

  coinMachineStartTime = millis();

  resetCoinDetector();

  attachInterrupt(
    digitalPinToInterrupt(coinPin),
    coinISR,
    CHANGE
  );
  // ======================================
  // BUKA GATE
  // ======================================

  openGate();

  // ======================================
  // LOG
  // ======================================

  Serial.println(
    "[COIN ACCESS]"
  );

  Serial.print(
    "User: "
  );

  Serial.println(
    userId
  );

  Serial.println(
    "Gate: OPEN"
  );

  Serial.println(
    "Status: GRANTED"
  );

  Serial.println(
    "Timeout: 60 seconds"
  );

  // ======================================
  // RESPONSE
  // ======================================

  String json = "{";

  json +=
    "\"success\":true";

  json +=
    ",\"id\":\"";

  json +=
    userId;

  json += "\"";

  json +=
    ",\"gate\":\"OPEN\"";

  json +=
    ",\"message\":\"Mesin berhasil diaktifkan\"";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ========================================
// API SELESAI MENGGUNAKAN MESIN
// ========================================
//
// GET:
// /api/coin/access/finish?id=ABC123
//
// Hanya active user yang boleh menutup
// sesi.
// ========================================

void handleCoinAccessFinish() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  // ======================================
  // CEK ID
  // ======================================

  if (!server.hasArg("id")) {

    // Tetap paksa gate CLOSED
    closeGate();

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"ID tidak ada\",\"gate\":\"CLOSED\"}"
    );

    return;
  }

  String userId =
    server.arg("id");

  if (userId.length() == 0) {

    // Tetap paksa gate CLOSED
    closeGate();

    server.send(
      400,
      "application/json",
      "{\"success\":false,\"message\":\"ID tidak valid\",\"gate\":\"CLOSED\"}"
    );

    return;
  }

  Serial.println();
  Serial.println(
    "========================================"
  );

  Serial.println(
    "[COIN ACCESS] FINISH REQUEST"
  );

  Serial.print(
    "User: "
  );

  Serial.println(
    userId
  );

  // ======================================
  // PAKSA GATE CLOSED
  // ======================================
  //
  // PENTING:
  //
  // FINISH selalu memerintahkan gate CLOSED.
  // Jangan menunggu validasi session.
  // ======================================

  Serial.println(
    "[FINISH] FORCING GATE CLOSED"
  );

  closeGate();

  // ======================================
  // INVALIDASI SESSION
  // ======================================

  coinSessionFinished = true;

  // ======================================
  // HENTIKAN INTERRUPT COIN
  // ======================================

  detachInterrupt(
    digitalPinToInterrupt(coinPin)
  );

  // ======================================
  // RESET DETECTOR
  // ======================================

  resetCoinDetector();

  // ======================================
  // CEK APAKAH USER MEMANG ACTIVE USER
  // ======================================

  bool wasActiveUser =
    coinMachineActive &&
    activeCoinUserId == userId;

  // ======================================
  // AKHIRI SESSION
  // ======================================

  coinMachineActive = false;

  activeCoinUserId = "";

  coinMachineStartTime = 0;

  // ======================================
  // LOG
  // ======================================

  Serial.println(
    "[COIN ACCESS] Session invalidated."
  );

  Serial.println(
    "[COIN ACCESS] Detection disabled."
  );

  Serial.println(
    "[COIN ACCESS] Gate forced CLOSED."
  );

  Serial.println(
    "[COIN ACCESS] Session ended."
  );

  // ======================================
  // RESPONSE
  // ======================================

  String json = "{";

  json +=
    "\"success\":true";

  json +=
    ",\"id\":\"";

  json +=
    userId;

  json += "\"";

  json +=
    ",\"gate\":\"CLOSED\"";

  json +=
    ",\"active_user\":";

  json +=
    wasActiveUser
      ? "true"
      : "false";

  json +=
    ",\"message\":\"Penggunaan mesin selesai dan gate ditutup\"";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ========================================
// API /api/coin
// ========================================
//
// Mengambil koin terdepan.
//
// TIDAK menghapus koin.
//
// Sekarang response juga membawa user_id.
// ========================================

void handleCoinAPI() {

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  CoinData coin;

  if (
    !getCoinFromQueue(coin)
  ) {

    String json = "{";

    json +=
      "\"id\":\"\"";

    json +=
      ",\"value\":0";

    json +=
      ",\"user_id\":\"\"";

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
    "  ID      : "
  );

  Serial.println(
    coin.id
  );

  Serial.print(
    "  Value   : "
  );

  Serial.println(
    coin.value
  );

  Serial.print(
    "  User ID : "
  );

  Serial.println(
    coin.userId
  );

  // ======================================
  // JSON
  // ======================================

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

  json +=
    ",\"user_id\":\"";

  json +=
    coin.userId;

  json += "\"";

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
// ACK:
// - mencari koin
// - menghapus koin
// - queue berkurang
//
// ACK TIDAK bergantung pada sesi.
//
// Jika sesi aktif:
//     gate OPEN
//
// Jika timeout:
//     gate tetap CLOSED
// ========================================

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
//
// ENDPOINT INI HANYA MEMBACA STATE.
//
// TIDAK BOLEH:
// - mengubah coinStatus
// - mengubah queue
// - membuka gate
// - menutup gate
// - mengubah session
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

  String queueUsers[MAX_COIN_QUEUE];

  String currentCoinStatus;

  String currentGateStatus;

  bool currentMachineActive;

  String currentActiveUser;

  unsigned long currentStartTime;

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

    queueUsers[i] =
      coinQueue[i].userId;
  }

  currentCoinStatus =
    coinStatus;

  currentGateStatus =
    gateStatus;

  currentMachineActive =
    coinMachineActive;

  currentActiveUser =
    activeCoinUserId;

  currentStartTime =
    coinMachineStartTime;

  interrupts();

  // ======================================
  // HITUNG SISA WAKTU
  // ======================================
  //
  // Hanya membaca.
  //
  // Tidak mengubah state.
  // ======================================

  unsigned long remainingSeconds = 0;

  if (currentMachineActive) {

    unsigned long elapsed =
      millis() -
      currentStartTime;

    if (
      elapsed <
      COIN_MACHINE_DURATION
    ) {

      remainingSeconds =
        (
          COIN_MACHINE_DURATION -
          elapsed +
          999
        ) / 1000;

    } else {

      remainingSeconds =
        0;
    }
  }

  // ======================================
  // JSON
  // ======================================

  String json = "{";

  // Queue
  json +=
    "\"queue\":";

  json +=
    String(currentQueue);

  // Status
  json +=
    ",\"status\":\"";

  json +=
    currentCoinStatus;

  json += "\"";

  // Maximum queue
  json +=
    ",\"max_queue\":";

  json +=
    String(MAX_COIN_QUEUE);

  // Gate
  json +=
    ",\"gate\":\"";

  json +=
    currentGateStatus;

  json += "\"";

  // ======================================
  // MACHINE SESSION
  // ======================================

  json +=
    ",\"machine_active\":";

  json +=
    currentMachineActive
      ? "true"
      : "false";

  json +=
    ",\"active_user\":\"";

  json +=
    currentActiveUser;

  json += "\"";

  json +=
    ",\"remaining_seconds\":";

  json +=
    String(remainingSeconds);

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

    json +=
      ",\"user_id\":\"";

    json +=
      queueUsers[i];

    json += "\"";

    json += "}";
  }

  json += "]";

  json += "}";

  // ======================================
  // RESPONSE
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
  // SERIAL
  // ======================================

  Serial.begin(
    115200
  );

  delay(200);

  // ======================================
  // GERBANG
  // ======================================
  //
  // PENTING:
  //
  // Jangan gunakan openGate() di sini.
  //
  // Gate HARUS CLOSED saat startup.
  // ======================================
  Serial.print("esp32 di mulai");
  pinMode(
    GATE_PIN,
    OUTPUT
  );

  digitalWrite( 
    GATE_PIN,
    GATE_CLOSED
  );

  gateStatus =
    "CLOSED";

  Serial.println(
    "[GATE] Initial state: CLOSED"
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
// hapus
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
    "/api/coin/access",
    HTTP_GET,
    handleCoinAccess
  );

  server.on(
    "/api/coin/access/finish",
    HTTP_GET,
    handleCoinAccessFinish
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
    "  /api/coin/access?id=USER_ID&gate=OPEN"
  );

  Serial.println(
    "  /api/coin/access/finish?id=USER_ID"
  );

  Serial.println(
    "  /api/status"
  );

  // ======================================
  // INTERRUPT
  // ======================================

  Serial.println();

  Serial.println(
    "[READY] ESP32 siap."
  );

  Serial.println(
    "[GATE] CLOSED"
  );

  Serial.println(
    "[COIN ACCESS] Waiting for user..."
  );
  Serial.print("selesai setup");
}

// ========================================
// LOOP
// ========================================

void loop() {
  Serial.print("masuk loop");
  // ======================================
  // HTTP SERVER
  // ======================================

  server.handleClient();

  // ======================================
  // CEK TIMEOUT
  // ======================================
  //
  // Ini harus selalu dijalankan.
  //
  // Timeout tidak menghapus queue.
  // Timeout tidak menghentikan ACK.
  // ======================================

  checkCoinMachineTimeout();

  static bool doing =
    false;

  static uint32_t
    readyMessageTime = 0;

  // ======================================
  // MENUNGGU KOIN
  // ======================================

  if (!doing) {

    // ====================================
    // HANYA BOLEH DETEKSI KOIN SAAT
    // SESI USER AKTIF
    // ====================================

    if (
      coinMachineActive
    ) {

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

        // ==================================
        // CEK LAGI SESSION
        // ==================================

        if (
          !coinMachineActive
        ) {

          noInterrupts();

          signalChanged =
            false;

          interrupts();

          return;
        }

        doing =
          true;

        coinStatus =
          "DETECTING";

        // ==================================
        // TUTUP GATE SEGERA
        // ==================================
        //
        // Ini adalah gate CLOSE sementara
        // agar koin berikutnya tidak masuk
        // bersamaan.
        // ==================================

        closeGate();
        Serial.println("ini gate");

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

        Serial.print(
          "[DOING] User: "
        );

        Serial.println(
          activeCoinUserId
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

    } else {

      // ==================================
      // TIDAK ADA SESI
      // ==================================
      //
      // Pastikan gate tetap CLOSED.
      //
      // Tidak menggunakan openGate().
      // ==================================

      if (
        gateStatus !=
        "CLOSED"
      ) {

        closeGate();
      }

      noInterrupts();

      bool changed =
        signalChanged;

      interrupts();

      // ==================================
      // Jika ada pulsa ketika tidak ada
      // sesi, abaikan.
      // ==================================

      if (changed) {

        resetCoinDetector();

        Serial.println(
          "[COIN] Signal diabaikan: tidak ada sesi user aktif."
        );
      }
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
    // CEK APAKAH SESI MASIH VALID
    // ====================================
    //
    // Bisa terjadi:
    //
    // doing = true
    // ↓
    // user menekan FINISH
    // ↓
    // coinMachineActive = false
    // ↓
    // proses deteksi masih berada di sini
    //
    // Maka proses lama harus dihentikan.
    // ====================================

    if (
      !coinMachineActive ||
      coinSessionFinished
    ) {

      Serial.println();
      Serial.println(
        "[DOING] Session sudah selesai."
      );

      Serial.println(
        "[DOING] Membatalkan deteksi lama."
      );

      // ------------------------------------
      // HENTIKAN PROSES
      // ------------------------------------

      doing =
        false;

      // ------------------------------------
      // RESET BUFFER
      // ------------------------------------

      // ------------------------------------
      // RESET BUFFER
      // ------------------------------------

      resetCoinDetector();

      // ------------------------------------
      // PASTIKAN GATE TERTUTUP
      // ------------------------------------

      closeGate();

      Serial.println(
        "[DOING] Detection cancelled."
      );

      // ------------------------------------
      // JANGAN LANJUTKAN PROCESS COINS
      // ------------------------------------

      return;
    }

    // ====================================
    // TIMEOUT DETEKSI 300ms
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

      Serial.print(
        "User       : "
      );

      Serial.println(
        activeCoinUserId
      );

      // ==================================
      // MASUKKAN KOIN KE ANTREAN
      // ==================================
      //
      // User ID activeCoinUserId otomatis
      // disimpan pada setiap CoinData.
      // ==================================

      // ======================================
      // VALIDASI FINAL SEBELUM MEMASUKKAN KOIN
      // ======================================
      //
      // Ini adalah pemeriksaan terakhir.
      //
      // Walaupun sebelumnya sesi masih aktif,
      // kita cek lagi tepat sebelum data pulsa
      // dimasukkan ke queue.
      // ======================================

      if (
        coinMachineActive &&
        !coinSessionFinished &&
        activeCoinUserId.length() > 0
      ) {

        processCoins(
          totalFalling
        );

      } else {

        Serial.println();
        Serial.println(
          "[QUEUE] HASIL DETEKSI DIBATALKAN."
        );

        Serial.println(
          "[QUEUE] Session tidak valid."
        );

        Serial.println(
          "[QUEUE] Tidak ada koin yang dimasukkan."
        );

        closeGate();
      }
      // ==================================
      // UPDATE STATUS
      // ==================================

      noInterrupts();

      if (
        queueCount >=
        MAX_COIN_QUEUE
      ) {

        coinStatus =
          "QUEUE_FULL";

      } else {

        coinStatus =
          "READY";
      }

      interrupts();

      // ==================================
      // RESET DATA DETEKSI
      // ==================================

      resetCoinDetector();

      readyMessageTime =
        millis();
    }
  }
}