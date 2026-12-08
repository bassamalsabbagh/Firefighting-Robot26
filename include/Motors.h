#pragma once

// Four DC motors, driven in pairs for a skid-steer chassis.
void motorsBegin();
void stopMotors();
void forward();
void backward();
void turnLeft();   // spin in place
void turnRight();  // spin in place
