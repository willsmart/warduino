#ifndef TEMPLATEPROCESSORSH
#define TEMPLATEPROCESSORSH

#include "templateProcessors\preferencesTemplateProcessor.h"

bool standardTemplateProcessor(const String &var, String &ret);
void standardUpdateHandler(AsyncWebServerRequest &request);

#endif // TEMPLATEPROCESSORSH

#ifdef MAINCPPFILE
#ifndef TEMPLATEPROCESSORSC
#define TEMPLATEPROCESSORSC

bool standardTemplateProcessor(const String &var, String &ret)
{
    return preferenceProcessor(var, ret);
}

void standardUpdateHandler(AsyncWebServerRequest &request)
{
    preferenceUpdateHandler(request);
}

#endif // TEMPLATEPROCESSORSC
#endif // MAINCPPFILE
