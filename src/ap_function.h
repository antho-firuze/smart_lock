#include <WiFi.h>

// Access Point Variables ===============================
String ap_ssid = "SmartLock";
const char *ap_password = ""; // Leave empty for an open network

// Access Point Functions ===============================
uint32_t getChipId()
{
#if defined(ESP8266)
    return ESP.getChipId();
#elif defined(ESP32)
    uint32_t chipId = 0;
    for (int i = 0; i < 17; i = i + 8)
    {
        chipId |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
    }
    return chipId;
#endif
}

void ap_setup()
{
    WiFi.softAPdisconnect(true);
    WiFi.disconnect(true);
    WiFi.mode(WIFI_AP_STA);
    WiFi.setTxPower(WIFI_POWER_8_5dBm);

    // Create unique AP Name
    ap_ssid = ap_ssid + "-" + String(getChipId(), HEX);

    // 1. Configure and start the Access Point
    Serial.println("");
    Serial.println("Setting up Access Point...");
    WiFi.softAP(ap_ssid.c_str(), ap_password);

    // Print the SSID AP & IP address (Default is usually 192.168.4.1)
    Serial.print("Access Point: ");
    Serial.println(ap_ssid);
    Serial.print("AP IP address: ");
    Serial.println(WiFi.softAPIP());
    Serial.println("");
}
