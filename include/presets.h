#pragma once

#include <stdint.h>

// Hold the button to open preset messages
// Only the code is sent, so keep this list the same on both boards
// DO NOT UPDATE OLD CODES WITH NEW MEANINGS
struct Preset
{
    uint8_t code;     // 1 to 255
    const char *text; // Up to 12 characters, including spaces
};

static const Preset PRESETS[] = {
    {1, "I <3 YOU"},
    {2, "MISS YOU"},
    {3, "PONDERING U!"},
    {4, "MINI IS THEE"},
};

static const int PRESET_COUNT = sizeof(PRESETS) / sizeof(PRESETS[0]);
