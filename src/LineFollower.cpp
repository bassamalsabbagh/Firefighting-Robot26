#include "LineFollower.h"

#include "ColorSensor.h"
#include "Config.h"
#include "Motors.h"

namespace {

Color lastColor = COLOR_NONE;
unsigned long lastColorCheck = 0;

// Stop ONCE per color marker, then drive past it (otherwise the robot stops
// and starts over and over while it is still on the marker).
enum MarkerState { MARKER_NONE, MARKER_PAUSE, MARKER_PASS };
MarkerState markerState = MARKER_NONE;
unsigned long markerTimer = 0;

}  // namespace

void lineFollowerBegin() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
}

void lineFollowerReset() { markerState = MARKER_NONE; }

void lineFollow() {
  unsigned long now = millis();

  // Pause on the marker without delay(), so the controller (Triangle to
  // switch to MANUAL) still responds while the robot is stopped.
  if (markerState == MARKER_PAUSE) {
    stopMotors();
    if (now - markerTimer >= MARKER_PAUSE_MS) {
      markerState = MARKER_PASS;
      markerTimer = now;
    }
    return;
  }

  // Drive forward off the marker, ignoring the color sensor.
  if (markerState == MARKER_PASS) {
    forward();
    if (now - markerTimer >= MARKER_PASS_MS) {
      markerState = MARKER_NONE;
      lastColor = COLOR_OTHER;
      lastColorCheck = now;
    }
    return;
  }

  if (now - lastColorCheck >= COLOR_INTERVAL) {
    lastColor = detectColor();
    lastColorCheck = now;
  }

  if (lastColor == COLOR_RED || lastColor == COLOR_GREEN) {
    stopMotors();
    markerState = MARKER_PAUSE;
    markerTimer = now;
    lastColor = COLOR_OTHER;
    return;
  }

  int left  = digitalRead(LEFT_SENSOR);
  int right = digitalRead(RIGHT_SENSOR);

  if (left == LOW && right == LOW) forward();
  else if (left == LOW && right == HIGH) turnRight();
  else if (left == HIGH && right == LOW) turnLeft();
  else stopMotors();
}
