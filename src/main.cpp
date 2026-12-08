#include <Arduino.h>
#include <PS4Controller.h>
#include <Wire.h>

#include "ColorSensor.h"
#include "Config.h"
#include "Fan.h"
#include "LineFollower.h"
#include "Motors.h"

// ================= MODE =================
enum Mode { MANUAL, AUTO };
Mode robotMode = MANUAL;

bool triangleLast = false;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);

  motorsBegin();
  fanBegin();
  lineFollowerBegin();

  if (!colorSensorBegin()) {
    Serial.println("TCS34725 not found");
  }

  PS4.begin(PS4_MAC);
  Serial.println("Ready");
}

// ================= LOOP =================
void loop() {

  // Controller lost: stop everything and come back in MANUAL, so a reconnect
  // never starts the robot driving on its own.
  if (!PS4.isConnected()) {
    stopMotors();
    fanOff();
    robotMode = MANUAL;
    lineFollowerReset();
    return;
  }

  // ================= MODE TOGGLE =================
  bool triangleNow = PS4.Triangle();
  if (triangleNow && !triangleLast) {
    robotMode = (robotMode == MANUAL) ? AUTO : MANUAL;
    lineFollowerReset();  // forget any marker pause when switching mode
    stopMotors();
  }
  triangleLast = triangleNow;

  // ================= AUTO MODE =================
  if (robotMode == AUTO) {
    fanOn();  // fan always on
    lineFollow();
  }

  // ================= MANUAL MODE =================
  else {

    if      (PS4.Up())    forward();
    else if (PS4.Down())  backward();
    else if (PS4.Left())  turnLeft();
    else if (PS4.Right()) turnRight();
    else                  stopMotors();

    // FAN CONTROL (Square button)
    if (PS4.Square()) fanOn();
    else              fanOff();
  }
}
