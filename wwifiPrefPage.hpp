#ifndef WWIFIPREFPAGEH
#define WWIFIPREFPAGEH

class WWebServer;

typedef String (*wwebServer_processor)(const String &);
typedef void (*wwebServer_updateCallback)(AsyncWebServerRequest &);

static WWebServer *s_wwebServer;

class WWebServer
{
public:
    AsyncWebServer baseServer;
    const char *indexHtml;

    wwebServer_processor processor = NULL;
    wwebServer_updateCallback updateCallback = NULL;
    const char **logins = NULL;
    uint8_t loginCount = 0;

    WWebServer(uint16_t port = 80, const char *indexHtml = "Hi!", const wwebServer_processor processor = NULL, const wwebServer_updateCallback updateCallback = NULL, const char **logins = NULL, uint8_t loginCount = 0) : baseServer(port)
    {
        s_wwebServer = this;
        setContent(indexHtml, processor);
        setUpdateCallback(updateCallback);
        setLogins(logins, loginCount);
    }

    void setContent(const char *indexHtml, const wwebServer_processor processor = NULL)
    {
        this->indexHtml = indexHtml;
        this->processor = processor;
    }

    void setUpdateCallback(const wwebServer_updateCallback updateCallback)
    {
        this->updateCallback = updateCallback;
    }

    void setLogins(const char *logins[], uint8_t loginCount)
    {
        this->logins = logins;
        this->loginCount = loginCount;
    }

    void begin()
    {
        s_wwebServer = this;
        baseServer.on("/wifis", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleWifisPageRequest(NULL, *request); });

        baseServer.on("/wifis", HTTP_POST, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleWifisUpdate(*request); });

        baseServer.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handlePageRequest(NULL, *request); });

        baseServer.on("/", HTTP_POST, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleUpdate(*request); });

        baseServer.on("/update", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleUpdate(*request); });

        baseServer.begin();
    }

    void handleWifisPageRequest(const char *path, AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        if (processor)
            request.send_P(200, "text/html", indexHtml, processor);
        else
            request.send(200, "text/html", indexHtml);
    }

    void handleWifisUpdate(AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        if (updateCallback)
            updateCallback(request);
        request.send(200, "text/plain", "OK");
    }

    void handlePageRequest(const char *path, AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        if (processor)
            request.send_P(200, "text/html", indexHtml, processor);
        else
            request.send(200, "text/html", indexHtml);
    }

    void handleUpdate(AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        if (updateCallback)
            updateCallback(request);
        request.send(200, "text/plain", "OK");
    }

    bool authorized(AsyncWebServerRequest &request)
    {
        if (!loginCount)
            return true;

        do
        {
            if (!request.hasHeader("Authorization"))
                break;
            const String &v = request.getHeader("Authorization")->value();
            if (!v.startsWith("Basic "))
                break;
            const String &encodedCred = v.substring(6);
            for (int i = 0; i < sizeof(logins) / sizeof(*logins); i++)
            {
                if (encodedCred == logins[i])
                    return true;
            }
        } while (0);

        AsyncWebServerResponse *response = request.beginResponse(401);
        response->addHeader("WWW-Authenticate", "Basic");
        request.send(response);
        return false;
    }
};

#endif // WWIFIPREFPAGEH
