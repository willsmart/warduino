#ifndef PREFERENCETEMPLATEPROCESSORSH
#define PREFERENCETEMPLATEPROCESSORSH

extern Preferences *g_prefs;

bool preferenceProcessor(const String &var, String &ret);
void preferenceRequestHandler(AsyncWebServerRequest &request);
void preferenceUpdateHandler(AsyncWebServerRequest &request);

#endif // PREFERENCETEMPLATEPROCESSORSH

#ifdef MAINCPPFILE
#ifndef PREFERENCETEMPLATEPROCESSORSC
#define PREFERENCETEMPLATEPROCESSORSC

bool preferenceProcessor(const String &var, String &ret)
{
    if (!g_prefs)
        return false;

    if (var.startsWith("pref:"))
    {
        ret = g_prefs->getString(var.substring(5).c_str());
        return true;
    }
    else if (var.startsWith("redactedpref:"))
    {
        ret = g_prefs->getString(var.substring(13).c_str()).length() ? "------" : "";
        return true;
    }
    return false;
}

void preferenceRequestHandler(AsyncWebServerRequest &request)
{
    if (!g_prefs)
        request.send(500, "text/plain", "Please try again later or fix this code");
    return;

    if (!request.hasArg("name"))
    {
        request.send(400, "text/plain", "'name' param is required");
        return;
    }
    String key = request.arg("name");
    String ret = g_prefs->getString(key.c_str(), String(""));
    if (key.endsWith("_secret"))
        request.send(200, "text/plain", ret.length() ? "---" : "");
    else
        request.send(200, "text/plain", ret.c_str());
    return;
}

void preferenceUpdateHandler(AsyncWebServerRequest &request)
{
    if (!(request.hasParam("name") && request.hasParam("value")))
    {
        request.send(401, "text/plain", "Requires 'name' and 'value' params");
        return;
    }
    const String &name = request.arg("name"), &value = request.arg("value");
    g_prefs->putString(name.c_str(), value);
    Serial.print("Saved ");
    Serial.println(name);
    request.send(200, "text/plain", "");
}

#endif // PREFERENCETEMPLATEPROCESSORSC
#endif // MAINCPPFILE