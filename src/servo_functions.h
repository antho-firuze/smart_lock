// Servo Functions =============================
void slot_open()
{
    moveServoTo(OPEN_ANGLE);
    Serial.println("Key slot is OPEN");
}
void slot_closed()
{
    moveServoTo(CLOSED_ANGLE);
    Serial.println("Key slot is CLOSED");
}
void servo_setup()
{
    // Reserve Timer 0 specifically for the servo on ESP32-C3
    ESP32PWM::allocateTimer(0);
}
