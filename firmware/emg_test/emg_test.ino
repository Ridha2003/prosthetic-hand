// === CONFIGURATION ===
const int sensorPin = A0;         // Analog pin where the sensor is connected
const float alpha = 0.1;          // Smoothing factor: 0.1 = smooth, 0.5 = faster response

// === VARIABLES ===
float filteredValue = 0.0;        // Stores the filtered output

void setup() {
  Serial.begin(9600);             // Start serial communication
  filteredValue = analogRead(sensorPin);  // Initialize filter with first reading
}

void loop() {
  int rawValue = analogRead(sensorPin);  // Read sensor input (0–1023)
  
  // Apply low-pass filter (Exponential Moving Average)
  filteredValue = alpha * rawValue + (1 - alpha) * filteredValue;

  // Output the filtered value to Serial Plotter
  Serial.println((int)filteredValue);     // Cast to int for better display
  delay(300);                              // Control update rate (~100 Hz)
}
