#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_ILI9341.h>

#include "button.h"
#include "config.h"
#include "heart.h"
#include "message_line.h"
#include "messaging.h"
#include "screen_text.h"
#include "status_bar.h"

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

// Screen parts, top to bottom
StatusBar statusBar(tft);
Heart heart(tft);
MessageLine messageLine(tft);

// Shown while the setup hotspot is open
static void showSetupScreen()
{
    tft.fillScreen(BACKGROUND_COLOR);
    tft.setTextColor(HEART_COLOR);

    printCentered(tft, "Join this Wi-Fi:", 110, 2);
    printCentered(tft, SETUP_AP_NAME, 134, 2);
    printCentered(tft, "Password:", 180, 2);
    printCentered(tft, SETUP_AP_PASSWORD, 204, 2);
}

static void reportSend(bool sent, const String &what)
{
    Serial.printf("%s: %s\n", sent ? "Sent" : "Not connected", what.c_str());
    statusBar.showSendResult(sent);
}

static void sendHeartbeat()
{
    static uint32_t lastSentAt = 0;

    if (millis() - lastSentAt > BEAT_COOLDOWN_MS)
    {
        lastSentAt = millis();
        reportSend(networkSendBeat(), "beat");
    }
}

// Tap: Send a heartbeat, Hold: Open the message list
// With the list open, tap for the next message or hold to send
static void handleButton()
{
    Press press = readButton();

    if (press == Press::None)
        return;

    if (messageLine.listIsOpen())
    {
        if (press == Press::Tap)
        {
            messageLine.nextPreset();
        }
        else
        {
            uint8_t code = messageLine.selectedPreset().code;
            reportSend(networkSendPreset(code), String(code));
            messageLine.closeList();
        }
    }
    else
    {
        messageLine.clearReceived(); // Any press dismisses the partner's message

        if (press == Press::Hold)
            messageLine.openList();
        else
            sendHeartbeat();
    }
}

static void handleIncoming()
{
    int code;
    if (!networkReceive(code))
        return;

    heart.beat();                   // Every message beats
    messageLine.showReceived(code); // Presets also show their text
}

void setup()
{
    Serial.begin(115200);
    buttonBegin();
    tft.begin(TFT_SPI_HZ);
    tft.fillScreen(BACKGROUND_COLOR);

    // Hold the button on power up to reopen the setup page
    networkBegin(buttonIsDown(), showSetupScreen);

    tft.fillScreen(BACKGROUND_COLOR);
    statusBar.begin();
    statusBar.update(networkWifiConnected(), networkServerConnected(), networkPartnerOnline());
    heart.update(); // Grey until connected
}

void loop()
{
    networkLoop();
    handleButton();
    handleIncoming();

    messageLine.update(buttonIsDown());
    statusBar.update(networkWifiConnected(), networkServerConnected(), networkPartnerOnline());
    if (networkServerConnected())
        heart.turnPink();
    heart.update();

    delay(5);
}