#define LED_PIN 22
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
// FUNGSI TAMPILKAN RUPIAH
// ===============================

void printRupiah(int value) {

  Serial.print("Rp ");

  if (value >= 1000) {

    Serial.print(value / 1000);
    Serial.print(".");

    int remainder = value % 1000;

    if (remainder < 100) {
      Serial.print("0");
    }

    if (remainder < 10) {
      Serial.print("0");
    }

    Serial.println(remainder);

  }
  else {

    Serial.println(value);
  }
}

// ===============================
// FUNGSI PROSES BEBERAPA KOIN
// ===============================

void processCoins(int totalFalling) {

  // Falling adalah acuan MUTLAK nilai koin
  int remaining = totalFalling;

  Serial.println();
  Serial.println("========== COIN DETECTED ==========");

  // ==========================================
  // Rp 1.000 = 10 FALLING
  // ==========================================

  while (remaining >= 10) {

    Serial.print("Anda baru saja memasukkan ");
    printRupiah(1000);

    remaining -= 10;
  }

  // ==========================================
  // Rp 500 = 5 FALLING
  // ==========================================

  while (remaining >= 5) {

    Serial.print("Anda baru saja memasukkan ");
    printRupiah(500);

    remaining -= 5;
  }

  // ==========================================
  // Rp 200 = 2 FALLING
  // ==========================================

  while (remaining >= 2) {

    Serial.print("Anda baru saja memasukkan ");
    printRupiah(200);

    remaining -= 2;
  }

  // ==========================================
  // Rp 100 = 1 FALLING
  // ==========================================

  while (remaining >= 1) {

    Serial.print("Anda baru saja memasukkan ");
    printRupiah(100);

    remaining -= 1;
  }

  Serial.println("===================================");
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
// SETUP
// ===============================

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  Serial.begin(115200);

  pinMode(coinPin, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(coinPin),
    coinISR,
    CHANGE
  );

  Serial.println();
  Serial.println("==============================");
  Serial.println("       WIFI COIN TESTER");
  Serial.println("==============================");
  Serial.println();

  Serial.println("[READY] Waiting for signal...");
}

// ===============================
// LOOP
// ===============================

void loop() {
  digitalWrite(LED_PIN, HIGH);
  static bool doing = false;
  static uint32_t readyMessageTime = 0;

  // ==========================================
  // MODE READY
  // ==========================================

  if (!doing) {

    // Tampilkan READY setiap 1 detik
    if (millis() - readyMessageTime >= 1000) {

      Serial.println("[READY] Waiting for signal...");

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

      Serial.println();
      Serial.println("********************************");
      Serial.println("[DOING] Signal detected!");
      Serial.println("********************************");

      Serial.println();
      Serial.println("Monitoring signal...");
      Serial.println();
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

      Serial.println();
      Serial.println("================================");
      Serial.println("[FINISHED]");
      Serial.println("================================");

      Serial.print("Tidak ada perubahan selama ");
      Serial.print(NO_CHANGE_TIMEOUT_MS);
      Serial.println(" ms.");

      Serial.println();
      Serial.println("========== HASIL ==========");

      Serial.print("Total Edge : ");
      Serial.println(totalEdges);

      Serial.print("Falling    : ");
      Serial.println(totalFalling);

      Serial.print("Rising     : ");
      Serial.println(totalRising);

      // ==========================================
      // VALIDASI RISING vs FALLING
      // ==========================================

      Serial.println();
      Serial.println("========== SIGNAL VALIDATION ==========");

      if (totalRising == totalFalling) {

        Serial.println("[OK] Rising dan falling selaras.");

      }
      else {

        Serial.println("[WARNING] Rising dan falling tidak selaras!");
        Serial.println("[WARNING] Terdeteksi ketidakstabilan pada sinyal Rising.");
        Serial.println("[INFO] Falling tetap digunakan sebagai acuan mutlak nilai koin.");

        Serial.print("[INFO] Selisih Falling dan Rising: ");

        if (totalFalling > totalRising) {
          Serial.println(totalFalling - totalRising);
        }
        else {
          Serial.println(totalRising - totalFalling);
        }
      }

      Serial.println("=======================================");

      // ==========================================
      // PROSES SEMUA KOIN
      // FALLING = ACUAN MUTLAK
      // ==========================================

      processCoins(totalFalling);

      // ==========================================
      // TAMPILKAN URUTAN SIGNAL
      // ==========================================

      Serial.println();
      Serial.println("========== EDGE SEQUENCE ==========");

      noInterrupts();

      for (int i = 0; i < edgeCount; i++) {

        Serial.print(i + 1);
        Serial.print(". ");

        if (events[i].type == 'F') {
          Serial.print("FALLING");
        }
        else {
          Serial.print("RISING ");
        }

        Serial.print("  @ ");
        Serial.print(events[i].time);
        Serial.println(" ms");
      }

      interrupts();

      // ==========================================
      // GAMBAR BENTUK SINYAL
      // ==========================================

      Serial.println();
      Serial.println("========== WAVEFORM ==========");

      Serial.println(
        "HIGH  ────────┐      ┌───────┐      ┌───────"
      );

      Serial.println(
        "              │      │       │      │"
      );

      Serial.println(
        "LOW   ────────└──────┘       └──────┘"
      );

      Serial.println();
      Serial.println("Edge:");

      noInterrupts();

      for (int i = 0; i < edgeCount; i++) {

        if (events[i].type == 'F') {
          Serial.print("↓");
        }
        else {
          Serial.print("↑");
        }

        if (i < edgeCount - 1) {
          Serial.print("────");
        }
      }

      Serial.println();

      Serial.print("F = Falling, R = Rising");

      interrupts();

      Serial.println();
      Serial.println();
      Serial.println("================================");
      Serial.println("Returning to READY...");
      Serial.println("================================");
      Serial.println();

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