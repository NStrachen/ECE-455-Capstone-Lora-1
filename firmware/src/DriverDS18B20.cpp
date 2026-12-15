#include "configuration.h"

#if defined(RAK11310)

#include "DriverDS18B20.h"

#include <cmath>
#include <cstring>

namespace
{
bool isValidTemperature(float temperature)
{
    return temperature != DEVICE_DISCONNECTED_C && std::isfinite(temperature) && temperature >= -55.0f && temperature <= 125.0f;
}
} // namespace

// const DeviceAddress OLD_ECE455_DS18B20_ADDRESSES[] = {
//     {0x28, 0x32, 0x2B, 0xFD, 0x0A, 0x00, 0x00, 0x93}, // 0 - bottom / end
//     {0x28, 0x28, 0xDF, 0xBD, 0x0B, 0x00, 0x00, 0xF5}, // 1
//     {0x28, 0x42, 0x47, 0xBD, 0x0B, 0x00, 0x00, 0x70}, // 2
//     {0x28, 0x13, 0xD9, 0xFC, 0x0A, 0x00, 0x00, 0xB8}, // 3
//     {0x28, 0xB3, 0x50, 0xBD, 0x0B, 0x00, 0x00, 0x18}, // 4
//     {0x28, 0x60, 0xA7, 0xBE, 0x0B, 0x00, 0x00, 0xFA}, // 5
//     {0x28, 0x1A, 0x61, 0xBD, 0x0B, 0x00, 0x00, 0x9B}, // 6
//     {0x28, 0xB5, 0x54, 0xBD, 0x0B, 0x00, 0x00, 0xB5}, // 7
//     {0x28, 0x17, 0x68, 0xBD, 0x0B, 0x00, 0x00, 0x22}, // 8
//     {0x28, 0x79, 0x6E, 0xFC, 0x0A, 0x00, 0x00, 0xAA}, // 9
//     {0x28, 0xD9, 0x69, 0xBD, 0x0B, 0x00, 0x00, 0x63}, // 10
//     {0x28, 0x01, 0x68, 0xBD, 0x0B, 0x00, 0x00, 0xCB}, // 11
//     {0x28, 0xC4, 0x57, 0xBB, 0x0B, 0x00, 0x00, 0x5D}, // 12
//     {0x28, 0x02, 0x6D, 0xBD, 0x0B, 0x00, 0x00, 0x40}, // 13 - top / front
// };

OneWire DriverDS18B20::oneWire(DS18B20_PIN);
DallasTemperature DriverDS18B20::sensors(&oneWire);

uint8_t TRUE_DS18B20_SENSOR_COUNT = DS18B20_SENSOR_COUNT;

void formatAddress(const DeviceAddress addr, char out[24]) {
    for (int i = 0; i < 8; ++i) {
        snprintf(out + (i * 3), 4, "%02X%s", addr[i], (i < 7) ? " " : "");
    }
}

bool DriverDS18B20::getDeviceAddresses() {
    DeviceAddress addr;
    for (size_t i = 0; i < TRUE_DS18B20_SENSOR_COUNT; i++) {
        sensors.getAddress(addr, i);
        std::memcpy(ECE455_DS18B20_ADDRESSES[i], addr, sizeof(DeviceAddress));
    }
    return true;
}

void DriverDS18B20::init() {
    sensors.begin();
    TRUE_DS18B20_SENSOR_COUNT = sensors.getDeviceCount();
    ECE455_DS18B20_ADDRESSES = new DeviceAddress[TRUE_DS18B20_SENSOR_COUNT];
    getDeviceAddresses();
}

float DriverDS18B20::readOneTemperature(size_t idx, bool controlPower) {
    if (idx >= TRUE_DS18B20_SENSOR_COUNT) {
        LOG_ERROR("DS18B20 sensor index out of range: %zu", idx);
        return DEVICE_DISCONNECTED_C;
    }

    if (controlPower) {
        // 1. Enable switched 3.3V power rail (3V3_S)
        pinMode(PIN_3V3_S_EN, OUTPUT);
        digitalWrite(PIN_3V3_S_EN, HIGH);
        // 2. Allow sensor time to stabilize after power-up
        delay(50);
    }

    // 3. request conversion, and read temperature
    sensors.requestTemperatures();
    char addrStr[24];
    formatAddress(ECE455_DS18B20_ADDRESSES[idx], addrStr);
    LOG_DEBUG("Reading DS18B20 Address: %s", addrStr);
    float tempC = sensors.getTempC(ECE455_DS18B20_ADDRESSES[idx]);

    // 4. Cut power to 3V3_S to minimize idle current drain
    if (controlPower) digitalWrite(PIN_3V3_S_EN, LOW);

    if (!isValidTemperature(tempC)) {
        LOG_WARN("DS18B20 %zu temperature reading invalid: %.2f C", idx, tempC);
        return DEVICE_DISCONNECTED_C;
    }

    return tempC;
}

bool DriverDS18B20::readAllTemperatures(float* temps, bool controlPower) {

    if (temps == nullptr) {
        LOG_ERROR("DS18B20 temperature output buffer is null");
        return false;
    }

    if (controlPower) {
        // 1. Enable switched 3.3V power rail (3V3_S)
        pinMode(PIN_3V3_S_EN, OUTPUT);
        digitalWrite(PIN_3V3_S_EN, HIGH);
        // 2. Allow sensor time to stabilize after power-up
        delay(50);
    }

    sensors.requestTemperatures();
    size_t validCount = 0;
    // Assuming the sensor count macro is the intended number
    for (size_t i = 0; i < DS18B20_SENSOR_COUNT; i++) {
        delay(40);
        if (i >= TRUE_DS18B20_SENSOR_COUNT) {
            temps[i] = DEVICE_DISCONNECTED_C;
            continue;
        }

        char addrStr[24];
        formatAddress(ECE455_DS18B20_ADDRESSES[i], addrStr);
        LOG_DEBUG("Reading DS18B20 Address: %s", addrStr);

        float tempC = sensors.getTempC(ECE455_DS18B20_ADDRESSES[i]);

        if (!isValidTemperature(tempC)) {
            LOG_WARN("DS18B20 %zu temperature reading invalid: %.2f C", i, tempC);
            temps[i] = DEVICE_DISCONNECTED_C;
            continue;
        }

        LOG_INFO("DS18B20 %zu Temperature: %.2f C", i, tempC);
        temps[i] = tempC;
        validCount++;
    }

    if (controlPower) digitalWrite(PIN_3V3_S_EN, LOW);

    if (validCount == 0) {
        LOG_ERROR("DS18B20 temperature string has no valid readings");
        return false;
    }
    if (validCount != TRUE_DS18B20_SENSOR_COUNT) {
        LOG_WARN("DS18B20 temperature string partial: %u/%u readings valid",
                 static_cast<unsigned>(validCount), static_cast<unsigned>(TRUE_DS18B20_SENSOR_COUNT));
    }
    return true;
}

#endif