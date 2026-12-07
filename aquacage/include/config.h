#ifndef CONFIG_H
#define CONFIG_H

// --- PINS (Example mapping for ESP32) ---

// Sensors
#define PIN_TEMP_DS18B20  4
#define PIN_EC_POWER_1    26
#define PIN_EC_POWER_2    27
#define PIN_EC_READ       34
#define PIN_DO_READ       35
#define PIN_PH_READ       32
#define PIN_TURBIDITY     33
#define PIN_BATT_VOLTAGE  36
#define PIN_SOLAR_VOLTAGE 39

// Control
#define PIN_RELAY_AERATION 12
#define PIN_RELAY_CIRC     13
#define PIN_RELAY_FEEDER   14
#define PIN_RELAY_FAN      15
#define PIN_RELAY_MOTOR    18

// Positioning (Serial and I2C)
#define PIN_GPS_RX         16
#define PIN_GPS_TX         17
#define PIN_I2C_SDA        21
#define PIN_I2C_SCL        22

// --- CONFIGURATION ---
#define WIFI_SSID "MMUST INNOVATION LABS"
#define WIFI_PASS "mia@5012"
#define MQTT_SERVER "68.183.116.246"
#define MQTT_PORT 1883
#define PIN_BOOT_BUTTON 0

#endif // CONFIG_H
