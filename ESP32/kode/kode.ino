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

      Serial.println("HIGH  ────────┐      ┌───────┐      ┌───────");
      Serial.println("              │      │       │      │");
      Serial.println("LOW   ────────└──────┘       └──────┘");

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