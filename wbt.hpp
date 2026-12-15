#ifndef WBTH
#define WBTH

#include <BluetoothSerial.h>
#include <ArduinoBLE.h>

class WBluetoothScanner;
class WBluetoothWatcher;

typedef std::function<void(BTAdvertisedDevice &dev)> WBluetoothAdCallback;
typedef std::function<void(WBluetoothWatcher &watcher, bool inRange)> WBluetoothWatcherCallback;

typedef std::function<void(BTAdvertisedDevice &dev)> WBluetoothAdCallback;

class WBluetoothScanner
{
public:
    bool ok = false, scanning = false;
    BluetoothSerial SerialBT;
    WBluetoothAdCallback adCallback;
    WBluetoothScanner(WBluetoothAdCallback aadCallback) : adCallback(aadCallback)
    {
        SerialBT.begin("ESP32btscan");
    }
    // }
    // void start()
    // {
    //     if (!ok)
    //     {
    //         ok = BLE.begin();
    //         if (!ok)
    //         {
    //             Serial.println("starting Bluetooth® Low Energy module failed!");
    //             return;
    //         }
    //     }
    //     if (scanning)
    //         return;
    //     scanning = SerialBT.discoverAsync(btAdvertisedDeviceFound);
    //     BLE.scan(true);
    //     scanning = true;
    // }
    // void stop()
    // {
    //     if (!scanning)
    //         return;
    //     BLE.stopScan();
    //     scanning = false;
    // }
    void scan(uint32_t timeoutMillis = 5000)
    {
        BTScanResults *pResults = SerialBT.discover(timeoutMillis);
        if (!pResults)
            return;
        for (int i = 0; i < pResults->getCount(); i++)
        {
            if (!pResults->getDevice(i))
                continue;
            BTAdvertisedDevice &device = *pResults->getDevice(i);
            Serial.println(device.getName().c_str());
            if (adCallback)
                adCallback(device);
        }
    }
};

class WBluetoothWatcher;

typedef std::function<void(WBluetoothWatcher &watcher, bool inRange)> WBluetoothWatcherCallback;

class WBluetoothWatcher
{
public:
    bool watchInRangeReported = false;
    bool watchInRange = false;
    uint32_t watchInRangeAt;

    const char *deviceAddress;
    uint32_t maxExpectedPingMillis;
    WBluetoothWatcherCallback callback;
    WBluetoothWatcher(const char adeviceAddress[], WBluetoothWatcherCallback acallback, WBluetoothScanner &scanner, uint32_t amaxExpectedPingMillis = 5000) : deviceAddress(adeviceAddress), callback(acallback), maxExpectedPingMillis(amaxExpectedPingMillis)
    {
        scanner.adCallback = [&](BTAdvertisedDevice &device)
        { deviceFound(device); };
    }
    WBluetoothWatcher(const char adeviceAddress[], WBluetoothWatcherCallback acallback, uint32_t amaxExpectedPingMillis = 5000) : deviceAddress(adeviceAddress), callback(acallback), maxExpectedPingMillis(amaxExpectedPingMillis)
    {
    }

    void deviceFound(BTAdvertisedDevice &device)
    {
        Serial.print("> ");
        Serial.print(device.getAddress().toString());
        Serial.print(" -- ");
        Serial.println(device.getName().c_str());

        if (!watchInRange && device.getAddress().toString() == deviceAddress)
        {
            Serial.println("on");
            watchInRangeAt = micros();
        }
    }

    bool tick()
    {
        if (watchInRange && micros() - watchInRangeAt > maxExpectedPingMillis)
        {
            Serial.println("off");
            watchInRange = false;
        }

        if (watchInRange != watchInRangeReported)
        {
            watchInRangeReported = watchInRange;
            if (callback)
                callback(*this, watchInRange);
        }
        return watchInRange;
    }
};

#endif // WBTH
