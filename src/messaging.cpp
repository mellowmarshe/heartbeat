#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClientSecure.h>
#include <PubSubClient.h>

#include "config.h"
#include "messaging.h"
#include "secrets.h"
#include "settings.h"
#include "setup_page.h"

static const uint32_t RECONNECT_MS = 5000;
static const int HANDSHAKE_SECONDS = 10; // The default is 2 minutes, and the board is stuck while it waits

static NetworkClientSecure secureClient;
static PubSubClient mqtt(secureClient);
static Settings settings;

static String listenTopic;   // Messages for this board
static String sendTopic;     // Messages for the partner
static String myStatusTopic; // Online or offline
static String partnerStatusTopic;

static bool partnerOnline = false;
static bool hasNewMessage = false;
static int newCode = 0;

// On message from a subscribed topic
static void onMessage(char *topic, uint8_t *payload, unsigned int length)
{
    // Payload is raw bytes, turn it into text
    String text;
    for (unsigned int i = 0; i < length; i++)
        text += (char)payload[i];

    if (partnerStatusTopic == topic)
    {
        partnerOnline = (text == "online");
    }
    else if (listenTopic == topic)
    {
        newCode = text.toInt(); // "beat" is not a number so it gives 0
        hasNewMessage = true;
    }
}

void networkBegin(bool forceSetup, void (*showSetupScreen)())
{
    settings = loadSettings();
    WiFi.mode(WIFI_STA);

#if USE_SETUP_PAGE
    runSetupPage(settings, forceSetup, showSetupScreen);
#else
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
#endif

    String partnerId = (settings.id == "a") ? "b" : "a";
    listenTopic = settings.prefix + "/" + settings.id;
    sendTopic = settings.prefix + "/" + partnerId;
    myStatusTopic = listenTopic + "/status";
    partnerStatusTopic = sendTopic + "/status";

    if (settings.ca == "")
        secureClient.setCACert(DEFAULT_CA);
    else
        secureClient.setCACert(settings.ca.c_str());
    secureClient.setHandshakeTimeout(HANDSHAKE_SECONDS);

    mqtt.setServer(settings.host.c_str(), settings.port.toInt());
    mqtt.setCallback(onMessage);
}

static void connectToBroker()
{
    // Needs to be unique per board, the end of the chip ID is the part that differs
    String clientId = "heart-" + String((uint32_t)(ESP.getEfuseMac() >> 16), HEX) + "-" + settings.id;

    // Last will: Broker posts "offline" if this board drops
    bool connected = mqtt.connect(clientId.c_str(), settings.user.c_str(), settings.password.c_str(),
                                  myStatusTopic.c_str(), 1, true, "offline");

    if (!connected)
    {
        Serial.printf("Broker connection failed, state %d\n", mqtt.state());
        return;
    }

    mqtt.publish(myStatusTopic.c_str(), "online", true);
    mqtt.subscribe(listenTopic.c_str());
    mqtt.subscribe(partnerStatusTopic.c_str());
    Serial.println("Connected to broker");
}

void networkLoop()
{
    static uint32_t lastAttempt = 0;
    static bool tried = false;

    if (mqtt.connected())
    {
        mqtt.loop();
        return;
    }

    partnerOnline = false;

    if (WiFi.status() == WL_CONNECTED && (!tried || millis() - lastAttempt >= RECONNECT_MS))
    {
        tried = true;
        connectToBroker();
        lastAttempt = millis(); // Wait from the end of the try, a failed one can take a while
    }
}

static bool sendToPartner(const String &text)
{
    return networkServerConnected() && mqtt.publish(sendTopic.c_str(), text.c_str());
}

bool networkSendBeat()
{
    return sendToPartner("beat");
}

bool networkSendPreset(uint8_t code)
{
    return sendToPartner(String(code));
}

bool networkReceive(int &code)
{
    if (!hasNewMessage)
        return false;

    hasNewMessage = false;
    code = newCode;
    return true;
}

bool networkWifiConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

bool networkServerConnected()
{
    return networkWifiConnected() && mqtt.connected();
}

bool networkPartnerOnline()
{
    return networkServerConnected() && partnerOnline;
}