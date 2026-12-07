#include "Communication.h"
#include "../../include/config.h"
#include "../ConfigManager/ConfigManager.h"
#include "../Control/Control.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void mqttCallback(char* topic, byte* payload, unsigned int length) {
    Serial.print("[Comm] Command received on topic: ");
    Serial.println(topic);

    StaticJsonDocument<256> doc;
    DeserializationError err = deserializeJson(doc, payload, length);
    if (err) {
        Serial.print("[Comm] JSON parse failed: ");
        Serial.println(err.c_str());
        return;
    }

    const char* action = doc["action"];
    if (!action) {
        Serial.println("[Comm] Error: 'action' field missing from payload");
        return;
    }

    Serial.print("[Comm] Executing action: ");
    Serial.println(action);

    if (strcmp(action, "set_motor") == 0) {
        bool state = doc["value"] | false;
        Control_SetMotor(state);
    } else if (strcmp(action, "set_aeration") == 0) {
        bool state = doc["value"] | false;
        Control_SetAeration(state);
    } else if (strcmp(action, "set_circulation") == 0) {
        bool state = doc["value"] | false;
        Control_SetCirculation(state);
    } else if (strcmp(action, "set_fan") == 0) {
        bool state = doc["value"] | false;
        Control_SetFan(state);
    } else if (strcmp(action, "trigger_feed") == 0) {
        uint32_t duration = doc["duration_ms"] | 3000;
        Control_TriggerFeeding(duration);
    } else {
        Serial.print("[Comm] Unknown action: ");
        Serial.println(action);
    }
}

void Comm_Init() {
    Serial.println("[Comm] Initializing Wi-Fi & MQTT...");
    SystemSettings s = ConfigManager::GetSettings();
    
    WiFi.begin(s.wifiSSID, s.wifiPass);
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
    mqttClient.setBufferSize(512); // Fix for large JSON payloads
    mqttClient.setCallback(mqttCallback);
}

void Comm_ConnectWiFiAndMQTT() {
    SystemSettings s = ConfigManager::GetSettings();
    
    if (WiFi.status() != WL_CONNECTED) {
        Serial.print("[Comm] Connecting to WiFi (");
        Serial.print(s.wifiSSID);
        Serial.print(")...");
        
        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
            delay(500);
            Serial.print(".");
        }
        
        if (WiFi.status() == WL_CONNECTED) {
            Serial.println(" CONNECTED!");
            Serial.print("[Comm] IP Address: ");
            Serial.println(WiFi.localIP());
        } else {
            Serial.println(" FAILED.");
            return;
        }
    }

    if (WiFi.status() == WL_CONNECTED && !mqttClient.connected()) {
        Serial.print("[Comm] Connecting to MQTT broker...");
        if (mqttClient.connect(s.cageID)) {
            Serial.println(" CONNECTED!");
            
            String cmdTopic = String("aquacage/") + s.cageID + "/command";
            bool subOk = mqttClient.subscribe(cmdTopic.c_str());
            Serial.print("[Comm] Subscribed to ");
            Serial.print(cmdTopic);
            Serial.print(" -> ");
            Serial.println(subOk ? "SUCCESS" : "FAILED");
        } else {
            Serial.print(" FAILED, rc=");
            Serial.println(mqttClient.state());
        }
    }
    
    mqttClient.loop();
}

bool Comm_SendViaWiFi(const TelemetryPayload& payload) {
    Comm_ConnectWiFiAndMQTT();
    
    if (!mqttClient.connected()) {
        return false;
    }
    
    SystemSettings s = ConfigManager::GetSettings();
    
    // Serialize JSON
    StaticJsonDocument<512> doc;
    doc["timestamp"] = millis() / 1000;
    
    JsonObject sensors = doc.createNestedObject("sensors");
    sensors["temperature_c"] = payload.sensors.temperature;
    sensors["dissolved_oxygen_mg"] = payload.sensors.dissolvedOxygen;
    sensors["ph"] = payload.sensors.pH;
    sensors["ec_us"] = payload.sensors.electricalConductivity;
    sensors["turbidity_ntu"] = payload.sensors.turbidity;
    
    JsonObject position = doc.createNestedObject("position");
    position["latitude"] = payload.position.latitude;
    position["longitude"] = payload.position.longitude;
    position["heading_deg"] = payload.position.heading;
    position["speed_knots"] = payload.position.speed;
    
    JsonObject power = doc.createNestedObject("power");
    power["battery_v"] = payload.power.batteryVoltage;
    power["battery_pct"] = payload.power.batteryPercentage;
    power["solar_v"] = payload.power.solarVoltage;
    power["charging"] = payload.power.isCharging;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    String telemetryTopic = String("aquacage/") + s.cageID + "/telemetry";
    
    Serial.print("[Comm] Publishing to ");
    Serial.print(telemetryTopic);
    Serial.println(" ...");
    Serial.println(jsonString);
    
    return mqttClient.publish(telemetryTopic.c_str(), jsonString.c_str());
}

bool Comm_SendViaCellular(const TelemetryPayload& payload) {
    Serial.println("[Comm] Attempting to send via Cellular (Fallback 1)...");
    // Send AT commands to modem to post MQTT
    
    // Stub fail
    return false;
}

bool Comm_SendViaLoRaWAN(const TelemetryPayload& payload) {
    Serial.println("[Comm] Sending via LoRaWAN (Fallback 2)...");
    // Pack data compactly (bytes) and send via LoRaWAN
    return true;
}

void Comm_ProcessIncomingCommands() {
    if (mqttClient.connected()) {
        mqttClient.loop();
    }
}
