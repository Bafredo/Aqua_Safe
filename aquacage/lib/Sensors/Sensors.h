#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

struct SensorData {
    float temperature;
    float dissolvedOxygen;
    float pH;
    float electricalConductivity;
    float turbidity;
};

// Initializes all sensors (DS18B20, EC, etc.)
void Sensors_Init();

// Reads all sensors and returns the aggregated data
SensorData Sensors_ReadAll();

// Specific getters if needed
float Sensors_GetTemperature();
float Sensors_GetEC();

#endif // SENSORS_H
