// SWITCH Functions =============================
void switch_setup()
{
    pinMode(SWITCH_PIN, INPUT_PULLUP);
    Serial.println("Boot state: SWITCH STANBY !");
}
void switch_monitor()
{
    unsigned long currentMillis = millis();
    int readingSensor = digitalRead(SWITCH_PIN);

    // 1. Check Switch State Debounced
    if (readingSensor != lastSwitchState)
    {
        lastSwitchDebounceTime = currentMillis;
    }
    lastSwitchState = readingSensor;

    if ((currentMillis - lastSwitchDebounceTime) > SWITCH_DEBOUNCE_DELAY)
    {
        stableSwitchState = readingSensor;
    }

    // 2. Check Switch State
    // if switch state is PRESSED and sensor state is CLOSED
    if (stableSwitchState == LOW && stableSensorState == LOW)
    {
        switchPressedTime = currentMillis;
        isWaitingSwitchToLocked = true;
        autolock_cancel_for_door_sensor();
        autolock_cancel_for_rfid();
        led_on();
        play_success_tone();
        slot_open();
        stableSwitchState = HIGH;
        Serial.println("Switch is PRESSED, waiting 5s to auto locked...\n");
    }

    // if switch state is PRESSED and sensor state is OPEN
    if (stableSwitchState == LOW && stableSensorState == HIGH)
    {
        stableSwitchState = HIGH;
        play_success_tone();
        Serial.println("Switch is PRESSED where door is OPEN!\n");
    }

    // 3. Check auto locked (door still close)
    // if wating to locked is triggered and door close
    if (isWaitingSwitchToLocked && (currentMillis - switchPressedTime >= AUTO_CLOSE_SWITCH_DELAY))
    {
        door_locked();
        Serial.println("Door Locked (Autolock after SWITCH)!\n");
    }
}
