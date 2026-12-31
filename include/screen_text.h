#pragma once

#include <Adafruit_ILI9341.h>

// Prints a centered line in the current text color
void printCentered(Adafruit_GFX &display, const char *text, int y, int textSize);
