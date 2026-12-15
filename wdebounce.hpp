#ifndef WDEBOUNCEH
#define WDEBOUNCEH

class WDebounce;

typedef void (*wdebounce_listener)(bool on, WDebounce &wdebounce);

class WDebounce
{
    int8_t pin;
    uint32_t bounceMicros;
    wdebounce_listener listener;
    bool on = false, isChanging;
    uint32_t changeAt;
    bool activeLow;

public:
    WDebounce(int8_t pin = -1, uint32_t bounceMicros = 200000, uint8_t pinInputMode = INPUT, bool aactiveLow = false)
    {
        this->activeLow = aactiveLow;
        this->bounceMicros = bounceMicros;
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, pinInputMode);
    }
    int8_t getPin() { return this->pin; }
    void setPin(int8_t pin, uint8_t pinInputMode = INPUT)
    {
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, pinInputMode);
    }
    void setBounceMicros(uint32_t bounceMicros)
    {
        this->bounceMicros = bounceMicros;
    }
    void setListener(const wdebounce_listener &cb)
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

        bool isHigh = activeLow ? !digitalRead(this->pin) : digitalRead(this->pin);
        if (isHigh == this->on)
        {
            // pin state matches on state. Cancel debounce timer
            this->isChanging = false;
            return;
        }
        if (!this->isChanging)
        {
            // pin state different to on state but no timer started. Start it;
            this->isChanging = true;
            this->changeAt = micros();
            return;
        }
        if (micros() - this->changeAt < this->bounceMicros)
            return;

        this->on = isHigh;
        this->isChanging = false;
        if (this->listener)
            this->listener(isHigh, *this);
    }
};

#endif // WDEBOUNCEH
