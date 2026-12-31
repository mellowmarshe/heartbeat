#pragma once

// Short press is a tap, long press is a hold
enum class Press
{
    None,
    Tap,  // On release
    Hold, // While still held (only once)
};

void buttonBegin(); // Call in setup()
Press readButton(); // Call every loop
bool buttonIsDown();
