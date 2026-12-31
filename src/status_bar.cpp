#include <Arduino.h>
#include "config.h"
#include "status_bar.h"

static const uint32_t SEND_ICON_MS = 1500;
static const uint8_t TOP_QUARTERS = 1 | 2;

StatusBar::StatusBar(Adafruit_ILI9341 &display) : display(display) {}

void StatusBar::begin()
{
    redrawAll = true;
    sendVisible = false;
}

// Top left: Wifi symbol
void StatusBar::drawWifi(bool ok)
{
    uint16_t color = ok ? STATUS_ON_COLOR : STATUS_OFF_COLOR;

    display.fillRect(6, 6, 34, 28, BACKGROUND_COLOR);
    display.fillCircle(22, 28, 3, color);

    // Two arcs, each drawn twice to make it 2px thick
    display.drawCircleHelper(22, 28, 8, TOP_QUARTERS, color);
    display.drawCircleHelper(22, 28, 9, TOP_QUARTERS, color);
    display.drawCircleHelper(22, 28, 14, TOP_QUARTERS, color);
    display.drawCircleHelper(22, 28, 15, TOP_QUARTERS, color);
}

// Top right: Cloud for the server connection
void StatusBar::drawCloud(bool ok)
{
    uint16_t color = ok ? STATUS_ON_COLOR : STATUS_OFF_COLOR;

    display.fillRect(198, 6, 36, 28, BACKGROUND_COLOR);
    display.fillCircle(208, 24, 7, color);
    display.fillCircle(217, 18, 9, color);
    display.fillCircle(225, 24, 7, color);
    display.fillRect(208, 24, 18, 8, color);
}

// Left of the cloud: A person for your partner
void StatusBar::drawPartner(bool ok)
{
    uint16_t color = ok ? STATUS_ON_COLOR : STATUS_OFF_COLOR;

    display.fillRect(160, 6, 30, 28, BACKGROUND_COLOR);
    display.fillCircle(175, 13, 6, color);            // Head
    display.fillRoundRect(164, 21, 23, 12, 6, color); // Shoulders
}

// Top middle: Arrow (success) or cross (failure) to send
void StatusBar::clearSendIcon()
{
    display.fillRect(106, 6, 30, 28, BACKGROUND_COLOR);
}

void StatusBar::showSendResult(bool ok)
{
    clearSendIcon();

    if (ok) // Send up arrow
    {
        display.fillTriangle(120, 8, 110, 20, 130, 20, STATUS_ON_COLOR);
        display.fillRect(117, 20, 7, 12, STATUS_ON_COLOR);
    }
    else // Send cross, made thicker with three lines side by side
    {
        for (int i = -1; i <= 1; i++)
        {
            display.drawLine(111 + i, 11, 129 + i, 29, STATUS_ON_COLOR);
            display.drawLine(129 + i, 11, 111 + i, 29, STATUS_ON_COLOR);
        }
    }

    sendVisible = true;
    sendShownAt = millis();
}

void StatusBar::update(bool wifiOk, bool serverOk, bool partnerOk)
{
    // Only redraw what changed this is to avoid flicker
    if (redrawAll || wifiOk != wifiShown)
    {
        drawWifi(wifiOk);
        wifiShown = wifiOk;
    }
    if (redrawAll || serverOk != serverShown)
    {
        drawCloud(serverOk);
        serverShown = serverOk;
    }
    if (redrawAll || partnerOk != partnerShown)
    {
        drawPartner(partnerOk);
        partnerShown = partnerOk;
    }
    redrawAll = false;

    if (sendVisible && millis() - sendShownAt >= SEND_ICON_MS)
    {
        clearSendIcon();
        sendVisible = false;
    }
}
