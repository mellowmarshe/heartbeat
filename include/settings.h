#pragma once

#include <Arduino.h>

// Login details, saved to flash from the setup page
struct Settings
{
    String host;
    String port;
    String user;
    String password;
    String prefix; // Topic prefix, same on both boards
    String id;     // "a" or "b"
    String ca;     // Empty uses DEFAULT_CA
};

bool hasSavedSettings(); // True once the setup page is saved
Settings loadSettings(); // Anything not saved comes from secrets.h
void saveSettings(const Settings &settings);
