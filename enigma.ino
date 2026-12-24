#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int POT_PINS[3] = {34, 35, 32}; // Rotor 0, 1, 2 starting offsets

// Classic Enigma-style wirings (A-Z)
const char* ROTOR_WIRING[3] = {
  "EKMFLGDQVZNTOWYHXUSPAIBRCJ", // Rotor I
  "AJDKSIRUXBLHWTMCQGZNPYFVOE", // Rotor II
  "BDFHJLCPRTXVZNYEIWGAKMUSQO"  // Rotor III
};
const char NOTCH[3] = {'Q', 'E', 'V'};
const char* REFLECTOR_B = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

int pos[3] = {0, 0, 0};
char lastIn = '-';
char lastOut = '-';

int mod26(int x) {
  int r = x % 26;
  return (r < 0) ? r + 26 : r;
}

int forwardRotor(int r, int c) {
  int contact = mod26(c + pos[r]);
  char wired = ROTOR_WIRING[r][contact];
  return mod26((wired - 'A') - pos[r]);
}

int backwardRotor(int r, int c) {
  int contact = mod26(c + pos[r]);
  char target = 'A' + contact;
  int idx = 0;
  for (int i = 0; i < 26; i++) {
    if (ROTOR_WIRING[r][i] == target) {
      idx = i;
      break;
    }
  }
  return mod26(idx - pos[r]);
}

void stepRotors() {
  bool r0AtNotch = (('A' + pos[0]) == NOTCH[0]);
  bool r1AtNotch = (('A' + pos[1]) == NOTCH[1]);

  if (r1AtNotch) {
    pos[2] = mod26(pos[2] + 1);
    pos[1] = mod26(pos[1] + 1);
  } else if (r0AtNotch) {
    pos[1] = mod26(pos[1] + 1);
  }
  pos[0] = mod26(pos[0] + 1);
}

char encryptChar(char ch) {
  if (ch >= 'a' && ch <= 'z') ch = ch - 'a' + 'A';
  if (ch < 'A' || ch > 'Z') return ch;

  stepRotors();

  int c = ch - 'A';
  c = forwardRotor(0, c);
  c = forwardRotor(1, c);
  c = forwardRotor(2, c);

  c = REFLECTOR_B[c] - 'A';

  c = backwardRotor(2, c);
  c = backwardRotor(1, c);
  c = backwardRotor(0, c);

  return 'A' + c;
}

void syncPotsIfIdle() {
  if (Serial.available() > 0) return;
  for (int i = 0; i < 3; i++) {
    int raw = analogRead(POT_PINS[i]); // 0..4095
    pos[i] = (raw * 26) / 4096;
  }
}

void renderOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("ENIGMA 3-ROTOR");

  display.setCursor(0, 16);
  display.print("Pos: ");
  display.print((char)('A' + pos[2]));
  display.print(" ");
  display.print((char)('A' + pos[1]));
  display.print(" ");
  display.print((char)('A' + pos[0]));

  display.setTextSize(2);
  display.setCursor(0, 36);
  display.print(lastIn);
  display.print(" -> ");
  display.print(lastOut);

  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  for (int i = 0; i < 3; i++) {
    pinMode(POT_PINS[i], INPUT);
  }

  syncPotsIfIdle();
  renderOLED();
  Serial.println("Type A-Z text to encrypt/decrypt. Send '!' to reset from pots.");
}

void loop() {
  syncPotsIfIdle();

  while (Serial.available() > 0) {
    char ch = Serial.read();
    if (ch == '\r' || ch == '\n') continue;

    if (ch == '!') {
      for (int i = 0; i < 3; i++) pos[i] = (analogRead(POT_PINS[i]) * 26) / 4096;
      Serial.println("\n[Rotors synced to pots]");
      renderOLED();
      continue;
    }

    char out = encryptChar(ch);
    lastIn = ch;
    lastOut = out;
    Serial.print(out);
    renderOLED();
  }

  delay(80);
}
