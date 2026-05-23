# Arduino Radar — HC-SR04 Ultrasonic Proximity Sensor

A proximity radar project for the Arduino Uno using the HC-SR04 ultrasonic sensor. Detects objects within a configurable range and outputs **DETECTED** (red) or **CLEAR** (green) status — with an optional OLED display variant and a browser-based radar simulator.

---

## Demo

Open `simulator/index.html` in any browser to see the live radar visualizer. No Arduino needed.

---

## Hardware Required

| Component | Qty |
|---|---|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| Jumper wires | 4 |
| *(Optional)* SSD1306 OLED 128×64 (I2C) | 1 |

---

## Wiring

### Basic (Serial output only)

```
HC-SR04 VCC  → Arduino 5V
HC-SR04 GND  → Arduino GND
HC-SR04 TRIG → Arduino Pin 9
HC-SR04 ECHO → Arduino Pin 10
```

### With OLED Display (SSD1306 I2C)

```
OLED VCC → Arduino 3.3V or 5V
OLED GND → Arduino GND
OLED SDA → Arduino A4
OLED SCL → Arduino A5
```

---

## Project Structure

```
arduino-radar/
├── src/
│   ├── radar.ino          # Basic sketch — Serial output only
│   └── radar_oled.ino     # With SSD1306 OLED display
├── simulator/
│   └── index.html         # Browser-based radar visualizer
├── docs/
│   └── wiring_diagram.md  # Wiring reference
└── README.md
```

---

## Uploading

1. Open `src/radar.ino` in the [Arduino IDE](https://www.arduino.cc/en/software)
2. Select **Tools → Board → Arduino Uno**
3. Select the correct **Port**
4. Click **Upload**
5. Open **Serial Monitor** at **9600 baud** to see output

---

## Serial Output Format

```
=== RADAR SYSTEM ONLINE ===
Threshold: 30 cm
---------------------------
DIST:45 STATUS:CLEAR
DIST:28 STATUS:DETECTED
DIST:25 STATUS:DETECTED
DIST:51 STATUS:CLEAR
```

---

## Configuration

Edit these constants at the top of `radar.ino`:

```cpp
const int TRIG_PIN = 9;            // TRIG pin
const int ECHO_PIN = 10;           // ECHO pin
const int DETECTION_RANGE_CM = 30; // Detection threshold (cm)
```

---

## Libraries (OLED variant only)

Install via Arduino IDE → **Sketch → Include Library → Manage Libraries**:

- `Adafruit SSD1306`
- `Adafruit GFX Library`

---

## How It Works

The HC-SR04 sends a 40kHz ultrasonic pulse via the TRIG pin. When the pulse bounces off an object and returns, the ECHO pin goes HIGH for a duration proportional to the distance.

```
Distance (cm) = (pulse duration in µs × 0.0343) / 2
```

The `/2` accounts for the round-trip (out and back). If no echo is received within 30ms, the object is considered out of range.

---

## License

MIT — free to use, modify, and share.
