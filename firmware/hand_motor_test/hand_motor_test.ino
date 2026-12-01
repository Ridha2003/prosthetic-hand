// TEST MOTEURS DE LA MAIN (5 servos, sans capteur EMG)
// Cycle automatique : chaque doigt se ferme puis s'ouvre, un par un,
// ensuite les 5 doigts ensemble. Serial Monitor @115200 pour suivre le test.
// Commandes (Serial Monitor) : 'o' = tout ouvrir, 'f' = tout fermer,
// '1'..'5' = bouger un doigt, 'a' = reprendre le cycle automatique.
#include <Servo.h>

const uint8_t N = 5;
const uint8_t PINS[N]    = {4, 7, 8, 9, 10};
const char* NAMES[N]     = {"D4", "D7", "D8", "D9", "D10"};
const int OPEN_ANGLE[N]  = {180, 180, 180, 180, 180};
const int CLOSE_ANGLE[N] = {0,   0,   0,   0,   0};
const uint8_t STEP_DEG = 2;
const uint8_t STEP_MS  = 10;

Servo fingers[N];
int current[N];
bool autoMode = true;

void moveTo(uint8_t i, int target) {            // mouvement doux d'un doigt
  while (current[i] != target) {
    if (current[i] < target) current[i] = min(current[i] + STEP_DEG, target);
    else                     current[i] = max(current[i] - STEP_DEG, target);
    fingers[i].write(current[i]);
    delay(STEP_MS);
  }
}

void moveAll(bool close) {                      // les 5 doigts en même temps
  bool done = false;
  while (!done) {
    done = true;
    for (uint8_t i = 0; i < N; i++) {
      int target = close ? CLOSE_ANGLE[i] : OPEN_ANGLE[i];
      if (current[i] < target)      current[i] = min(current[i] + STEP_DEG, target);
      else if (current[i] > target) current[i] = max(current[i] - STEP_DEG, target);
      if (current[i] != target) done = false;
      fingers[i].write(current[i]);
    }
    delay(STEP_MS);
  }
}

void testFinger(uint8_t i) {
  Serial.print(F("Doigt ")); Serial.print(i + 1);
  Serial.print(F(" (")); Serial.print(NAMES[i]); Serial.println(F(") : fermer / ouvrir"));
  moveTo(i, CLOSE_ANGLE[i]);
  delay(400);
  moveTo(i, OPEN_ANGLE[i]);
  delay(400);
}

void handleSerial() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == 'o')      { autoMode = false; Serial.println(F("Tout ouvrir")); moveAll(false); }
  else if (c == 'f') { autoMode = false; Serial.println(F("Tout fermer")); moveAll(true); }
  else if (c >= '1' && c <= '5') { autoMode = false; testFinger(c - '1'); }
  else if (c == 'a') { autoMode = true;  Serial.println(F("Cycle automatique")); }
}

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < N; i++) {
    current[i] = OPEN_ANGLE[i];
    fingers[i].attach(PINS[i]);
    fingers[i].write(current[i]);
    delay(300);                                 // démarrer un servo à la fois
  }
  Serial.println(F("# TEST MOTEURS MAIN - o/f/1-5/a"));
}

void loop() {
  handleSerial();
  if (!autoMode) return;

  for (uint8_t i = 0; i < N && autoMode; i++) {
    testFinger(i);
    handleSerial();
  }
  if (!autoMode) return;

  Serial.println(F("Les 5 doigts : fermer"));
  moveAll(true);
  delay(800);
  Serial.println(F("Les 5 doigts : ouvrir"));
  moveAll(false);
  delay(1500);
}
