#include "LedControl.h"

// Constructor definition
LedControl::LedControl(uint8_t pin)
{
    _pin = pin;
}

void LedControl::begin()
{
    pinMode(_pin, OUTPUT);
    turnOff();
}

void LedControl::turnOn()
{
    digitalWrite(_pin, HIGH);
}

void LedControl::turnOff()
{
    digitalWrite(_pin, LOW);
}

// LED INDICATOR ========================
#define LED_INDICATOR_PIN 8
bool ledIndicator = false;
int ledStart = 0;
long ledDuration = 300; // 300ms
long ledDelay = 5000;   // 5s
enum LedState
{
    LED_DISCONNECTED,
    LED_CONNECTED
};

// Default LED State
LedState currLedState = LED_DISCONNECTED;

void ledIndicator_start()
{
    digitalWrite(LED_INDICATOR_PIN, LOW);
    ledIndicator = true;
    ledStart = millis();
}
void ledIndicator_stop()
{
    digitalWrite(LED_INDICATOR_PIN, HIGH);
    ledIndicator = false;
    ledStart = millis();
}
void ledIndicator_setup()
{
    pinMode(LED_INDICATOR_PIN, OUTPUT);
    ledIndicator_start();
}
void ledIndicator_loop()
{
    switch (currLedState)
    {
    case LED_DISCONNECTED:
        if (millis() - ledStart >= 200)
        {
            digitalWrite(LED_INDICATOR_PIN, !digitalRead(LED_INDICATOR_PIN));
            ledStart = millis();
        }
        break;

    default:
        if (ledIndicator && millis() - ledStart >= ledDuration)
        {
            ledIndicator_stop();
        }

        if (!ledIndicator && millis() - ledStart >= ledDelay)
        {
            ledIndicator_start();
        }
        break;
    }
}
// LED INDICATOR ========================
