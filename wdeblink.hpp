#ifndef WDEBLINKH
#define WDEBLINKH

typedef void (*wdeblink_listener)(bool on, WDeblink &wdeblink);

class WDeblink
{
    int8_t pin;
    uint32_t blinkMicros;
    wdeblink_listener listener;
    bool on = false, isLow;
    uint32_t lowAt;

public:
    WDeblink(int8_t pin = -1, uint32_t blinkMicros = 3000000)
    {
        this->blinkMicros = blinkMicros;
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, INPUT);
    }
    int8_t getPin() { return this->pin; }
    void setPin(int8_t pin)
    {
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, INPUT);
    }
    void setBlinkMicros(uint32_t blinkMicros)
    {
        this->blinkMicros = blinkMicros;
    }
    void setListener(const wdeblink_listener &cb)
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

    void tick()
    {
        if (this->pin < 0)
            return;

        if (digitalRead(this->pin))
        {
            if (this->on)
                return;
            this->on = true;
            this->isLow = false;
            if (this->listener)
                this->listener(true, *this);
        }
        else
        {
            if (!this->on)
                return;
            if (!this->isLow)
            {
                this->isLow = true;
                this->lowAt = micros();
                return;
            }
            if (micros() - this->lowAt > this->blinkMicros)
            {
                this->on = true;
                if (this->listener)
                    this->listener(false, *this);
            }
        }
    }
};

#endif // WDEBLINKH
