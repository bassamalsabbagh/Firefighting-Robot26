#include "Fan.h"

#include "Config.h"

void fanBegin() {
  pinMode(FAN_VA, OUTPUT);
  pinMode(FAN_VB, OUTPUT);
  fanOff();
}

void fanOn() {
  digitalWrite(FAN_VA, HIGH);
  digitalWrite(FAN_VB, LOW);
}

void fanOff() {
  digitalWrite(FAN_VA, LOW);
  digitalWrite(FAN_VB, LOW);
}
