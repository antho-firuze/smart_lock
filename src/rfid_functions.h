// Helper function to read UID as uppercase hex string
String getUIDString()
{
    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++)
    {
        if (mfrc522.uid.uidByte[i] < 0x10)
            uid += "0";
        uid += String(mfrc522.uid.uidByte[i], HEX);
        if (i < mfrc522.uid.size - 1)
            uid += " ";
    }
    uid.toUpperCase();
    return uid;
}

// Helper function to reset RFID reader state
void haltCard()
{
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
}

// RFID Functions =============================
void rfid_setup()
{
    // Initialize custom SPI pins for ESP32-C3
    SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
    mfrc522.PCD_Init();

    // Open NVS storage namespace "rfid" in read/write mode (false)
    preferences.begin("rfid", false);

    Serial.println("System Ready. Scan your RFID card...");
}
void rfid_monitor()
{
    // 1. Non-blocking timer check
    // If currently open and 3 seconds have passed, close it
    if (isOpen && (millis() - openStartTime >= AUTO_CLOSE_RFID_DELAY))
    {
        door_locked();
        Serial.println("Door LOCKED (Autolock after RFID)");
    }

    // 2. Non-blocking timer: Exit registration mode if idle for 10 seconds
    if (registerMode && (millis() - regStartTime >= REG_TIMEOUT))
    {
        currentLedState = LED_OFF; // Turn LED off
        play_close_card_register_tone();
        Serial.println("Registration mode timed out.");
        registerMode = false;
    }

    // 3. Check for new RFID cards (non-blocking)
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial())
    {
        return; // Exit loop early if no card is present
    }

    // 4. Read and format the card's UID
    String scannedUID = getUIDString();

    // 5. Handle Master Card Scan
    if (scannedUID == MASTER_UID)
    {
        registerMode = !registerMode; // Toggle mode on/off
        if (registerMode)
        {
            currentLedState = LED_BLINK_FAST; // Set LED to fast blink
            play_open_card_register_tone();
            regStartTime = millis();
            Serial.println(">> REGISTRATION MODE: Scan a card to ADD or REMOVE it...");
        }
        else
        {
            currentLedState = LED_OFF; // Turn LED off
            play_close_card_register_tone();
            Serial.println(">> Exited registration mode.");
        }
        haltCard();
        return;
    }

    // 6. Handle Card Registration / Removal
    if (registerMode)
    {
        // NVS keys cannot contain spaces and max out at 15 chars, so remove spaces
        String key = scannedUID;
        key.replace(" ", "");

        if (preferences.getBool(key.c_str(), false))
        {
            play_card_removed_tone();
            preferences.remove(key.c_str());
            Serial.print("Card REMOVED: ");
            Serial.println(scannedUID);
        }
        else
        {
            play_card_registered_tone();
            preferences.putBool(key.c_str(), true);
            Serial.print("Card REGISTERED: ");
            Serial.println(scannedUID);
        }

        currentLedState = LED_OFF; // Turn LED off
        // play_close_card_register_tone();
        registerMode = false; // Exit mode automatically after registering
        Serial.println(">> Exited registration mode.");
        haltCard();
        return;
    }

    // 7. Normal Access Verification
    String key = scannedUID;
    key.replace(" ", "");

    if (preferences.getBool(key.c_str(), false))
    {
        if (!isOpen)
        {
            openStartTime = millis(); // Record the exact start time
            isOpen = true;
            autolock_cancel_for_door_sensor();
            autolock_cancel_for_switch();
            led_on();
            play_success_tone();
            slot_open();
            Serial.println("RFID is GRANTED, waiting 5s to auto locked...\n");
        }
    }
    else
    {
        play_fail_tone();
        Serial.print("Access Denied. Unknown UID: ");
        Serial.println(scannedUID);
    }

    // Halt PICC and stop encryption so the reader is ready for the next scan
    haltCard();
}
