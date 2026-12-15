#ifndef WMDNSH
#define WMDNSH

class WMDNS
{
public:
    static bool beginOnDomain(const char *domain, bool showMessageOnError = true)
    {
        if (!MDNS.begin(domain))
        {
            if (showMessageOnError)
                Serial.println("Error starting mDNS");
            return false;
        }
        else
        {
            MDNS.addService("http", "tcp", 80);
            return true;
        }
    }
};

#endif // WMDNSH
