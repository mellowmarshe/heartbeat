#pragma once

#include <Adafruit_ILI9341.h>

// Icons along the top of the screen
class StatusBar
{
public:
    explicit StatusBar(Adafruit_ILI9341 &display);

    void begin();                                            // Call after clearing the screen
    void showSendResult(bool ok);                            // Arrow (success) or cross (failure)
    void update(bool wifiOk, bool serverOk, bool partnerOk); // Call every loop

private:
    void drawWifi(bool ok);
    void drawCloud(bool ok);
    void drawPartner(bool ok);
    void clearSendIcon();

    Adafruit_ILI9341 &display;

    bool redrawAll = true; // Draw every icon on the next update

    // Currently on screen
    bool wifiShown = false;
    bool serverShown = false;
    bool partnerShown = false;

    bool sendVisible = false;
    uint32_t sendShownAt = 0;
};
