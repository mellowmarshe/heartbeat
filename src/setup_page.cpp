#include <Arduino.h>
#include "config.h"
#include "setup_page.h"

#if USE_SETUP_PAGE

#include <WiFiManager.h>

static const int PAGE_TIMEOUT_SECONDS = 180;
static const char *NO_CAPITALS = "autocapitalize='none'";

// Phone keyboards like to add spaces
static String trimmed(const char *typed)
{
    String text = typed;
    text.trim();
    return text;
}

// The form field loses the certificate's line breaks, so put them back
// Header, body in lines of 64 characters, then footer
static String rebuildCertificate(String pasted)
{
    pasted.replace("-----BEGIN CERTIFICATE-----", "");
    pasted.replace("-----END CERTIFICATE-----", "");
    pasted.replace(" ", "");
    pasted.replace("\r", "");
    pasted.replace("\n", "");
    if (pasted.length() == 0)
        return "";

    String certificate = "-----BEGIN CERTIFICATE-----\n";
    for (unsigned int i = 0; i < pasted.length(); i += 64)
        certificate += pasted.substring(i, i + 64) + "\n";
    certificate += "-----END CERTIFICATE-----\n";
    return certificate;
}

void runSetupPage(Settings &settings, bool forceSetup, void (*showSetupScreen)())
{
    // The fields on the page
    WiFiManagerParameter host("host", "Broker address", settings.host.c_str(), 100, NO_CAPITALS);
    WiFiManagerParameter port("port", "TLS port", settings.port.c_str(), 6);
    WiFiManagerParameter user("user", "Username", settings.user.c_str(), 64, NO_CAPITALS);
    // Starts empty so the saved password is never sent to the page
    WiFiManagerParameter pass("pass", "Password (blank = keep saved)", "", 64, "type='password'");
    WiFiManagerParameter prefix("prefix", "Topic prefix (same on both)", settings.prefix.c_str(), 64, NO_CAPITALS);
    WiFiManagerParameter id("id", "This board: a or b", settings.id.c_str(), 1, NO_CAPITALS);
    WiFiManagerParameter ca("ca", "CA certificate (blank = default)", settings.ca.c_str(), 2500);

    WiFiManager wifiManager;
    wifiManager.addParameter(&host);
    wifiManager.addParameter(&port);
    wifiManager.addParameter(&user);
    wifiManager.addParameter(&pass);
    wifiManager.addParameter(&prefix);
    wifiManager.addParameter(&id);
    wifiManager.addParameter(&ca);

    // On form submission
    auto saveForm = [&]()
    {
        settings.host = trimmed(host.getValue());
        settings.port = trimmed(port.getValue());
        settings.user = trimmed(user.getValue());
        settings.prefix = trimmed(prefix.getValue());

        if (strlen(pass.getValue()) > 0)
            settings.password = pass.getValue();

        String board = trimmed(id.getValue());
        board.toLowerCase();
        settings.id = board == "b" ? "b" : "a"; // Anything but "b" is "a"

        settings.ca = rebuildCertificate(ca.getValue());
        saveSettings(settings);
    };

    // On hotspot open
    auto hotspotOpened = [&](WiFiManager *)
    {
        showSetupScreen();
    };

    wifiManager.setSaveParamsCallback(saveForm);
    wifiManager.setAPCallback(hotspotOpened);
    wifiManager.setConfigPortalTimeout(PAGE_TIMEOUT_SECONDS);

    bool connected;
    if (forceSetup || !hasSavedSettings())
        connected = wifiManager.startConfigPortal(SETUP_AP_NAME, SETUP_AP_PASSWORD);
    else
        connected = wifiManager.autoConnect(SETUP_AP_NAME, SETUP_AP_PASSWORD);

    if (!connected)
        ESP.restart(); // Timed out, try again
}

#endif
