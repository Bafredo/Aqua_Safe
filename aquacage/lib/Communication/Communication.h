#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <Arduino.h>
#include "Sensors.h"
#include "Positioning.h"
#include "../PowerManager/PowerManager.h"

struct TelemetryPayload {
    SensorData sensors;
    PositionData position;
    PowerData power;
};

// Initializes all communication hardware (WiFi, LoRa, Cellular)
void Comm_Init();

// Attempts to send payload via Wi-Fi/MQTT. Returns true if successful.
bool Comm_SendViaWiFi(const TelemetryPayload& payload);

// Attempts to send payload via Cellular (LTE/GPRS). Returns true if successful.
bool Comm_SendViaCellular(const TelemetryPayload& payload);

// Attempts to send payload via LoRaWAN. Returns true if successful.
bool Comm_SendViaLoRaWAN(const TelemetryPayload& payload);

// Process any incoming commands from cloud (e.g., manual override)
void Comm_ProcessIncomingCommands();

#endif // COMMUNICATION_H
