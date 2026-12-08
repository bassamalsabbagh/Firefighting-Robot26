#include "ColorSensor.h"

#include <Adafruit_TCS34725.h>

namespace {

Adafruit_TCS34725 tcs = Adafruit_TCS34725(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

}  // namespace

bool colorSensorBegin() { return tcs.begin(); }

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
