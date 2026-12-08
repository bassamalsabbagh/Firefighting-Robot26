#pragma once

#include <Arduino.h>

// ================= PINS (ESP32 GPIO) =================
// Each motor has two direction inputs on its H-bridge driver.
constexpr uint8_t FR_IN1 = 16;  // front right
constexpr uint8_t FR_IN2 = 17;
constexpr uint8_t FL_IN3 = 19;  // front left
constexpr uint8_t FL_IN4 = 18;
constexpr uint8_t BR_IN1 = 13;  // back right
constexpr uint8_t BR_IN2 = 25;
constexpr uint8_t BL_IN3 = 14;  // back left
constexpr uint8_t BL_IN4 = 27;

constexpr uint8_t LEFT_SENSOR = 36;   // IR line sensors (input-only pins)
constexpr uint8_t RIGHT_SENSOR = 39;

constexpr uint8_t FAN_VA = 4;
constexpr uint8_t FAN_VB = 33;

// The TCS34725 color sensor is on the default I2C pins: SDA = 21, SCL = 22.

// ================= PS4 CONTROLLER =================
// Bluetooth MAC the controller is paired to (see tools/get_bt_mac.cpp.txt).
constexpr const char *PS4_MAC = "28:05:A5:2B:E0:52";

// ================= LINE FOLLOWER TIMING (ms) =================
constexpr unsigned long COLOR_INTERVAL = 150;   // how often to check the color sensor
constexpr unsigned long MARKER_PAUSE_MS = 500;  // how long to stop on a color marker
constexpr unsigned long MARKER_PASS_MS = 300;   // how long to drive forward to clear it (tune if needed)
