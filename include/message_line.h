#pragma once

#include <Adafruit_ILI9341.h>
#include "presets.h"

// Line of text under the heart
// Shows the preset you are picking or your partner's message
class MessageLine
{
public:
    explicit MessageLine(Adafruit_ILI9341 &display);

    // Preset messages
    void openList();
    void nextPreset();
    void closeList();
    bool listIsOpen() const;
    const Preset &selectedPreset() const;

    // Partner's message
    void showReceived(int code); // Ignores codes not in the list
    void clearReceived();

    void update(bool buttonDown); // Call every loop, closes and clears on time

private:
    void draw();
    void sendChanges();

    Adafruit_ILI9341 &display;
    GFXcanvas16 canvas; // The new line, drawn off screen first
    GFXcanvas16 shown;  // What is on the screen now

    bool listOpen = false;
    int selected = 0;
    uint32_t listUsedAt = 0;

    const char *received = nullptr; // Empty (nullptr) when there is no message
    uint32_t receivedAt = 0;
};
