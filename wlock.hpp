#ifndef WLOCKH
#define WLOCKH

#include "wservo.hpp"

class WLock
{
    WServo servo;

public:
    WLock(int pin) : servo(pin, 2000000)
    {
    }

    void operator=(bool locked)
    {
        servo = locked ? 0.8 : 0.2;
    }
    operator bool()
    {
        return servo < 0.5;
    }

    void tick()
    {
        servo.tick();
    }
};

#endif // WLOCKH
