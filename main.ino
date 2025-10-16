#include <Keypad.h>

// ===== Keypad config =====
const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
// Your wiring
byte rowPins[ROWS] = {32, 33, 25, 26};
byte colPins[COLS] = {27, 14, 12, 13};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ===== Relay & lock settings =====
const int RELAY_PIN = 22;

// CHANGE THIS to match your module:
// - LOW for most Cytron 5V relay boards (LOW = ON)
// - HIGH for high-trigger boards (HIGH = ON)
const int RELAY_ACTIVE_LEVEL = LOW;

const unsigned long UNLOCK_MS = 5000;  // auto re-lock after 5s

// ===== Password handling =====
String inputPassword = "";
const String correctPassword = "2580";

// ===== State =====
bool lockIsOn = true;                 // true = locked (relay OFF for LOW-trigger)
unsigned long relockAtMs = 0;         // when to re-lock (0 = no timer running)

// ---------- Helpers ----------
void relayOff() {                     // de-energize relay
  digitalWrite(RELAY_PIN, !RELAY_ACTIVE_LEVEL);
}
void relayOn() {                      // energize relay
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LEVEL);
}

void lockDoor() {
  relayOff();
  lockIsOn = true;
  relockAtMs = 0;
  Serial.println("Pintu dikunci!");
}

void unlockDoor() {
  relayOn();
  lockIsOn = false;
  relockAtMs = millis() + UNLOCK_MS;  // schedule auto re-lock
  Serial.println("Pintu dibuka!");
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  // Start locked
  lockDoor();
  Serial.println("Sila masukkan password (4 digit). Tekan A untuk kunci semula, # untuk reset input.");
}

// ---------- Loop ----------
void loop() {
  // Keypad handling
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key: "); Serial.println(key);

    if (key == 'A') {
      // manual lock
      lockDoor();
      inputPassword = "";
    } else if (key == '#') {
      // clear entry
      inputPassword = "";
      Serial.println("Password reset.");
    } else if (key >= '0' && key <= '9') {
      // only accept digits for the 4-digit code
      inputPassword += key;

      if (inputPassword.length() == 4) {
        if (inputPassword == correctPassword) {
          unlockDoor();
        } else {
          Serial.println("Password salah!");
        }
        inputPassword = ""; // reset regardless
      }
    }
  }

  // Auto re-lock timer (non-blocking)
  if (!lockIsOn && relockAtMs && millis() >= relockAtMs) {
    lockDoor();
  }
}
