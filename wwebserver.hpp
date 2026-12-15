#ifndef WWEBSERVERH
#define WWEBSERVERH

class WWebServer;

#ifdef USES_WEB_SOCKETS
typedef void (*wwebServer_wsClientConnected)(uint32_t);
typedef void (*wwebServer_wsClientDisconnected)(uint32_t);
typedef void (*wwebServer_wsIncomingMessage)(uint32_t, const uint8_t *message, size_t messageLen);
#endif

typedef bool (*wwebServer_processor)(const String &, String &);
typedef void (*wwebServer_updateCallback)(AsyncWebServerRequest &);

static WWebServer *s_wwebServer;

#ifndef NO_WIFI_PAGE

#include "templateProcessors/preferenceTemplateProcessor.h"

extern const char wwifiPrefPageTemplate[] PROGMEM;

#endif

class WWebServer
{
public:
    AsyncWebServer baseServer;

    const char *indexHtml;

    wwebServer_processor processor = NULL;
    wwebServer_updateCallback updateCallback = NULL;

#ifdef USES_WEB_SOCKETS
    AsyncWebSocket baseWSServer;
    wwebServer_wsClientConnected wsClientConnectedFn = NULL;
    wwebServer_wsClientDisconnected wsClientDisconnectedFn = NULL;
    wwebServer_wsIncomingMessage wsIncomingMessageFn = NULL;
#endif

    const char **logins = NULL;
    Preferences *pprefs = NULL;
    uint8_t loginCount = 0;

    WWebServer(uint16_t port = 80, const char *indexHtml = "Hi!", const wwebServer_processor processor = NULL, const wwebServer_updateCallback updateCallback = NULL,
#ifdef USES_WEB_SOCKETS
               const char *wsPath = "/ws", const wwebServer_wsClientConnected wsClientConnectedFn = NULL, const wwebServer_wsClientDisconnected wsClientDisconnectedFn = NULL, const wwebServer_wsIncomingMessage wsIncomingMessageFn = NULL,
#endif
               const char **logins = NULL, uint8_t loginCount = 0) : baseServer(port)
#ifdef USES_WEB_SOCKETS
                                                                     ,
                                                                     baseWSServer(wsPath)
#endif
    {
        s_wwebServer = this;
#ifdef USES_WEB_SOCKETS
        setWebSocketCallbacks(wsClientConnectedFn, wsClientDisconnectedFn, wsIncomingMessageFn);
#endif

        setContent(indexHtml, processor);
        setUpdateCallback(updateCallback);
        setLogins(logins, loginCount);
    }

#ifdef USES_WEB_SOCKETS
    void setWebSocketCallbacks(const wwebServer_wsClientConnected wsClientConnectedFn = NULL, const wwebServer_wsClientDisconnected wsClientDisconnectedFn = NULL, const wwebServer_wsIncomingMessage wsIncomingMessageFn = NULL)
    {
        this->wsClientConnectedFn = wsClientConnectedFn;
        this->wsClientDisconnectedFn = wsClientDisconnectedFn;
        this->wsIncomingMessageFn = wsIncomingMessageFn;
    }
#endif

    void setContent(const char *indexHtml, const wwebServer_processor processor = NULL)
    {
        this->indexHtml = indexHtml;
        this->processor = processor;
    }

    void setPreferences(Preferences &prefs)
    {
        this->pprefs = &prefs;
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

    void begin(Preferences *pprefs = NULL)
    {
        if (pprefs)
            this->pprefs = pprefs;
        s_wwebServer = this;
#ifndef NO_WIFI_PAGE
        baseServer.on("/wifis", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleWifisPageRequest(NULL, *request); });
#endif
#ifndef NO_PREF_GETPUT
        baseServer.on("/pref", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->prefRequestHandler(NULL, *request); });

        baseServer.on("/pref", HTTP_PUT, [](AsyncWebServerRequest *request)
                      { s_wwebServer->prefUpdateHandler(*request); });
#endif
#ifndef NO_WEB_PAGE
        baseServer.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handlePageRequest(NULL, *request); });

        baseServer.on("/", HTTP_PUT, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleUpdate(*request); });

        baseServer.on("/update", HTTP_GET, [](AsyncWebServerRequest *request)
                      { s_wwebServer->handleUpdate(*request); });
#endif

#ifdef USES_WEB_SOCKETS
        baseWSServer.onEvent([](AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len)
                             {
            if (type == WS_EVT_CONNECT)
            {
                if (s_wwebServer->wsClientConnectedFn)
                    s_wwebServer->wsClientConnectedFn(client->id());
            }
            else if (type == WS_EVT_DISCONNECT)
            {
                if (s_wwebServer->wsClientDisconnectedFn)
                    s_wwebServer->wsClientDisconnectedFn(client->id());
            }
            else if (type == WS_EVT_DATA)
            {
                if (s_wwebServer->wsIncomingMessageFn)
                    s_wwebServer->wsIncomingMessageFn(client->id(), data, len);
            } });

        baseServer.addHandler(&baseWSServer);
#endif

        baseServer.begin();
    }

#ifndef NO_WIFI_PAGE
    static String wifiPrefPageProcessor(const String &var)
    {
        String ret = "?";
        preferenceProcessor(var, ret);
        return ret;
    }

    void handleWifisPageRequest(const char *path, AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        request.send_P(200, "text/html", wwifiPrefPageTemplate, WWebServer::wifiPrefPageProcessor);
    }
#endif

#ifndef NO_PREF_GETPUT
    void prefRequestHandler(const char *path, AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        preferenceRequestHandler(request);
    }

    void prefUpdateHandler(AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        preferenceUpdateHandler(request);
    }
#endif

#ifndef NO_WEB_PAGE
    static String webPageProcessor(const String &var)
    {
        String ret = "?";
        if (s_wwebServer && s_wwebServer->processor)
            s_wwebServer->processor(var, ret);
        return ret;
    }
    void handlePageRequest(const char *path, AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        request.send_P(200, "text/html", indexHtml, webPageProcessor);
    }

    void handleUpdate(AsyncWebServerRequest &request)
    {
        if (!authorized(request))
            return;
        if (updateCallback)
            updateCallback(request);
        request.send(200, "text/plain", "OK");
    }
#endif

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

#endif // WWEBSERVERH

#ifdef MAINCPPFILE
#ifndef WWEBSERVERC
#define WWEBSERVERC

#ifndef NO_WIFI_PAGE

const char wwifiPrefPageTemplate[] PROGMEM =
#include "../assets/wwifiPrefPage.rawlit.html"
    ;

#endif

#endif // WWEBSERVERC
#endif // MAINCPPFILE
