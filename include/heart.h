#pragma once

#include <Adafruit_ILI9341.h>

// Heart in the middle of the screen, rests until beat() is called
class Heart
{
public:
    explicit Heart(Adafruit_ILI9341 &display);

    void beat();     // Start beating (or keep going)
    void turnPink(); // Grey until this is called
    void update();   // Call every loop

private:
    void draw(float size);

    Adafruit_ILI9341 &display;
    bool pink = false;
    bool beating = false;
    uint32_t beatStartedAt = 0;
    float sizeOnScreen = 0; // 0 until the first draw
};