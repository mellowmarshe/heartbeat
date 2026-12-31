#include <Arduino.h>
#include "screen_text.h"

void printCentered(Adafruit_GFX &display, const char *text, int y, int textSize)
{
    int width = strlen(text) * 6 * textSize;

    display.setTextSize(textSize);
    display.setCursor((display.width() - width) / 2, y);
    display.print(text);
}
