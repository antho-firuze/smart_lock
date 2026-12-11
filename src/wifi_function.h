#include <WiFi.h>

// Set Home Access Point credentials
String home_ssid, home_ssid_password;
bool isWiFiConnected = false, autoConnect = false;
unsigned long startTime = 0, timeoutCounter = 0;
enum ConnectionState
{
    CONNECTING,
    CONNECTED,
    FAILED,
    DISCONNECTED
};
ConnectionState connectionState = DISCONNECTED;
const char *connectionStateToString(ConnectionState state)
{
    switch (state)
    {
    case CONNECTING:
        return "Connecting";
    case CONNECTED:
        return "Connected";
    case FAILED:
        return "Failed";
    case DISCONNECTED:
        return "Disconnected";
    default:
        return "Unknown State";
    }
}

void connectToHomeWiFi(const char *ssid, const char *password)
{
    startTime = millis();
    timeoutCounter = 0;
    connectionState = CONNECTING;
    Serial.println("Connecting to Home Network...");
    WiFi.begin(ssid, password);
}

void ap_setup()
{

}

void initHomeWiFi()
{
    home_ssid = littleFS_get("home_ssid", "").c_str();
    home_ssid_password = littleFS_get("home_ssid_password", "").c_str();
    autoConnect = littleFS_get("auto_connect", autoConnect ? "1" : "0").toInt() == 1;

    Serial.print("Home SSID: ");
    Serial.println(home_ssid);
    Serial.print("Home SSID Password: ");
    Serial.println(home_ssid_password);
    Serial.print("Auto Connect: ");
    Serial.println(autoConnect ? "true" : "false");
    if (autoConnect && home_ssid != "" && home_ssid_password != "")
    {
        connectToHomeWiFi(home_ssid.c_str(), home_ssid_password.c_str());
    }
}

void checkWiFiConnection(const std::function<void()> &onConnecting, const std::function<void(bool)> &callbackResult)
{
    if (!isWiFiConnected && (timeoutCounter <= 5) && millis() - startTime >= 1000)
    {
        startTime = millis();
        if (WiFi.status() == WL_CONNECTED)
        {
            isWiFiConnected = true;
            connectionState = CONNECTED;
            Serial.println("\nConnected to home Wi-Fi!");
            Serial.print("New Local IP: ");
            Serial.println(WiFi.localIP());
            callbackResult(true);
        }
        else
        {
            if (autoConnect && home_ssid != "" && home_ssid_password != "")
            {
                if (timeoutCounter >= 5)
                {
                    Serial.println("\nFailed to connect.");
                    isWiFiConnected = false;
                    connectionState = FAILED;
                    callbackResult(false);
                }
                else
                {
                    Serial.print(".");
                    connectionState = CONNECTING;
                    onConnecting();
                }
                timeoutCounter++;
            }
        }
    }
}
