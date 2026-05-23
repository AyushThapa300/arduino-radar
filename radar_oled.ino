// =============================================
// Arduino Radar - HC-SR04 + SSD1306 OLED Display
// Requires: Adafruit SSD1306 library
//           Adafruit GFX library
//
// Additional Wiring (I2C OLED):
//   OLED VCC → Arduino 3.3V or 5V
//   OLED GND → Arduino GND
//   OLED SDA → Arduino A4
//   OLED SCL → Arduino A5
// =============================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int DETECTION_RANGE_CM = 30;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(20, 20);
  display.println("RADAR SYSTEM ONLINE");
  display.display();
  delay(1500);
}

void loop() {
  long duration;
  int distanceCm;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  distanceCm = duration * 0.0343 / 2;
  if (duration == 0) distanceCm = 999;

  bool objectDetected = (distanceCm > 0 && distanceCm <= DETECTION_RANGE_CM);

  display.clearDisplay();

  if (objectDetected) {
    // Flash white screen border for urgency
    display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(20, 8);
    display.println("DETECTED");
    display.setTextSize(1);
    display.setCursor(35, 40);
    display.print("Dist: ");
    display.print(distanceCm);
    display.println(" cm");
    display.setCursor(20, 52);
    display.print("Limit: ");
    display.print(DETECTION_RANGE_CM);
    display.println(" cm");
  } else {
    display.setTextSize(2);
    display.setCursor(30, 8);
    display.println("CLEAR");
    display.setTextSize(1);
    if (distanceCm < 999) {
      display.setCursor(35, 40);
      display.print("Dist: ");
      display.print(distanceCm);
      display.println(" cm");
    } else {
      display.setCursor(25, 40);
      display.println("Out of range");
    }
  }

  display.display();

  // Also output to Serial
  Serial.print("DIST:");
  Serial.print(distanceCm);
  Serial.println(objectDetected ? " STATUS:DETECTED" : " STATUS:CLEAR");

  delay(100);
}
