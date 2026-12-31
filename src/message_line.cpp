#include <Arduino.h>
#include "config.h"
#include "message_line.h"
#include "screen_text.h"

static const int LINE_WIDTH = 240;
static const int TEXT_SIZE = 3;
static const int LINE_HEIGHT = 24;

MessageLine::MessageLine(Adafruit_ILI9341 &display)
    : display(display), canvas(LINE_WIDTH, LINE_HEIGHT), shown(LINE_WIDTH, LINE_HEIGHT)
{
    shown.fillScreen(BACKGROUND_COLOR);
}

void MessageLine::openList()
{
    listOpen = true;
    selected = 0;
    listUsedAt = millis();
    draw();
}

void MessageLine::nextPreset()
{
    selected = (selected + 1) % PRESET_COUNT; // Wraps back to the first
    listUsedAt = millis();
    draw();
}

void MessageLine::closeList()
{
    listOpen = false;
    draw();
}

bool MessageLine::listIsOpen() const
{
    return listOpen;
}

const Preset &MessageLine::selectedPreset() const
{
    return PRESETS[selected];
}

void MessageLine::showReceived(int code)
{
    for (const Preset &preset : PRESETS)
    {
        if (preset.code == code)
        {
            received = preset.text;
            receivedAt = millis();

            if (!listOpen) // Otherwise it shows when the list closes
                draw();
            return;
        }
    }
}

void MessageLine::clearReceived()
{
    received = nullptr;

    if (!listOpen)
        draw();
}

void MessageLine::update(bool buttonDown)
{
    // Close the list if left alone, but not while the button is down
    if (listOpen && !buttonDown && millis() - listUsedAt >= MENU_TIMEOUT_MS)
        closeList();

    if (received != nullptr && millis() - receivedAt >= MESSAGE_SHOW_MS)
        clearReceived();
}

// Grey (picking) or pink (from partner)
void MessageLine::draw()
{
    canvas.fillScreen(BACKGROUND_COLOR);

    if (listOpen)
    {
        canvas.setTextColor(PREVIEW_COLOR);
        printCentered(canvas, PRESETS[selected].text, 0, TEXT_SIZE);
    }
    else if (received != nullptr)
    {
        canvas.setTextColor(MESSAGE_COLOR);
        printCentered(canvas, received, 0, TEXT_SIZE);
    }

    sendChanges();
}

// Only send the pixels that changed, clearing the whole line first made it flicker
void MessageLine::sendChanges()
{
    display.startWrite();
    for (int y = 0; y < LINE_HEIGHT; y++)
    {
        uint16_t *next = canvas.getBuffer() + y * LINE_WIDTH;
        uint16_t *old = shown.getBuffer() + y * LINE_WIDTH;

        int x = 0;
        while (x < LINE_WIDTH)
        {
            if (next[x] == old[x])
            {
                x++;
                continue;
            }

            // Send neighbouring changed pixels together
            int start = x;
            while (x < LINE_WIDTH && next[x] != old[x])
                x++;

            display.setAddrWindow(start, MESSAGE_Y + y, x - start, 1);
            display.writePixels(next + start, x - start);
        }
    }
    display.endWrite();

    memcpy(shown.getBuffer(), canvas.getBuffer(), LINE_WIDTH * LINE_HEIGHT * sizeof(uint16_t));
}
