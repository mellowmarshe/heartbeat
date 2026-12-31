#include <Preferences.h>

#include "secrets.h"
#include "settings.h"

static const char *STORAGE_NAME = "heart";

bool hasSavedSettings()
{
    Preferences prefs;
    prefs.begin(STORAGE_NAME, false);
    bool saved = prefs.isKey("host");
    prefs.end();
    return saved;
}

Settings loadSettings()
{
    Preferences prefs;
    prefs.begin(STORAGE_NAME, false);

    Settings settings;
    settings.host = prefs.getString("host", DEFAULT_MQTT_HOST);
    settings.port = prefs.getString("port", DEFAULT_MQTT_PORT);
    settings.user = prefs.getString("user", DEFAULT_MQTT_USER);
    settings.password = prefs.getString("pass", DEFAULT_MQTT_PASSWORD);
    settings.prefix = prefs.getString("prefix", DEFAULT_TOPIC_PREFIX);
    settings.id = prefs.getString("id", DEFAULT_MY_ID);
    settings.ca = prefs.getString("ca", "");

    prefs.end();
    return settings;
}

void saveSettings(const Settings &settings)
{
    Preferences prefs;
    prefs.begin(STORAGE_NAME, false);

    prefs.putString("host", settings.host);
    prefs.putString("port", settings.port);
    prefs.putString("user", settings.user);
    prefs.putString("pass", settings.password);
    prefs.putString("prefix", settings.prefix);
    prefs.putString("id", settings.id);
    prefs.putString("ca", settings.ca);

    prefs.end();
}
