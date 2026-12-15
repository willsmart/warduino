#ifndef WSERVOH
#define WSERVOH

// Super dumb servo driving class (tuned for my S3002 servos). Copyright Will Smart 2023. MIT licence
// This is powered by a regular timer which provides the rough current time in micros. Optimised for easy
//
//
// Usage:
//
// #include "wservo.h"
// WServo(D0);
//
///// In timer handler:
// servo.tick();
//
///// In some function to set servo:
//  servo = 0.5;
//    or
//  servo.setWord(32767);

#define mapWordToS3002ServoMicros(__value) (map(long(__value), 0, (1 << 16) - 1, 760, 2350))
#define servoPhaseMicros(__us) ((__us) & ((1 << 14) - 1))
#define servoCycleMicros(__us) ((__us) & ~((1 << 14) - 1))

class WServo
{
    int8_t pin;
    uint16_t value_word;
    bool isOn = false;
    int32_t idleTimeout, onAt = 0;

public:
    WServo(int8_t pin, int32_t idleTimeout = -1)
    {
        this->idleTimeout = idleTimeout;
        this->pin = pin;
        if (this->pin >= 0)
            pinMode(this->pin, OUTPUT);
    };
    void setup(int8_t pin = -1, int32_t idleTimeout = -1)
    {
        if (idleTimeout >= 0)
            this->idleTimeout = idleTimeout;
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
        this->isOn = true;
        this->onAt = servoCycleMicros(micros());
        value_word = (uint16_t)constrain(value, 0, (1 << 16) - 1);
    }
    void set0to1(const float value)
    {
        this->isOn = true;
        this->onAt = servoCycleMicros(micros());
        value_word = (uint16_t)(constrain(value, 0, 1) * ((1 << 16) - 1));
    }
    void idle()
    {
        this->isOn = false;
    }
    void go()
    {
        this->isOn = true;
        this->onAt = servoCycleMicros(micros());
    }
    void tick()
    {
        if (this->pin < 0)
            return;

        uint32_t us = micros();
        if (this->idleTimeout > 0 && (servoCycleMicros(us) - this->onAt) > this->idleTimeout)
            this->isOn = false;
        digitalWrite(this->pin, this->isOn && (servoPhaseMicros(us) < mapWordToS3002ServoMicros(value_word)));
    };
    operator float()
    {
        return this->asFloat();
    }
    uint16_t asWord()
    {
        return this->value_word;
    }
    float asFloat()
    {
        return float(this->value_word) / 65536.0f;
    }
};

#endif // WSERVOH
