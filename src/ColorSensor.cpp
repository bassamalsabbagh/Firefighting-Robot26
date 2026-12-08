#include "ColorSensor.h"

#include <Adafruit_TCS34725.h>

namespace {

Adafruit_TCS34725 tcs = Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

bool sensorFound = false;

}  // namespace

bool colorSensorBegin() {
  sensorFound = tcs.begin();
  return sensorFound;
}

Color detectColor() {
  if (!sensorFound) return COLOR_NONE;

  // The sensor measures continuously, so read its latest result straight from
  // the registers. tcs.getRawData() also waits one integration time (~50 ms)
  // after reading, which froze the line follower on every color check.
  uint16_t c = tcs.read16(TCS34725_CDATAL);
  uint16_t r = tcs.read16(TCS34725_RDATAL);
  uint16_t g = tcs.read16(TCS34725_GDATAL);

  if (c < 10) return COLOR_NONE;

  float rn = (float)r / c * 255;
  float gn = (float)g / c * 255;

  if (rn > 130 && gn < 100) return COLOR_RED;
  if (gn > 110 && rn < 110) return COLOR_GREEN;

  return COLOR_OTHER;
}
