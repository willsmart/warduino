#ifndef WI2CH
#define WI2CH

#include <Wire.h>

class WI2C;

struct WI2C_kvByte
{
    uint8_t registerAddress;
    uint8_t value;
    bool hasValue;
};
struct WI2C_kvWord
{
    uint8_t registerAddress;
    uint16_t value;
    bool hasValue;
};

class WI2C
{
    TwoWire &wire;
    uint8_t deviceAddress;

public:
    WI2C(TwoWire &awire, uint8_t adeviceAddress) : wire(awire), deviceAddress(adeviceAddress)
    {
    }

    uint8_t readByte(uint8_t registerAddress, uint8_t defaultValue = 0)
    {
        WI2C_kvByte kv = {registerAddress};
        return read(kv) ? kv.value : defaultValue;
    }

    uint16_t readWord(uint8_t registerAddress, uint16_t defaultValue = 1)
    {
        WI2C_kvWord kv = {registerAddress};
        return read(kv) ? kv.value : defaultValue;
    }

    void writeByte(uint8_t registerAddress, uint8_t value)
    {
        WI2C_kvByte kv = {registerAddress, value};
        write(kv);
    }

    bool read(WI2C_kvByte &kv)
    {
        wire.beginTransmission(deviceAddress);
        wire.write(kv.registerAddress);
        wire.endTransmission();
        wire.requestFrom(deviceAddress, (uint8_t)1);
        if (kv.hasValue = wire.available())
            kv.value = wire.read();
        return kv.hasValue;
    }

    bool read(WI2C_kvWord &kv)
    {
        wire.beginTransmission(deviceAddress);
        wire.write(kv.registerAddress);
        wire.endTransmission();
        wire.requestFrom(deviceAddress, (uint8_t)2);
        if (kv.hasValue = (wire.available() >= 2))
            kv.value = (((uint16_t)wire.read()) << 8) | wire.read();
        return kv.hasValue;
    }

    void write(WI2C_kvByte &kv)
    {
        Serial.print(kv.value);
        Serial.print(" -> [");
        Serial.print(kv.registerAddress);
        Serial.println("]");
        wire.beginTransmission(deviceAddress);
        wire.write(kv.registerAddress);
        wire.write(kv.value);
        wire.endTransmission();
    }

    void write(int kvCount, const WI2C_kvByte kv[])
    {
        wire.beginTransmission(deviceAddress);
        while (kvCount-- > 0)
        {
            wire.write(kv->registerAddress);
            wire.write(kv->value);
            kv++;
        }
        wire.endTransmission();
    }

    template <typename KV>
    bool read(int kvCount, KV *kv)
    {
        bool ret = true;
        while (kvCount-- > 0)
        {
            if (!read(*(kv++)))
                ret = false;
        }
        return ret;
    }

    template <typename KV>
    bool dump(int kvCount, KV *kv)
    {
        bool ret = true;
        while (kvCount-- > 0)
        {
            Serial.print("[");
            Serial.print(kv->registerAddress);
            Serial.print("]: ");
            if (kv->hasValue)
            {
                Serial.print("(");
                Serial.print(kv->value);
                Serial.print(") ");
            }
            Serial.print("-> ");
            WI2C_kvByte _kv = *kv;
            if (!read(_kv))
            {
                Serial.println("x");
                ret = false;
            }
            Serial.println(_kv.value);
            kv++;
        }
        return ret;
    }

    template <typename KV>
    bool verify(int kvCount, KV *expectedKv)
    {
        bool ret = true;
        WI2C_kvByte actualKv;
        while (kvCount-- > 0)
        {
            actualKv.registerAddress = expectedKv->registerAddress;
            if (!(expectedKv->hasValue = read(actualKv) && actualKv.value == expectedKv->value))
                ret = false;
            expectedKv++;
        }
        return ret;
    }

    template <typename KV>
    bool writeThenVerifyBytes(int kvCount, KV *kv)
    {
        write(kvCount, kv);
        return verify(kvCount, kv);
    }
};

#endif // WI2CH
