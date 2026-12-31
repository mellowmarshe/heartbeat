#include <Arduino.h>
#include "button.h"
#include "config.h"

static bool isDown = false;

void buttonBegin()
{
    pinMode(BUTTON_PIN, INPUT_PULLUP); // The pin reads LOW while pressed
}

bool buttonIsDown()
{
    // Also true while a release is settling
    return isDown || digitalRead(BUTTON_PIN) == LOW;
}

Press readButton()
{
    static bool lastReading = false;
    static bool holdReported = false;
    static uint32_t changedAt = 0;
    static uint32_t pressedAt = 0;

    bool reading = digitalRead(BUTTON_PIN) == LOW;
    uint32_t now = millis();

    if (reading != lastReading)
    {
        lastReading = reading;
        changedAt = now;
    }

    // Button contacts flicker, so only accept a change once it has held still i.e. debounce
    if (reading != isDown && now - changedAt >= DEBOUNCE_MS)
    {
        isDown = reading;

        if (isDown)
        {
            pressedAt = now;
            holdReported = false;
        }
        else if (!holdReported)
        {
            return Press::Tap;
        }
    }

    // Check reading too, so letting go just before the limit still counts as a tap
    if (isDown && reading && !holdReported && now - pressedAt >= HOLD_MS)
    {
        holdReported = true;
        return Press::Hold;
    }

    return Press::None;
}
