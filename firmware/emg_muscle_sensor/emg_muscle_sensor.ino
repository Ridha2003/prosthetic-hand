// Muscle Sensor v3 (+Vs/-Vs/GND/SIG) - Arduino Nano
// SIG -> 10k -> A3, A3 -> 10k -> GND (1:2 divider). Serial Plotter @115200. 'c' = recalibrate

const uint8_t PIN_SIG = A3;
const uint32_t TS_US = 2000;              // 500 Hz loop

const float ALPHA = 0.15f;                // smoothing (~12 Hz), adds ~15 ms lag
const float ON_FRAC = 0.30f;              // activation threshold (fraction of MVC range)
const float OFF_FRAC = 0.18f;             // release threshold (hysteresis)
const uint16_t DEBOUNCE_MS = 40;
const int CLIP_ADC = 880;                 // ~4.3 V at A3 (~8.6 V at SIG, 1:2 divider) -> gain too high

float sig = 0, baseline = 0, mvc = 100, level = 0;
bool active = false, clipped = false;
uint32_t tChange = 0, tNext = 0;

int readOversampled() {                   // 4x averaging cuts ADC noise
  int s = 0;
  for (int i = 0; i < 4; i++) s += analogRead(PIN_SIG);
  return s >> 2;
}

void waitTick() {
  while ((int32_t)(micros() - tNext) < 0) {}
  tNext += TS_US;
}

uint8_t clipCount = 0;
const uint8_t CLIP_SAMPLES = 25;          // 25 samples at 500 Hz = 50 ms of sustained saturation

void updateSig() {
  int raw = readOversampled();
  clipCount = (raw >= CLIP_ADC) ? min(clipCount + 1, 255) : 0;
  clipped = clipCount >= CLIP_SAMPLES;    // single-sample spikes are ignored
  sig += ALPHA * (raw - sig);
}

void calibrate() {
  Serial.println(F("# Relax muscle..."));
  for (int i = 0; i < 250; i++) { waitTick(); updateSig(); }    // settle
  float sum = 0, sq = 0; int n = 1000;                          // 2 s at 500 Hz
  for (int i = 0; i < n; i++) { waitTick(); updateSig(); sum += sig; sq += sig * sig; }
  float mean = sum / n, sd = sqrtf(max(sq / n - mean * mean, 0.0f));
  baseline = mean + 3 * sd;
  Serial.println(F("# Contract MAX for 2 s..."));
  float peak = 0;
  for (int i = 0; i < 1000; i++) { waitTick(); updateSig(); if (sig > peak) peak = sig; }
  mvc = max(peak, baseline + 20.0f);
  Serial.print(F("# baseline=")); Serial.print(baseline);
  Serial.print(F(" mvc=")); Serial.println(mvc);
  active = false;
}

void setup() {
  Serial.begin(115200);
  analogReference(DEFAULT);               // 5 V reference
  analogRead(PIN_SIG);
  delay(1000);
  tNext = micros() + TS_US;
  calibrate();
}

void loop() {
  static uint32_t tPrint = 0;
  waitTick();
  updateSig();

  level = constrain((sig - baseline) / (mvc - baseline), 0.0f, 1.0f);   // 0..1 proportional

  // A saturated signal means a very strong contraction, so Active stays on.
  // The Clipping line is only a warning that the gain pot is set too high.
  bool want = active ? (level > OFF_FRAC) : (level > ON_FRAC);
  if (want != active && millis() - tChange > DEBOUNCE_MS) { active = want; tChange = millis(); }

  if (millis() - tPrint >= 10) {          // 100 Hz output
    tPrint = millis();
    Serial.print(F("Signal:"));    Serial.print(sig, 1); Serial.print(',');
    Serial.print(F("Threshold:")); Serial.print(baseline + ON_FRAC * (mvc - baseline), 1); Serial.print(',');
    Serial.print(F("Active:"));    Serial.print(active ? 300 : 0); Serial.print(',');
    Serial.print(F("Clipping:"));  Serial.println(clipped ? 1023 : 0);
  }
  if (Serial.available() && Serial.read() == 'c') calibrate();
}
