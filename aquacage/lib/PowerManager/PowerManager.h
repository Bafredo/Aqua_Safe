#ifndef POWERMANAGER_H
#define POWERMANAGER_H

#include <Arduino.h>

struct PowerData {
    float batteryVoltage;
    float batteryPercentage;
    float solarVoltage;
    bool isCharging;
};

// Initializes the ADC pins for battery and solar monitoring
void PowerManager_Init();

// Reads the current power states
PowerData PowerManager_ReadAll();

#endif // POWERMANAGER_H
