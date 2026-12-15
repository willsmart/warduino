#ifndef WHTTPSH
#define WHTTPSH

struct WHttps_ServerInfo
{
    const char *rootCa;
    const char *hostname;
};

class WHttps
{
public:
#define cliPrint(__s)      \
    do                     \
    {                      \
        Serial.print(__s); \
        client.print(__s); \
    } while (0)
#define cliPrintln(__s)      \
    do                       \
    {                        \
        Serial.println(__s); \
        client.println(__s); \
    } while (0)

    WiFiClientSecure client;

    bool get(const WHttps_ServerInfo server, const char *path...)
    {
        if (server.rootCa)
            client.setCACert(server.rootCa);
        else
            client.setInsecure();

        // Serial.println("\nStarting connection to server...");
        if (!client.connect(server.hostname, 443))
        {
            Serial.println("Connection failed!");
            return false;
        }
        Serial.println("Connected to server!");
        // Make a HTTP request:

        va_list args;
        va_start(args, path);

        cliPrint("GET https://");
        cliPrint(server.hostname);

        while (*path)
        {
            cliPrint(path);
            path = va_arg(args, const char *);
        }

        va_end(args);

        cliPrintln(" HTTP/1.0");
        cliPrint("Host: ");
        cliPrintln(server.hostname);
        cliPrintln("Connection: close");
        cliPrintln();

        while (client.connected())
        {
            String line = client.readStringUntil('\n');
            if (line == "\r")
            {
                Serial.println("headers received");
                break;
            }
        }
        // if there are incoming bytes available
        // from the server, read them and print them:
        while (client.available())
        {
            char c = client.read();
            Serial.write(c);
        }

        client.stop();

        return true;
    }
};

#endif // WHTTPSH
