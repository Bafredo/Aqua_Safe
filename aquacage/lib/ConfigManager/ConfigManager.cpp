#include "ConfigManager.h"
#include "../../include/config.h"
Preferences ConfigManager::preferences;
SystemSettings ConfigManager::currentSettings;

void ConfigManager::Init() {
    preferences.begin("aquacage", false); // Namespace, readOnly=false
    
    currentSettings.isConfigured = preferences.getBool("isConfigured", false);
    
    if (!currentSettings.isConfigured) {
        LoadDefaults();
    } else {
        String ssid = preferences.getString("wifiSSID", "");
        String pass = preferences.getString("wifiPass", "");
        strlcpy(currentSettings.wifiSSID, ssid.c_str(), sizeof(currentSettings.wifiSSID));
        strlcpy(currentSettings.wifiPass, pass.c_str(), sizeof(currentSettings.wifiPass));
        
        String devEui = preferences.getString("loraDevEUI", "");
        String appEui = preferences.getString("loraAppEUI", "");
        String appKey = preferences.getString("loraAppKey", "");
        strlcpy(currentSettings.loraDevEUI, devEui.c_str(), sizeof(currentSettings.loraDevEUI));
        strlcpy(currentSettings.loraAppEUI, appEui.c_str(), sizeof(currentSettings.loraAppEUI));
        strlcpy(currentSettings.loraAppKey, appKey.c_str(), sizeof(currentSettings.loraAppKey));
        
        currentSettings.commPriority = preferences.getInt("commPriority", 0);
        
        String cid = preferences.getString("cageID", "Cage-001");
        strlcpy(currentSettings.cageID, cid.c_str(), sizeof(currentSettings.cageID));
        
        String admin = preferences.getString("adminPass", "admin");
        strlcpy(currentSettings.adminPass, admin.c_str(), sizeof(currentSettings.adminPass));
        
        currentSettings.enableAeration = preferences.getBool("enaAeration", true);
        currentSettings.enableCirculation = preferences.getBool("enaCirculation", true);
        currentSettings.enableFeeder = preferences.getBool("enaFeeder", true);
    }
}

void ConfigManager::LoadDefaults() {
    memset(&currentSettings, 0, sizeof(SystemSettings));
    strlcpy(currentSettings.cageID, "Cage-7DCE5D", sizeof(currentSettings.cageID));
    strlcpy(currentSettings.adminPass, "admin", sizeof(currentSettings.adminPass));
    strlcpy(currentSettings.wifiSSID, WIFI_SSID, sizeof(currentSettings.wifiSSID));
    strlcpy(currentSettings.wifiPass, WIFI_PASS, sizeof(currentSettings.wifiPass));
    
    currentSettings.enableAeration = true;
    currentSettings.enableCirculation = true;
    currentSettings.enableFeeder = true;
    currentSettings.commPriority = 0;
    currentSettings.isConfigured = true; // Set true to bypass AP setup mode on fresh boot
}

SystemSettings ConfigManager::GetSettings() {
    return currentSettings;
}

void ConfigManager::SaveSettings(const SystemSettings& settings) {
    currentSettings = settings;
    currentSettings.isConfigured = true;
    
    preferences.putBool("isConfigured", true);
    preferences.putString("wifiSSID", currentSettings.wifiSSID);
    preferences.putString("wifiPass", currentSettings.wifiPass);
    preferences.putString("loraDevEUI", currentSettings.loraDevEUI);
    preferences.putString("loraAppEUI", currentSettings.loraAppEUI);
    preferences.putString("loraAppKey", currentSettings.loraAppKey);
    preferences.putInt("commPriority", currentSettings.commPriority);
    preferences.putString("cageID", currentSettings.cageID);
    preferences.putString("adminPass", currentSettings.adminPass);
    preferences.putBool("enaAeration", currentSettings.enableAeration);
    preferences.putBool("enaCirculation", currentSettings.enableCirculation);
    preferences.putBool("enaFeeder", currentSettings.enableFeeder);
}

void ConfigManager::ResetSettings() {
    preferences.clear();
    LoadDefaults();
    SaveSettings(currentSettings);
}
