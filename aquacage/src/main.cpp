#include <Arduino.h>

// Include module ports (interfaces)
#include "Sensors.h"
#include "Control.h"
#include "Positioning.h"
#include "Communication.h"
#include "config.h"

// Configuration & WebUI
#include "../lib/ConfigManager/ConfigManager.h"
#include "../lib/WebUI/WebUI.h"
#include "../lib/PowerManager/PowerManager.h"

// FreeRTOS Task Handles
TaskHandle_t SensorTask;
TaskHandle_t ControlTask;
TaskHandle_t PositioningTask;
TaskHandle_t CommTask;
TaskHandle_t PowerTask;

// Global Data Structures & Mutexes
SensorData currentSensorData;
PositionData currentPositionData;
PowerData currentPowerData;

SemaphoreHandle_t sensorMutex;
SemaphoreHandle_t positionMutex;
SemaphoreHandle_t powerMutex;

void TaskSensors(void *pvParameters) {
  (void)pvParameters;
  Sensors_Init();
  
  for (;;) {
    SensorData newData = Sensors_ReadAll();
    
    if (xSemaphoreTake(sensorMutex, portMAX_DELAY)) {
        currentSensorData = newData;
        xSemaphoreGive(sensorMutex);
    }
    
    // Check for critical conditions (e.g. Temp too high)
    if (newData.temperature > 30.0) {
       // Alert condition
    }

    vTaskDelay(pdMS_TO_TICKS(1000)); // Poll every 1 second
  }
}

void TaskPower(void *pvParameters) {
  (void)pvParameters;
  PowerManager_Init();
  
  for (;;) {
    PowerData newData = PowerManager_ReadAll();
    
    if (xSemaphoreTake(powerMutex, portMAX_DELAY)) {
        currentPowerData = newData;
        xSemaphoreGive(powerMutex);
    }
    
    // Critical battery check
    if (newData.batteryPercentage < 10.0 && !newData.isCharging) {
        // e.g. Enter deep sleep or disable hungry components
    }

    vTaskDelay(pdMS_TO_TICKS(1000)); // Poll every 1 second
  }
}

void TaskControl(void *pvParameters) {
  (void)pvParameters;
  Control_Init();
  
  for (;;) {
    SystemSettings settings = ConfigManager::GetSettings();
    
    SensorData localSensorData;
    if (xSemaphoreTake(sensorMutex, portMAX_DELAY)) {
        localSensorData = currentSensorData;
        xSemaphoreGive(sensorMutex);
    }

    // Basic automation logic based on latest sensor data
    if (settings.enableAeration) {
        if (localSensorData.dissolvedOxygen < 4.0) { 
           Control_SetAeration(true);
        } else if (localSensorData.dissolvedOxygen > 6.0) {
           Control_SetAeration(false);
        }
    } else {
        Control_SetAeration(false);
    }
    
    if (!settings.enableCirculation) {
        Control_SetCirculation(false);
    }
    
    // Fan/Motor logic based on temperature threshold
    if (localSensorData.temperature > 28.0) {
        Control_SetFan(true);
    } else if (localSensorData.temperature < 27.0) {
        Control_SetFan(false);
    }

    vTaskDelay(pdMS_TO_TICKS(1000)); // Check every second
  }
}

void TaskPositioning(void *pvParameters) {
  (void)pvParameters;
  Positioning_Init();
  
  for (;;) {
    PositionData newData = Positioning_GetLocation();
    
    if (xSemaphoreTake(positionMutex, portMAX_DELAY)) {
        currentPositionData = newData;
        xSemaphoreGive(positionMutex);
    }
    
    static bool outOfBounds = false;
    bool inside = Positioning_IsWithinGeofence(newData);
    if (!inside && !outOfBounds) {
      Serial.println("[Positioning] Geofence breached! Activating motor to return.");
      Control_SetMotor(true);
      outOfBounds = true;
    } else if (inside && outOfBounds) {
      Serial.println("[Positioning] Returned to safe zone. Stopping motor.");
      Control_SetMotor(false);
      outOfBounds = false;
    }

    vTaskDelay(pdMS_TO_TICKS(10000)); // Poll GPS every 10 seconds
  }
}

