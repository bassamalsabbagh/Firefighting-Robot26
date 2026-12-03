#include <Arduino.h>
#include <PS4Controller.h>
#include <Wire.h>
#include <Adafruit_TCS34725.h>

// ================= MOTOR PINS =================
#define fIN1 16
#define fIN2 17
#define fIN3 19
#define fIN4 18
#define BIN1 13
#define BIN2 25
#define BIN3 14
#define BIN4 27

// ================= LINE SENSORS =================
#define LEFT_SENSOR 36
#define RIGHT_SENSOR 39

// ================= FAN =================
#define FAN_VA 4
#define FAN_VB 33

// ================= COLOR SENSOR =================
Adafruit_TCS34725 tcs = Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

// ================= MODE =================
enum Mode { MANUAL, AUTO };
Mode robotMode = MANUAL;

enum Color { COLOR_NONE, COLOR_RED, COLOR_GREEN, COLOR_OTHER };
Color lastColor = COLOR_NONE;

unsigned long lastColorCheck = 0;
const unsigned long COLOR_INTERVAL = 150;

// fixes 4.12.2026: marker state so the robot stops ONCE per color marker and then
// drives past it (before, it stopped/started over and over while on the marker)
enum MarkerState { MARKER_NONE, MARKER_PAUSE, MARKER_PASS };
MarkerState markerState = MARKER_NONE;
unsigned long markerTimer = 0;
const unsigned long MARKER_PAUSE_MS = 500;  // how long to stop on the marker
const unsigned long MARKER_PASS_MS  = 300;  // how long to drive forward to clear it (tune if needed)

bool triangleLast = false;

// ================= MOTOR FUNCTIONS =================
void FR_forward()  { digitalWrite(fIN1, HIGH); digitalWrite(fIN2, LOW); }
void FR_backward() { digitalWrite(fIN1, LOW);  digitalWrite(fIN2, HIGH); }
void FR_stop()     { digitalWrite(fIN1, LOW);  digitalWrite(fIN2, LOW); }

void FL_forward()  { digitalWrite(fIN3, HIGH); digitalWrite(fIN4, LOW); }
void FL_backward() { digitalWrite(fIN3, LOW);  digitalWrite(fIN4, HIGH); }
void FL_stop()     { digitalWrite(fIN3, LOW);  digitalWrite(fIN4, LOW); }

void BL_forward()  { digitalWrite(BIN3, HIGH); digitalWrite(BIN4, LOW); }
void BL_backward() { digitalWrite(BIN3, LOW);  digitalWrite(BIN4, HIGH); }
void BL_stop()     { digitalWrite(BIN3, LOW);  digitalWrite(BIN4, LOW); }

void BR_forward()  { digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW); }
void BR_backward() { digitalWrite(BIN1, LOW);  digitalWrite(BIN2, HIGH); }
void BR_stop()     { digitalWrite(BIN1, LOW);  digitalWrite(BIN2, LOW); }

void stopMotors()  { FR_stop(); FL_stop(); BR_stop(); BL_stop(); }
void forward()     { FL_forward(); FR_forward(); BL_forward(); BR_forward(); }
void backward()    { FL_backward(); FR_backward(); BL_backward(); BR_backward(); }
void turnLeft()    { FL_backward(); BL_backward(); FR_forward(); BR_forward(); }
void turnRight()   { FL_forward(); BL_forward(); FR_backward(); BR_backward(); }

// ================= COLOR DETECTION =================
Color detectColor() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  if (c < 10) return COLOR_NONE;

  float rn = (float)r / c * 255;
  float gn = (float)g / c * 255;

  if (rn > 130 && gn < 100) return COLOR_RED;
  if (gn > 110 && rn < 110) return COLOR_GREEN;

  return COLOR_OTHER;
}

// ================= LINE FOLLOW =================
void lineFollow() {
  unsigned long now = millis();

  // fixes 4.12.2026: pause on the marker without delay(), so the controller
  // (Triangle to switch to MANUAL) still responds while the robot is stopped
  if (markerState == MARKER_PAUSE) {
    stopMotors();
    if (now - markerTimer >= MARKER_PAUSE_MS) {
      markerState = MARKER_PASS;
      markerTimer = now;
    }
    return;
  }

  // fixes 4.12.2026: drive forward off the marker, ignoring the color sensor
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
    // fixes 4.12.2026: start the one-time pause instead of delay(500)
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

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);

  int outPins[] = {
    fIN1, fIN2, fIN3, fIN4,
    BIN1, BIN2, BIN3, BIN4,
    FAN_VA, FAN_VB
  };

  for (int i = 0; i < 10; i++) {
    pinMode(outPins[i], OUTPUT);
    digitalWrite(outPins[i], LOW);
  }

  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  if (!tcs.begin()) {
    Serial.println("TCS34725 not found");
  }

  PS4.begin("28:05:A5:2B:E0:52");
  Serial.println("Ready");
}

// ================= LOOP =================
void loop() {

  if (!PS4.isConnected()) {
    stopMotors();
    digitalWrite(FAN_VA, LOW);
    digitalWrite(FAN_VB, LOW);
    return;
  }

  // ================= MODE TOGGLE =================
  bool triangleNow = PS4.Triangle();
  if (triangleNow && !triangleLast) {
    robotMode = (robotMode == MANUAL) ? AUTO : MANUAL;
    markerState = MARKER_NONE;  // fixes 4.12.2026: forget any marker pause when switching mode
    stopMotors();
  }
  triangleLast = triangleNow;

  // ================= AUTO MODE =================
  if (robotMode == AUTO) {

    // FAN ALWAYS ON
    digitalWrite(FAN_VA, HIGH);
    digitalWrite(FAN_VB, LOW);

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
    if (PS4.Square()) {
      digitalWrite(FAN_VA, HIGH);
      digitalWrite(FAN_VB, LOW);
    } else {
      digitalWrite(FAN_VA, LOW);
      digitalWrite(FAN_VB, LOW);
    }
  }
}