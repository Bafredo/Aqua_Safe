#include "Positioning.h"
#include "../../include/config.h"

// Stubs for TinyGPS++ and I2C Compass
// #include <TinyGPS++.h>
// #include <Wire.h>

void Positioning_Init() {
    Serial.println("[Positioning] Initializing GPS and Compass...");
    // Serial2.begin(9600, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
    // Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
}

PositionData Positioning_GetLocation() {
    PositionData pos;
    // Hardcoded Kakamega, Kenya coordinates
    pos.latitude = 0.2827;
    pos.longitude = 34.7519;
    pos.heading = 90.0;
    pos.speed = 0.5;
    return pos;
}

bool Positioning_IsWithinGeofence(PositionData currentPos) {
    // Stub logic: check if distance from center < radius
    return true; 
}

void Positioning_MoveTo(double targetLat, double targetLon) {
    Serial.print("[Positioning] Moving to: ");
    Serial.print(targetLat);
    Serial.print(", ");
    Serial.println(targetLon);
    // Logic to calculate heading difference and activate thrusters/motors
}
