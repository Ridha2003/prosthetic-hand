// TEST D'UN SEUL MOTEUR (servo)
// Change SERVO_PIN pour tester un autre doigt (4, 7, 8, 9 ou 10).
// Au démarrage : balayage doux 0 -> 180 -> 0 en continu.
// Serial Monitor @115200 : tape un angle (0-180) + Entrée pour bloquer le servo
// à cet angle, ou 's' pour relancer le balayage.
#include <Servo.h>

const uint8_t SERVO_PIN = 4;
const uint8_t STEP_DEG = 2;
const uint8_t STEP_MS  = 15;

Servo s1;
int pos = 90;
int dir = 1;
bool sweeping = true;

void setup() {
  Serial.begin(115200);
  s1.attach(SERVO_PIN);
  s1.write(pos);
  Serial.print(F("# TEST SERVO sur D")); Serial.println(SERVO_PIN);
  Serial.println(F("# Tape un angle 0-180, ou 's' pour balayer"));
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line == "s") {
      sweeping = true;
      Serial.println(F("Balayage"));
    } else if (line.length() > 0) {
      int a = constrain(line.toInt(), 0, 180);
      sweeping = false;
      pos = a;
      s1.write(pos);
      Serial.print(F("Angle : ")); Serial.println(pos);
    }
  }

  if (sweeping) {
    pos += dir * STEP_DEG;
    if (pos >= 180) { pos = 180; dir = -1; }
    if (pos <= 0)   { pos = 0;   dir = 1; }
    s1.write(pos);
    delay(STEP_MS);
  }
}
