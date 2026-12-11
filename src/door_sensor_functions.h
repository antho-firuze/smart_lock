// Door Sensor Functions =======================
void door_sensor_setup()
{
    pinMode(SENSOR_PIN, INPUT_PULLUP);
    stableSensorState = digitalRead(SENSOR_PIN);
    lastSensorState = stableSensorState;

    if (stableSensorState == LOW)
    {
        isDoorLocked = true;
        led_off();
        slot_closed();
        Serial.println("Boot state: DOOR LOCKED !");
    }
    else
    {
        isDoorLocked = false;
        led_on();
        slot_open();
        Serial.println("Boot state: DOOR UNLOCKED !");
    }
}
void door_sensor_monitor()
{
    unsigned long currentMillis = millis();
    int readingSensor = digitalRead(SENSOR_PIN);

    // 1. Check Sensor State Debounced
    if (readingSensor != lastSensorState)
    {
        lastDebounceTime = currentMillis;
    }
    lastSensorState = readingSensor;

    if ((currentMillis - lastDebounceTime) > DEBOUNCE_DELAY)
    {
        stableSensorState = readingSensor;
    }

    // 2. Check Sensor State
    // if sensor state is CLOSED
    if (stableSensorState == LOW)
    {
        if (!isDoorLocked && !isWaitingToLocked && !isWaitingSwitchToLocked && !isOpen)
        {
            sensorClosedTime = currentMillis;
            isWaitingToLocked = true;
            play_prelock_tone();
            Serial.println("Door CLOSED, waiting 3s to auto locked...\n");
        }

        // 2. Non-Blocking Auto-Close Timer
        if (isWaitingToLocked && (currentMillis - sensorClosedTime >= AUTO_CLOSE_DELAY))
        {
            door_locked();
            Serial.println("Door Locked (Autolock after door CLOSED)!\n");
        }
    }

    // 3. Check Sensor State
    // if sensor state is OPEN
    if (stableSensorState == HIGH)
    {
        // Scenario: After the door is CLOSED before LOCKED, suddenly it's OPENED again
        // isDoorLocked is FALSE
        // isWaitingToLocked is TRUE
        if (!isDoorLocked && isWaitingToLocked)
        {
            isDoorLocked = false;
            isWaitingToLocked = false;
            Serial.println("Door OPEN again, cancel auto locked!\n");
            delay(1000);
        }

        if (isWaitingSwitchToLocked)
        {
            isDoorLocked = false;
            autolock_cancel_for_switch();
        }

        if (isOpen)
        {
            isDoorLocked = false;
            autolock_cancel_for_rfid();
        }

        // Scenario: The door is force to open without card and switch
        // isDoorLocked is TRUE
        // isWaitingToLocked is FALSE
        // isWaitingSwitchToLocked is FALSE
        if (isDoorLocked && !isWaitingToLocked && !isWaitingSwitchToLocked && !isOpen)
        {
            Serial.println("Door is force to OPEN without card and switch!\n");
            led_on();
            play_unlocked_tone();
            slot_open();
            isDoorLocked = false;
            isWaitingToLocked = false;
            delay(1000);
        }
    }
}
