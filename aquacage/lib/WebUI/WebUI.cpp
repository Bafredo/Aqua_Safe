#include "WebUI.h"
#include <WiFi.h>
#include <WebServer.h>
#include "../ConfigManager/ConfigManager.h"

WebServer server(80);

void handleRoot() {
    SystemSettings s = ConfigManager::GetSettings();
    String html = "<html><head><title>AquaCage Setup</title></head><body>";
    html += "<h1>AquaCage Configuration</h1>";
    html += "<form action='/save' method='POST'>";
    
    html += "<h3>Admin Authentication</h3>";
    html += "Admin Password: <input type='password' name='admin' required><br><hr>";
    
    html += "<h3>Device ID</h3>";
    html += "Cage ID: <input type='text' name='cageID' value='" + String(s.cageID) + "'><br>";
    html += "Change Admin Pass: <input type='text' name='newAdmin' value='" + String(s.adminPass) + "'><br><hr>";

    html += "<h3>WiFi Credentials</h3>";
    html += "SSID: <input type='text' name='ssid' value='" + String(s.wifiSSID) + "'><br>";
    html += "Password: <input type='text' name='pass' value='" + String(s.wifiPass) + "'><br><hr>";

#ifdef HELTEC_BOARD
    html += "<h3>LoRaWAN Credentials (Heltec)</h3>";
    html += "DevEUI: <input type='text' name='deveui' value='" + String(s.loraDevEUI) + "'><br>";
    html += "AppEUI: <input type='text' name='appeui' value='" + String(s.loraAppEUI) + "'><br>";
    html += "AppKey: <input type='text' name='appkey' value='" + String(s.loraAppKey) + "'><br><hr>";
#endif

    html += "<h3>Communication Priority</h3>";
    html += "<select name='priority'>";
    html += "<option value='0' " + String(s.commPriority == 0 ? "selected" : "") + ">WiFi -> Cell -> LoRa</option>";
    html += "<option value='1' " + String(s.commPriority == 1 ? "selected" : "") + ">LoRa -> WiFi -> Cell</option>";
    html += "<option value='2' " + String(s.commPriority == 2 ? "selected" : "") + ">Cell -> WiFi -> LoRa</option>";
    html += "</select><br><hr>";

    html += "<h3>Component Control</h3>";
    html += "Aeration: <input type='checkbox' name='aeration' value='1' " + String(s.enableAeration ? "checked" : "") + "><br>";
    html += "Circulation: <input type='checkbox' name='circulation' value='1' " + String(s.enableCirculation ? "checked" : "") + "><br>";
    html += "Feeder: <input type='checkbox' name='feeder' value='1' " + String(s.enableFeeder ? "checked" : "") + "><br><hr>";

    html += "<input type='submit' value='Save & Reboot'>";
    html += "</form></body></html>";
    
    server.send(200, "text/html", html);
}

void handleSave() {
    SystemSettings s = ConfigManager::GetSettings();
    
    if (!server.hasArg("admin") || server.arg("admin") != String(s.adminPass)) {
        server.send(401, "text/plain", "Unauthorized. Incorrect Admin Password.");
        return;
    }

    if (server.hasArg("cageID")) strlcpy(s.cageID, server.arg("cageID").c_str(), sizeof(s.cageID));
    if (server.hasArg("newAdmin") && server.arg("newAdmin").length() > 0) strlcpy(s.adminPass, server.arg("newAdmin").c_str(), sizeof(s.adminPass));
    
    if (server.hasArg("ssid")) strlcpy(s.wifiSSID, server.arg("ssid").c_str(), sizeof(s.wifiSSID));
    if (server.hasArg("pass")) strlcpy(s.wifiPass, server.arg("pass").c_str(), sizeof(s.wifiPass));

#ifdef HELTEC_BOARD
    if (server.hasArg("deveui")) strlcpy(s.loraDevEUI, server.arg("deveui").c_str(), sizeof(s.loraDevEUI));
    if (server.hasArg("appeui")) strlcpy(s.loraAppEUI, server.arg("appeui").c_str(), sizeof(s.loraAppEUI));
    if (server.hasArg("appkey")) strlcpy(s.loraAppKey, server.arg("appkey").c_str(), sizeof(s.loraAppKey));
#endif

    if (server.hasArg("priority")) s.commPriority = server.arg("priority").toInt();

    s.enableAeration = server.hasArg("aeration");
    s.enableCirculation = server.hasArg("circulation");
    s.enableFeeder = server.hasArg("feeder");

    ConfigManager::SaveSettings(s);

    server.send(200, "text/html", "<html><body><h2>Settings Saved! Rebooting...</h2></body></html>");
    delay(1000);
    ESP.restart();
}

void WebUI::StartAP() {
    SystemSettings s = ConfigManager::GetSettings();
    String apName = String(s.cageID) + "_Setup";
    
    WiFi.mode(WIFI_AP);
    WiFi.softAP(apName.c_str());
    
    Serial.print("AP Started: ");
    Serial.println(apName);
    Serial.print("IP Address: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", HTTP_GET, handleRoot);
    server.on("/save", HTTP_POST, handleSave);
    server.begin();
}

void WebUI::HandleClient() {
    server.handleClient();
}
