#pragma once

// AUTO mode: follow the line with two IR sensors and stop once on each
// red or green marker, then drive past it.
void lineFollowerBegin();
void lineFollowerReset();  // forget any marker stop in progress
void lineFollow();         // call on every loop() in AUTO mode
