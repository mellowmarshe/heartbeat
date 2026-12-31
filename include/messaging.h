#pragma once

#include <stdint.h>

// Talks to your partner through the MQTT broker

// Calls showSetupScreen if the setup hotspot opens
void networkBegin(bool forceSetup, void (*showSetupScreen)());
void networkLoop(); // Call every loop (reconnect and read messages)

bool networkSendBeat();               // False if not connected
bool networkSendPreset(uint8_t code); // False if not connected
bool networkReceive(int &code);       // True once per new message (code 0 is a heartbeat)

bool networkWifiConnected();
bool networkServerConnected();
bool networkPartnerOnline();
