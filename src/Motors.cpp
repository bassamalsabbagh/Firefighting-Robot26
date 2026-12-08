#include "Motors.h"

#include "Config.h"

namespace {

struct Motor {
  uint8_t in1;
  uint8_t in2;
};

constexpr Motor frontRight = {FR_IN1, FR_IN2};
constexpr Motor frontLeft = {FL_IN3, FL_IN4};
constexpr Motor backRight = {BR_IN1, BR_IN2};
constexpr Motor backLeft = {BL_IN3, BL_IN4};

// dir: 1 = forward, -1 = backward, 0 = stop
void run(const Motor &m, int dir) {
  digitalWrite(m.in1, dir > 0 ? HIGH : LOW);
  digitalWrite(m.in2, dir < 0 ? HIGH : LOW);
}

void drive(int fl, int fr, int bl, int br) {
  run(frontLeft, fl);
  run(frontRight, fr);
  run(backLeft, bl);
  run(backRight, br);
}

}  // namespace

void motorsBegin() {
  for (const Motor &m : {frontRight, frontLeft, backRight, backLeft}) {
    pinMode(m.in1, OUTPUT);
    pinMode(m.in2, OUTPUT);
  }
  stopMotors();
}

void stopMotors() { drive(0, 0, 0, 0); }
void forward()    { drive(1, 1, 1, 1); }
void backward()   { drive(-1, -1, -1, -1); }
void turnLeft()   { drive(-1, 1, -1, 1); }  // left side back, right side forward
void turnRight()  { drive(1, -1, 1, -1); }  // left side forward, right side back
