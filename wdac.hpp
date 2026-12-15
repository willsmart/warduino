#ifndef WDACH
#define WDACH

class WDac
{
    int8_t pin;
    uint16_t value_word;

public:
    WDac(int8_t pin)
    {
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, OUTPUT);
    };
    void setup(int8_t pin = -1)
    {
        if (pin >= 0)
            this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, OUTPUT);
    };
    void operator=(const float value)
    {
        set0to1(value);
    }
    void setWord(const int value)
    {
        value_word = (uint16_t)constrain(value, 0, (1 << 16) - 1);
    }
    void set0to1(const float value)
    {
        value_word = (uint16_t)(constrain(value, 0, 1) * ((1 << 16) - 1));
    }
    void tick()
    {
        if (this->pin < 0)
            return;

        uint32_t us = micros();
        digitalWrite(this->pin, (us & ((1 << 14) - 1)) < (value_word >> 2));
    };
};

#endif // WDACH
