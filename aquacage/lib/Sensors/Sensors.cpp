#include "Sensors.h"
#include "../../include/config.h"

#include <OneWire.h>
#include <DallasTemperature.h>

static OneWire oneWire(PIN_TEMP_DS18B20);
static DallasTemperature ds18b20(&oneWire);
static float lastValidTemp = 25.5;

void Sensors_Init() {
    Serial.println("[Sensors] Initializing DS18B20 and ADC pins...");
    pinMode(PIN_EC_POWER_1, OUTPUT);
    pinMode(PIN_EC_POWER_2, OUTPUT);
    
    ds18b20.begin();
    ds18b20.setResolution(10); // 10-bit resolution = ~187ms conversion time
    ds18b20.setWaitForConversion(true);
    
    uint8_t count = ds18b20.getDeviceCount();
    Serial.print("[Sensors] Found ");
    Serial.print(count);
    Serial.println(" DS18B20 sensor(s) on GPIO 4");
}

float Sensors_GetTemperature() {
    ds18b20.requestTemperatures();
    float tempC = ds18b20.getTempCByIndex(0);
    
    if (tempC == DEVICE_DISCONNECTED_C || tempC < -50.0 || tempC > 125.0) {
        return lastValidTemp;
    }
    
    lastValidTemp = tempC;
    return tempC; 
}

float Sensors_GetEC() {
    // Stub for DIY EC logic
    // 1. Set PIN_EC_POWER_1 HIGH, 2 LOW
    // 2. Read PIN_EC_READ
    // 3. Set PIN_EC_POWER_1 LOW, 2 HIGH
    // 4. Set both LOW
    // 5. Calculate EC with temperature compensation
    return 1200.0; // uS/cm
}

SensorData Sensors_ReadAll() {
    SensorData data;
    data.temperature = Sensors_GetTemperature(); // Dynamic
    
    // Analog pH reading - Dynamic (assuming proper calibration)
    data.pH = analogRead(PIN_PH_READ) * (14.0 / 4095.0);             
    
    // Hardcoded Kakamega environmental data
    data.electricalConductivity = 150.0; // uS/cm (Typical Lake Victoria basin freshwater)
    data.dissolvedOxygen = 6.5;          // mg/L (Healthy oxygen level)
    data.turbidity = 20.0;               // NTU (Slightly cloudy)
    
    return data;
}
