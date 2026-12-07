#include "PowerManager.h"
#include "../../include/config.h"

void PowerManager_Init() {
    Serial.println("[Power] Initializing battery and solar monitoring...");
    // ADC configuration can go here if specific attenuation is needed
    // analogSetPinAttenuation(PIN_BATT_VOLTAGE, ADC_11db);
}

PowerData PowerManager_ReadAll() {
    PowerData data;
    
    // Read raw ADC values
    int rawBatt = analogRead(PIN_BATT_VOLTAGE);
    int rawSolar = analogRead(PIN_SOLAR_VOLTAGE);
    
    // Example Voltage Divider Math
    // Assuming 3.3V reference, 12-bit ADC (4095)
    // Assuming a voltage divider for 12V battery (e.g. 10k and 1k) -> voltage = raw * (3.3/4095) * ((10+1)/1)
    
    // Stub conversions
    data.batteryVoltage = rawBatt * (3.3 / 4095.0) * 4.0; // Assume 4.2V max LiPo mapped via divider
    data.solarVoltage = rawSolar * (3.3 / 4095.0) * 6.0;  // Assume up to 18V solar mapped via divider
    
    // Calculate percentage based on a simple linear map (e.g., 3.2V = 0%, 4.2V = 100% for a single LiPo cell)
    data.batteryPercentage = ((data.batteryVoltage - 3.2) / (4.2 - 3.2)) * 100.0;
    if (data.batteryPercentage > 100.0) data.batteryPercentage = 100.0;
    if (data.batteryPercentage < 0.0) data.batteryPercentage = 0.0;
    
    // Simple charge detection: Solar voltage > Battery Voltage + threshold
    data.isCharging = (data.solarVoltage > (data.batteryVoltage + 0.5));
    
    return data;
}
