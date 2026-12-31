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

    display.fillRect(6, STATUS_Y, 34, 28, BACKGROUND_COLOR);
    display.fillCircle(22, STATUS_Y + 22, 3, color);

    // Two arcs, each drawn twice to make it 2px thick
    display.drawCircleHelper(22, STATUS_Y + 22, 8, TOP_QUARTERS, color);
    display.drawCircleHelper(22, STATUS_Y + 22, 9, TOP_QUARTERS, color);
    display.drawCircleHelper(22, STATUS_Y + 22, 14, TOP_QUARTERS, color);
    display.drawCircleHelper(22, STATUS_Y + 22, 15, TOP_QUARTERS, color);
}

// Top right: Cloud for the server connection
void StatusBar::drawCloud(bool ok)
{
    uint16_t color = ok ? STATUS_ON_COLOR : STATUS_OFF_COLOR;

    display.fillRect(198, STATUS_Y, 36, 28, BACKGROUND_COLOR);
    display.fillCircle(208, STATUS_Y + 18, 7, color);
    display.fillCircle(217, STATUS_Y + 12, 9, color);
    display.fillCircle(225, STATUS_Y + 18, 7, color);
    display.fillRect(208, STATUS_Y + 18, 18, 8, color);
}

// Left of the cloud: A person for your partner
void StatusBar::drawPartner(bool ok)
{
    uint16_t color = ok ? STATUS_ON_COLOR : STATUS_OFF_COLOR;

    display.fillRect(160, STATUS_Y, 30, 28, BACKGROUND_COLOR);
    display.fillCircle(175, STATUS_Y + 7, 6, color);             // Head
    display.fillRoundRect(164, STATUS_Y + 15, 23, 12, 6, color); // Shoulders
}

// Top middle: Arrow (success) or cross (failure) to send
void StatusBar::clearSendIcon()
{
    display.fillRect(106, STATUS_Y, 30, 28, BACKGROUND_COLOR);
}

void StatusBar::showSendResult(bool ok)
{
    clearSendIcon();

    if (ok) // Send up arrow
    {
        display.fillTriangle(120, STATUS_Y + 2, 110, STATUS_Y + 14, 130, STATUS_Y + 14, STATUS_ON_COLOR);
        display.fillRect(117, STATUS_Y + 14, 7, 12, STATUS_ON_COLOR);
    }
    else // Send cross, made thicker with three lines side by side
    {
        for (int i = -1; i <= 1; i++)
        {
            display.drawLine(111 + i, STATUS_Y + 5, 129 + i, STATUS_Y + 23, STATUS_ON_COLOR);
            display.drawLine(129 + i, STATUS_Y + 5, 111 + i, STATUS_Y + 23, STATUS_ON_COLOR);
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