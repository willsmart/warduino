#ifndef WEDGEBLIPH
#define WEDGEBLIPH

#include "wdebounce.hpp"

class WEdgeBlip;

typedef void (*wedgeblip_listener)(bool on, bool blipping, WEdgeBlip &wedgeblip);

class WEdgeBlip
{
    int8_t pin;
    uint32_t blipMicros;
    uint32_t waitAfterOffMicros;
    uint32_t waitAfterOnMicros;
    wedgeblip_listener listener;
    bool on = false, blipping = false, waiting = false;
    uint32_t changeAt;
    WDebounce wdebounce;

public:
    WEdgeBlip(int8_t pin = -1, uint32_t bounceMicros = 200000, uint32_t blipMicros = 500000, uint32_t waitAfterOffMicros = 20000000, uint32_t waitAfterOnMicros = 20000000) : wdebounce(pin, bounceMicros)
    {
        this->blipMicros = blipMicros;
        this->waitAfterOffMicros = waitAfterOffMicros;
        this->waitAfterOnMicros = waitAfterOnMicros;
    }
    void setBlipMicros(uint32_t blipMicros)
    {
        this->blipMicros = blipMicros;
    }
    void setWaitAfterOffMicros(uint32_t waitAfterOffMicros)
    {
        this->waitAfterOffMicros = waitAfterOffMicros;
    }
    void setWaitAfterOnMicros(uint32_t waitAfterOnMicros)
    {
        this->waitAfterOnMicros = waitAfterOnMicros;
    }
    void setListener(const wedgeblip_listener &cb)
    {
        this->listener = cb;
    }

    operator bool()
    {
        return this->on;
    }
    bool isOn()
    {
        return this->on;
    }
    bool isBlipping()
    {
        return this->blipping;
    }
    bool isWaiting()
    {
        return this->waiting;
    }

    void tick()
    {
        wdebounce.tick();
        if (this->blipping)
        {
            if (micros() - this->changeAt < this->blipMicros)
                return;
            if (this->listener)
                this->listener(this->on, false, *this);
            this->blipping = false;
        }
        if (this->waiting)
        {
            if (micros() - this->changeAt < (this->on ? this->waitAfterOnMicros : this->waitAfterOffMicros))
                return;
            this->waiting = false;
        }
        if (this->on != wdebounce.isOn())
        {
            this->on = wdebounce.isOn();
            this->blipping = this->waiting = true;
            this->changeAt = micros();
            if (this->listener)
                this->listener(this->on, true, *this);
        }
    }
};

#endif // WEDGEBLIPH
