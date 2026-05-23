# Wiring Diagram

## Basic Setup (Serial Monitor)

```
Arduino Uno          HC-SR04
-----------          -------
5V          ──────►  VCC
GND         ──────►  GND
Pin 9       ──────►  TRIG
Pin 10      ◄──────  ECHO
```

## With OLED Display (SSD1306 I2C)

```
Arduino Uno          HC-SR04         SSD1306 OLED
-----------          -------         ------------
5V          ──┬────► VCC     ┌─────► VCC
              │              │
GND         ──┼────► GND     ├─────► GND
              │              │
Pin 9       ──┼────► TRIG    │
              │              │
Pin 10      ◄─┘  ECHO        │
                              │
A4 (SDA)    ─────────────────┼────► SDA
A5 (SCL)    ──────────────────────► SCL
```

## Notes

- The HC-SR04 operates at **5V logic** — safe to use directly with Arduino Uno.
- The SSD1306 OLED typically accepts both 3.3V and 5V on VCC (check your module's datasheet).
- I2C default address for SSD1306 is `0x3C`. If it doesn't work, try `0x3D`.
- Keep TRIG and ECHO wires short to avoid interference with the ultrasonic pulse.
