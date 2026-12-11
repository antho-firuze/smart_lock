// Helper to handle inverted logic cleanly
void setLedHardware(bool turnOn)
{
    ledHardwareOn = turnOn;
    digitalWrite(LED_PIN, turnOn ? LOW : HIGH); // LOW turns the LED ON
}

// LED Functions =============================
void led_setup()
{
    pinMode(LED_PIN, OUTPUT);
    setLedHardware(false); // Start OFF
}
void led_on()
{
    currentLedState = LED_SOLID_ON; // Set LED to solid ON
    Serial.println("Led ON !");
}
void led_off()
{
    currentLedState = LED_OFF; // Set LED to OFF
    Serial.println("Led OFF !");
}
void led_monitor()
{
    unsigned long interval = 0;

    switch (currentLedState)
    {
    case LED_OFF:
        if (ledHardwareOn)
            setLedHardware(false);
        return;

    case LED_SOLID_ON:
        if (!ledHardwareOn)
            setLedHardware(true);
        return;

    case LED_BLINK_SLOW:
        interval = 1000; // 1 second
        break;

    case LED_BLINK_NORMAL:
        interval = 500; // 0.5 seconds
        break;

    case LED_BLINK_FAST:
        interval = 100; // 0.1 seconds
        break;
    }

    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval)
    {
        previousMillis = currentMillis;
        setLedHardware(!ledHardwareOn); // Toggle state
    }
}