#ifndef WWIFIH
#define WWIFIH

#include <WiFi.h>

#ifndef AP_SSID
#define AP_SSID "iot-thing"
#endif

#ifndef AP_PW
#define AP_PW ""
#endif

struct SsidCredentials
{
    const char *name;
    const char *password;
};

class WWifi
{
public:
#if defined(SSID_NAME) && defined(SSID_PASSWORD)
#define SSID_QUOTE(name) #name
#define SSID_STR(macro) SSID_QUOTE(macro)
#ifndef SSID_NAME_STR
#define SSID_NAME_STR SSID_STR(SSID_NAME)
#endif
#ifndef SSID_PASSWORD_STR
#define SSID_PASSWORD_STR SSID_STR(SSID_PASSWORD)
#endif

    static bool begin(uint16_t timeoutSec = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        return begin({SSID_NAME_STR, SSID_PASSWORD_STR}, timeoutSec, verbose, hostname);
    }
    static bool beginOrRestart(uint16_t timeoutSec = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        return beginOrRestart({SSID_NAME_STR, SSID_PASSWORD_STR}, timeoutSec, verbose, hostname);
    }
#endif

    static bool beginAP(Preferences &prefs, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        const char *nameKey = "soft-ap-name", *passwordKey = "soft-ap-pw";
        String name = prefs.getString(nameKey, String(AP_SSID)), password = prefs.getString(passwordKey, String(AP_PW));
        Serial.println(name);
        return beginAP({name.c_str(), password.c_str()}, verbose, hostname);
    }

    static bool beginAP(const SsidCredentials apCreds, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
        WiFi.setHostname(hostname);

        if (verbose)
            Serial.print("Creating AP");
        Serial.println(apCreds.name);
        if (!WiFi.softAP(apCreds.name, apCreds.password))
            return false;
        Serial.print("AP IP address is ");
        Serial.println(WiFi.softAPIP());
        return true;
    }

    static bool begin(const SsidCredentials *ssids, uint16_t ssidCount, uint16_t timeoutSecEach = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        for (; ssidCount; ssids++, ssidCount--)
        {
            if (begin(*ssids, timeoutSecEach, verbose, hostname))
                return true;
        }
        return false;
    }

    static bool beginOrApOrRestart(Preferences &prefs, int16_t timeoutSecEach = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
#ifdef SSID_STR
        if (begin(timeoutSecEach, verbose, hostname))
            return true;
#endif

        if (begin(prefs, timeoutSecEach, verbose, hostname) || beginAP(prefs, verbose, hostname))
            return true;
        if (verbose)
            Serial.println("Failed to start any kind of wifi. Restarting...");
        ESP.restart();
        return false;
    }

    static bool begin(Preferences &prefs, int16_t timeoutSecEach = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        char nameKey[] = "ssid-xx-name", passwordKey[] = "ssid-xx-pw", name[64], password[64];
        for (uint8_t i = 1; i <= 10; i++)
        {
            nameKey[5] = passwordKey[5] = '0' + (i / 10);
            nameKey[6] = passwordKey[6] = '0' + (i % 10);
            if ((prefs.getType(nameKey) != PT_STR) || (prefs.getType(passwordKey) != PT_STR))
                continue;
            String name = prefs.getString(nameKey), password = prefs.getString(passwordKey);
            if (!name.length())
                continue;
            const SsidCredentials ssid = {
                name.c_str(),
                password.c_str()};
            if (begin(ssid, timeoutSecEach, verbose, hostname))
                return true;
        }
        if (verbose)
            Serial.println("No known wifis connected.");
        return false;
    }

    static bool saveSsid(Preferences &prefs, const uint8_t index, const SsidCredentials ssid, bool verbose = true)
    {
        if (index >= 10)
            return false;

        char nameKey[] = "ssid-xx-name", passwordKey[] = "ssid-xx-pw", name[64], password[64];
        nameKey[5] = passwordKey[5] = '0' + (index / 10);
        nameKey[6] = passwordKey[6] = '0' + (index % 10);

        if (!*ssid.name)
            prefs.remove(nameKey);
        else
            prefs.putString(nameKey, ssid.name);

        if (!*ssid.password)
            prefs.remove(passwordKey);
        else
            prefs.putString(passwordKey, ssid.password);

        if (verbose)
        {
            Serial.print("Added/Updated wifi credentials for ");
            Serial.print(ssid.name);
            Serial.print(" at index ");
            Serial.println(index);
        }
        return true;
    }

    static bool clearSsid(Preferences &prefs, const uint8_t index, bool verbose = true)
    {
        return saveSsid(prefs, index, {"", ""}, verbose);
    }

    static bool
    beginOrRestart(const SsidCredentials ssid, uint16_t timeoutSec = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        if (begin(ssid, timeoutSec, verbose, hostname))
            return true;
        ESP.restart();
        return false;
    }

    static bool
    begin(const SsidCredentials ssid, uint16_t timeoutSec = 20, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        WiFi.config(INADDR_NONE, INADDR_NONE, INADDR_NONE);
        WiFi.setHostname(hostname);

        Serial.print("Connecting to ");
        Serial.println(ssid.name);
        WiFi.begin(ssid.name, ssid.password);
        return waitForWiFiConnectOrReboot(timeoutSec, verbose, hostname);
    }

    static bool waitForWiFiConnectOrReboot(uint16_t timeoutSec = 50, bool verbose = true, const char *hostname = "An-ESP32-IoT-thing-by-Will")
    {
        for (uint16_t notConnectedCounter = 0; WiFi.status() != WL_CONNECTED && notConnectedCounter < timeoutSec; notConnectedCounter++)
        {
            delay(1000);
            if (verbose)
            {
                Serial.println("Wifi connecting...");
            }
        }
        if (WiFi.status() == WL_CONNECTED)
        {
            if (verbose)
            {
                Serial.println("IP address: ");
                Serial.println(WiFi.localIP());
            }
            return true;
        }
        if (verbose)
            Serial.println("Wifi couldn't connect.");
        return false;
    }
};

#endif // WWIFIH
