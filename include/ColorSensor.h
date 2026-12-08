#pragma once

enum Color { COLOR_NONE, COLOR_RED, COLOR_GREEN, COLOR_OTHER };

bool colorSensorBegin();  // false if the TCS34725 isn't found
Color detectColor();
