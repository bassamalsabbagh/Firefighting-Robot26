# Firefighting Robot 26

**I wrote the ESP32 firmware in this repo (not the PCB). 4th of 17 teams, IEEE HTU RAS (Apr 2026).**

ESP32 firefighting robot controlled with a PS4 controller over Bluetooth. It has a manual drive mode and an automatic line-following mode that stops at red/green color markers.

Built with PlatformIO (Arduino framework, `esp32dev` board).

## Controls

| Button | Action |
|---|---|
| Triangle | Switch between **MANUAL** and **AUTO** mode |
| D-pad Up / Down | Drive forward / backward (manual) |
| D-pad Left / Right | Turn left / right in place (manual) |
| Square (hold) | Fan on (manual) |

In **AUTO** mode the fan stays on and the robot follows the line using two IR sensors. When the TCS34725 color sensor sees red or green, the robot stops for 0.5 s, then drives forward to get past the marker and keeps following the line.

If the controller disconnects, all motors and the fan stop.

## Wiring (ESP32 GPIO)

| Part | Pins |
|---|---|
| Front-right motor | IN1 = 16, IN2 = 17 |
| Front-left motor | IN3 = 19, IN4 = 18 |
| Back-right motor | IN1 = 13, IN2 = 25 |
| Back-left motor | IN3 = 14, IN4 = 27 |
| Left / right IR line sensor | 36 / 39 |
| Fan driver | A = 4, B = 33 |
| TCS34725 color sensor | I2C: SDA = 21, SCL = 22 |

## Setup

1. Find your ESP32's Bluetooth MAC: flash the sketch in [`tools/get_bt_mac.cpp.txt`](tools/get_bt_mac.cpp.txt) and read it from the serial monitor (115200 baud).
2. Pair the PS4 controller to that MAC (for example with SixaxisPairTool).
3. Put the MAC in `PS4.begin("...")` in [`src/main.cpp`](src/main.cpp).
4. Build and upload: `pio run -t upload`.

## Libraries

Installed automatically by PlatformIO (see `platformio.ini`):

- [PS4-esp32](https://github.com/aed3/PS4-esp32)
- Adafruit TCS34725
- Adafruit BusIO
