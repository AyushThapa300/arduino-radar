// =============================================
// Arduino Radar - HC-SR04 Ultrasonic Sensor
// Author: Ayush
// Repository: arduino-radar
//
// Wiring:
//   HC-SR04 VCC  → Arduino 5V
//   HC-SR04 GND  → Arduino GND
//   HC-SR04 TRIG → Arduino Pin 9
//   HC-SR04 ECHO → Arduino Pin 10
//
// Serial output format (9600 baud):
//   DIST:<cm> STATUS:CLEAR
//   DIST:<cm> STATUS:DETECTED
// =============================================

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;

// Detection threshold in centimeters
const int DETECTION_RANGE_CM = 30;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("=== RADAR SYSTEM ONLINE ===");
  Serial.print("Threshold: ");
  Serial.print(DETECTION_RANGE_CM);
  Serial.println(" cm");
  Serial.println("---------------------------");
}

void loop() {
  long duration;
  int distanceCm;

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo with 30ms timeout
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // Calculate distance: speed of sound = 0.0343 cm/µs
  // Distance = (duration / 2) * 0.0343
  distanceCm = duration * 0.0343 / 2;

  // Handle timeout (no echo = out of range)
  if (duration == 0) {
    distanceCm = 999;
  }

  // Print result to Serial Monitor
  Serial.print("DIST:");
  Serial.print(distanceCm);

  if (distanceCm > 0 && distanceCm <= DETECTION_RANGE_CM) {
    Serial.println(" STATUS:DETECTED");
  } else {
    Serial.println(" STATUS:CLEAR");
  }

  delay(100); // 10 readings per second
}