void TaskCommunication(void *pvParameters) {
  (void)pvParameters;
  Comm_Init();
  
  for (;;) {
    SystemSettings settings = ConfigManager::GetSettings();
    TelemetryPayload payload;
    
    // Safely grab the latest data from all modules
    if (xSemaphoreTake(sensorMutex, portMAX_DELAY)) {
        payload.sensors = currentSensorData;
        xSemaphoreGive(sensorMutex);
    }
    if (xSemaphoreTake(positionMutex, portMAX_DELAY)) {
        payload.position = currentPositionData;
        xSemaphoreGive(positionMutex);
    }
    if (xSemaphoreTake(powerMutex, portMAX_DELAY)) {
        payload.power = currentPowerData;
        xSemaphoreGive(powerMutex);
    }
    
    // For now, telemetry is pinned exclusively to WiFi/MQTT
    // Cellular and LoRaWAN hardware is currently unavailable
    Comm_SendViaWiFi(payload);

    // Transmit telemetry every 1 second while pumping MQTT incoming queue every 100ms
    for (int i = 0; i < 10; i++) {
        Comm_ProcessIncomingCommands();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
  }
}

void TaskButtonMonitor(void *pvParameters) {
  pinMode(PIN_BOOT_BUTTON, INPUT_PULLUP);
  uint32_t pressStartTime = 0;
  bool isPressed = false;
  
  for(;;) {
    if (digitalRead(PIN_BOOT_BUTTON) == LOW) {
      if (!isPressed) {
        isPressed = true;
        pressStartTime = millis();
      } else if (millis() - pressStartTime > 3000) {
        Serial.println("Button held for 3s. Resetting config!");
        ConfigManager::ResetSettings();
        vTaskDelay(pdMS_TO_TICKS(500));
        ESP.restart(); // Reboot so it starts in AP mode
      }
    } else {
      isPressed = false;
    }
    vTaskDelay(pdMS_TO_TICKS(100)); // Poll every 100ms
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }
  Serial.println("AquaCage Orchestrator Starting...");

  // Initialize Mutexes
  sensorMutex = xSemaphoreCreateMutex();
  positionMutex = xSemaphoreCreateMutex();
  powerMutex = xSemaphoreCreateMutex();

  ConfigManager::Init();
  SystemSettings settings = ConfigManager::GetSettings();

  if (!settings.isConfigured) {
      Serial.println("Entering AP Configuration Mode...");
      WebUI::StartAP();
      // Block execution here while in AP mode
      while(true) {
          WebUI::HandleClient();
          vTaskDelay(pdMS_TO_TICKS(10));
      }
  }

  Serial.println("System Configured. Starting main tasks...");

  // Create FreeRTOS Tasks
  xTaskCreatePinnedToCore(TaskButtonMonitor, "ButtonTask", 2048, NULL, 1, NULL, 1);
  
  // Core 0 handles Comms, Core 1 handles Sensing & Control
  xTaskCreatePinnedToCore(TaskSensors, "SensorTask", 4096, NULL, 1, &SensorTask, 1);
  xTaskCreatePinnedToCore(TaskPower, "PowerTask", 2048, NULL, 1, &PowerTask, 1);
  xTaskCreatePinnedToCore(TaskControl, "ControlTask", 4096, NULL, 2, &ControlTask, 1);
  xTaskCreatePinnedToCore(TaskPositioning, "PositioningTask", 4096, NULL, 1, &PositioningTask, 1);
  xTaskCreatePinnedToCore(TaskCommunication, "CommTask", 8192, NULL, 1, &CommTask, 0); 
}

void loop() {
  // Empty loop. FreeRTOS tasks handle everything.
  vTaskDelete(NULL); 
}
