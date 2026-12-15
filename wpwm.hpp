#ifndef WPWMH
#define WPWMH

class WPwm;
typedef void (*wpwm_waveTickCallback)(WPwm &);

// Super dumb Pwm driving class. Copyright Will Smart 2023. MIT licence
// This is powered by a regular timer which provides the rough current time in micros. Optimised for easy
//
//
// Usage:
//
// #include "wPwm.h"
// WPwm(D0, 10000); // for 100Hz
// WPwm(D0, 1000000); // for 1Hz
//
///// In timer handler:
// Pwm.tick();
//
///// In some function to set Pwm:
//  Pwm = 0.5;
//    or
//  Pwm.setWord(32767);
//
///// In some function to set Pwm:
//  Pwm = 0.5;
//    or
//  Pwm.setWord(32767);

#define mapWordToMicros(__value) (map(long(__value), 0, (1 << 16) - 1, 0, periodMicros))
#define phaseMicros(__us) ((__us) % periodMicros)

class WPwm
{
    int8_t pin;
    uint16_t value_word;
    bool bOn = false;
    uint32_t periodMicros, timeoutMicros;

    uint32_t phaseWas = 0, lastSetAt = 0;

public:
    wpwm_waveTickCallback waveTickCallback = NULL;

    WPwm(int8_t pin, int32_t periodMicros = 1000, int32_t timeoutMicros = 0, wpwm_waveTickCallback waveTickCallback = NULL)
    {
        this->waveTickCallback = waveTickCallback;
        this->periodMicros = periodMicros;
        this->timeoutMicros = timeoutMicros;
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, OUTPUT);
        lastSetAt = micros();
    };
    void setup(int8_t pin = -1, int32_t periodMicros = -1, int32_t timeoutMicros = -1)
    {
        if (periodMicros >= 0)
            this->periodMicros = periodMicros;
        if (timeoutMicros >= 0)
            this->timeoutMicros = timeoutMicros;
        if (pin >= 0)
            this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, OUTPUT);
        lastSetAt = micros();
    };
    void operator=(const float value)
    {
        set0to1(value);
    }
    void setWord(const int value, bool turnOnIfOff = true)
    {
        if (turnOnIfOff)
            this->bOn = true;
        value_word = (uint16_t)constrain(value, 0, (1 << 16) - 1);
        lastSetAt = micros();
    }
    void setByte(const int value, bool turnOnIfOff = true)
    {
        setWord(value << 8, turnOnIfOff);
    }
    void set0to1(const float value, bool turnOnIfOff = true)
    {
        if (turnOnIfOff)
            this->bOn = true;
        value_word = (uint16_t)(constrain(value, 0, 1) * ((1 << 16) - 1));
        lastSetAt = micros();
    }
    void setDouble(const double value, bool turnOnIfOff = true)
    {
        if (turnOnIfOff)
            this->bOn = true;
        value_word = (uint16_t)(constrain(value, 0, 1) * ((1 << 16) - 1));
        lastSetAt = micros();
    }
    void setPeriodMicros(const uint32_t periodMicros)
    {
        this->periodMicros = periodMicros;
    }
    void off()
    {
        this->bOn = false;
    }
    void on(bool bOn = true)
    {
        this->bOn = bOn;
    }
    bool isOn()
    {
        return this->bOn;
    }
    void tick()
    {
        if (this->pin < 0)
            return;

        uint32_t us = micros(), phase_us = phaseMicros(us);

        digitalWrite(this->pin, this->bOn && value_word && (phase_us <= mapWordToMicros(value_word)));

        if (bOn && timeoutMicros && us - lastSetAt > timeoutMicros)
            bOn = false;

        if (waveTickCallback && phase_us < phaseWas)
            waveTickCallback(*this);
        phaseWas = phase_us;
    };
    operator float()
    {
        return this->asFloat();
    }
    operator double()
    {
        return this->asDouble();
    }
    uint16_t asWord()
    {
        return this->value_word;
    }
    uint8_t asByte()
    {
        return this->value_word >> 8;
    }
    float asFloat()
    {
        return float(this->value_word) / 65536.0f;
    }
    double asDouble()
    {
        return double(this->value_word) / 65536.0f;
    }
};

#endif // WPWMH
