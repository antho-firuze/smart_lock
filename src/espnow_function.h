#include <esp_now.h>

typedef struct struct_message
{
    bool buttonPressed;
} struct_message;

struct_message incomingData;

// Note: Use 'const esp_now_recv_info *info' for ESP32 Arduino Core v3.x+
void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len)
{
    memcpy(&incomingData, data, sizeof(incomingData));

    if (incomingData.buttonPressed)
    {
        if (!btnPressed) // Only set btnPressed if it was previously false
        {
            btnPressed = true;
            lastRecvTime = millis();
            
            switchPressedTime = millis();
            isWaitingSwitchToLocked = true;
            autolock_cancel_for_door_sensor();
            autolock_cancel_for_rfid();
            led_on();
            play_success_tone();
            slot_open();
            stableSwitchState = HIGH;

            Serial.println("Remote: Button Pressed!");
        }
    }
}

void espnow_setup()
{
    // This is was declared in the ap_function.h file, so we don't need to set the WiFi mode here.
    // WiFi.mode(WIFI_STA);
    // WiFi.setTxPower(WIFI_POWER_8_5dBm);

    if (esp_now_init() != ESP_OK)
    {
        Serial.println("Error initializing ESP-NOW");
        return;
    }

    esp_now_register_recv_cb(OnDataRecv);
    Serial.println("");
    Serial.println("ESP-NOW initialized!");
    Serial.println("");
}

void espnow_monitor()
{
    // Check if the button was pressed and if 3 seconds have passed since the last received message
    if (btnPressed && (millis() - lastRecvTime >= 3000))
    {
        btnPressed = false; // Reset the button state
        Serial.println("Remote: Button Released!");
    }
}