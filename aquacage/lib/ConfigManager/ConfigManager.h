#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <Arduino.h>
#include <Preferences.h>

struct SystemSettings {
    char wifiSSID[32];
    char wifiPass[64];
    
    char loraDevEUI[17];
    char loraAppEUI[17];
    char loraAppKey[33];
    
    int commPriority; // 0: WiFi->Cellular->LoRa, 1: LoRa->Cellular->WiFi, etc.
    
    char cageID[32];
    char adminPass[32];
    
    bool enableAeration;
    bool enableCirculation;
    bool enableFeeder;
    
    bool isConfigured;
};

class ConfigManager {
public:
    static void Init();
    static SystemSettings GetSettings();
    static void SaveSettings(const SystemSettings& settings);
    static void ResetSettings();
private:
    static Preferences preferences;
    static SystemSettings currentSettings;
    static void LoadDefaults();
};

#endif
