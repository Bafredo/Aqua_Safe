#ifndef POSITIONING_H
#define POSITIONING_H

#include <Arduino.h>

struct PositionData {
    double latitude;
    double longitude;
    float heading;
    float speed;
};

// Initializes GPS and Digital Compass/IMU
void Positioning_Init();

// Gets the latest GPS and compass data
PositionData Positioning_GetLocation();

// Checks if the cage is within the approved operational boundary
bool Positioning_IsWithinGeofence(PositionData currentPos);

// Commands the cage to move to a specific coordinate
void Positioning_MoveTo(double targetLat, double targetLon);

#endif // POSITIONING_H
