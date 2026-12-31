#pragma once

#include "settings.h"

// Connects to Wifi, opening the phone setup page when needed
void runSetupPage(Settings &settings, bool forceSetup, void (*showSetupScreen)());
