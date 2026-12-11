#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#include <Arduino.h>

class LedControl
{
private:
    uint8_t _pin;

public:
    // Constructor
    LedControl(uint8_t pin);

    // Methods
    void begin();
    void turnOn();
    void turnOff();
};

#endif
