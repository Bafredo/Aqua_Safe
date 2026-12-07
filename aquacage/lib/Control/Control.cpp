#include "Control.h"
#include "../../include/config.h"

void Control_Init() {
    Serial.println("[Control] Initializing relays...");
    pinMode(PIN_RELAY_AERATION, OUTPUT);
    pinMode(PIN_RELAY_CIRC, OUTPUT);
    pinMode(PIN_RELAY_FEEDER, OUTPUT);
    pinMode(PIN_RELAY_FAN, OUTPUT);
    pinMode(PIN_RELAY_MOTOR, OUTPUT);
    
    // Default to off
    digitalWrite(PIN_RELAY_AERATION, LOW);
    digitalWrite(PIN_RELAY_CIRC, LOW);
    digitalWrite(PIN_RELAY_FEEDER, LOW);
    digitalWrite(PIN_RELAY_FAN, LOW);
    digitalWrite(PIN_RELAY_MOTOR, LOW);
}

static bool stateAeration = false;
static bool stateCirculation = false;
static bool stateFan = false;
static bool stateMotor = false;

void Control_SetAeration(bool state) {
    if (stateAeration != state) {
        stateAeration = state;
        digitalWrite(PIN_RELAY_AERATION, state ? HIGH : LOW);
        Serial.print("[Control] Aeration set to: ");
        Serial.println(state);
    }
}

void Control_SetCirculation(bool state) {
    if (stateCirculation != state) {
        stateCirculation = state;
        digitalWrite(PIN_RELAY_CIRC, state ? HIGH : LOW);
        Serial.print("[Control] Circulation set to: ");
        Serial.println(state);
    }
}

void Control_SetFan(bool state) {
    if (stateFan != state) {
        stateFan = state;
        digitalWrite(PIN_RELAY_FAN, state ? HIGH : LOW);
        Serial.print("[Control] Fan/Motor set to: ");
        Serial.println(state);
    }
}

void Control_SetMotor(bool state) {
    if (stateMotor != state) {
        stateMotor = state;
        digitalWrite(PIN_RELAY_MOTOR, state ? HIGH : LOW);
        Serial.print("[Control] Movement Motor set to: ");
        Serial.println(state);
    }
}

void Control_TriggerFeeding(uint32_t duration_ms) {
    Serial.println("[Control] Feeding started...");
    digitalWrite(PIN_RELAY_FEEDER, HIGH);
    // Note: Since we are running in a FreeRTOS task on the ESP32, 
    // vTaskDelay safely yields to other tasks while waiting.
    vTaskDelay(pdMS_TO_TICKS(duration_ms)); 
    digitalWrite(PIN_RELAY_FEEDER, LOW);
    Serial.println("[Control] Feeding stopped.");
}
