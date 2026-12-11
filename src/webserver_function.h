#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ESPAsyncHTTPUpdateServer.h>
#include <ArduinoHttpClient.h>

#include "index_page.h"
#include "settings_page.h"

String deviceLocation = "Main Bedroom";
String version = "1.0.0";

// WebServer Variables ===============================
ESPAsyncHTTPUpdateServer httpUpdater;
// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

// WebServer Functions ============================
void handleRoot(AsyncWebServerRequest *request)
{
    String html = INDEX_PAGE;
    html.replace("{version}", String(version));
    html.replace("{device_location}", String(deviceLocation));
    html.replace("{ssid}", String(ap_ssid));
    html.replace("{ip_address}", WiFi.softAPIP().toString());

    html.replace("{open_angle}", String(OPEN_ANGLE));
    html.replace("{closed_angle}", String(CLOSED_ANGLE));
    html.replace("{auto_close_delay}", String(AUTO_CLOSE_DELAY));
    html.replace("{auto_close_switch_delay}", String(AUTO_CLOSE_SWITCH_DELAY));
    html.replace("{auto_close_rfid_delay}", String(AUTO_CLOSE_RFID_DELAY));

    request->send(200, "text/html", html.c_str());
}
void handleSettingsPage(AsyncWebServerRequest *request)
{
    String html = SETTINGS_PAGE;
    html.replace("{version}", String(version));
    html.replace("{device_location}", String(deviceLocation));
    html.replace("{ssid}", String(ap_ssid));
    html.replace("{ip_address}", WiFi.softAPIP().toString());

    html.replace("{open_angle}", String(OPEN_ANGLE));
    html.replace("{closed_angle}", String(CLOSED_ANGLE));
    html.replace("{auto_close_delay}", String(AUTO_CLOSE_DELAY));
    html.replace("{auto_close_switch_delay}", String(AUTO_CLOSE_SWITCH_DELAY));
    html.replace("{auto_close_rfid_delay}", String(AUTO_CLOSE_RFID_DELAY));

    request->send(200, "text/html", html.c_str());
}
// void handleData(AsyncWebServerRequest *request)
// {
//     String json = "{";
//     json += "\"wifi_status\":\"" + String(connectionStateToString(connectionState)) + "\"";
//     json += ", \"local_ip_address\":\"" + String(isWiFiConnected ? WiFi.localIP().toString() : "0.0.0.0") + "\"";
//     json += "}";
//     request->send(200, "application/json", json);
// }
void handleSetDeviceLocation(AsyncWebServerRequest *request)
{
    if (request->hasArg("device_location"))
    {
        deviceLocation = request->arg("device_location");
        littleFS_set("device_location", deviceLocation.c_str());
    }
    request->redirect("/");
}
void handleSetOpenAngle(AsyncWebServerRequest *request)
{
    if (request->hasArg("open_angle"))
    {
        OPEN_ANGLE = request->arg("open_angle").toInt();
        littleFS_set("OPEN_ANGLE", String(OPEN_ANGLE).c_str());
    }
    request->redirect("/");
}
void handleSetClosedAngle(AsyncWebServerRequest *request)
{
    if (request->hasArg("closed_angle"))
    {
        CLOSED_ANGLE = request->arg("closed_angle").toInt();
        littleFS_set("CLOSED_ANGLE", String(CLOSED_ANGLE).c_str());
    }
    request->redirect("/");
}
void handleSetAutoCloseDelay(AsyncWebServerRequest *request)
{
    if (request->hasArg("auto_close_delay"))
    {
        AUTO_CLOSE_DELAY = request->arg("auto_close_delay").toInt();
        littleFS_set("AUTO_CLOSE_DELAY", String(AUTO_CLOSE_DELAY).c_str());
    }
    request->redirect("/");
}
void handleSetAutoCloseSwitchDelay(AsyncWebServerRequest *request)
{
    if (request->hasArg("auto_close_switch_delay"))
    {
        AUTO_CLOSE_SWITCH_DELAY = request->arg("auto_close_switch_delay").toInt();
        littleFS_set("AUTO_CLOSE_SWITCH_DELAY", String(AUTO_CLOSE_SWITCH_DELAY).c_str());
    }
    request->redirect("/");
}
void handleSetAutoCloseRFIDDelay(AsyncWebServerRequest *request)
{
    if (request->hasArg("auto_close_rfid_delay"))
    {
        AUTO_CLOSE_RFID_DELAY = request->arg("auto_close_rfid_delay").toInt();
        littleFS_set("AUTO_CLOSE_RFID_DELAY", String(AUTO_CLOSE_RFID_DELAY).c_str());
    }
    request->redirect("/");
}
void handleRestartDevice(AsyncWebServerRequest *request)
{
    request->redirect("/");
    ESP.restart(); // Reset and try again
}
void webserver_setup()
{
    // Define what happens when you visit the root IP/URL
    server.on("/", handleRoot);
    // server.on("/data", handleData);
    server.on("/set_device_location", handleSetDeviceLocation);
    server.on("/set_open_angle", handleSetOpenAngle);
    server.on("/set_closed_angle", handleSetClosedAngle);
    server.on("/set_auto_close_delay", handleSetAutoCloseDelay);
    server.on("/set_auto_close_switch_delay", handleSetAutoCloseSwitchDelay);
    server.on("/set_auto_close_rfid_delay", handleSetAutoCloseRFIDDelay);
    server.on("/test_open", [](AsyncWebServerRequest *request)
              {
        moveServoTo(OPEN_ANGLE);
        request->redirect("/");
    Serial.println("Button Pressed: Test Open"); });
    server.on("/test_closed", [](AsyncWebServerRequest *request)
              {
        moveServoTo(CLOSED_ANGLE);
        request->redirect("/");
    Serial.println("Button Pressed: Test Closed"); });
    server.on("/restart_device", handleRestartDevice);
    server.on("/settings", handleSettingsPage);
    //   Setup OTA Update Server
    httpUpdater.setup(&server);

    // Start the web server
    server.begin();

    Serial.println("Web Server => STARTED");
}
// WEBSERVER ============================
