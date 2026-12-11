// Buzzer Functions ============================
void buzzer_setup()
{
    pinMode(BUZZER_PIN, OUTPUT);
}
void playToneSafe(int freq, int duration, int delayMS = 0)
{
    // Ensure servo is detached before touching LEDC with tone()
    if (myServo.attached())
    {
        myServo.detach();
    }
    tone(BUZZER_PIN, freq, duration);
    delay(delayMS == 0 ? duration : delayMS);
    noTone(BUZZER_PIN);
}
void play_unlocked_tone()
{
    playToneSafe(523, 120, 140);
    playToneSafe(1047, 200, 200);
}
void play_prelock_tone()
{
    playToneSafe(500, 250);
}
void play_locked_tone()
{
    playToneSafe(880, 120, 140);
    playToneSafe(440, 200, 200);
}
void play_success_tone()
{
    playToneSafe(1047, 100, 110);
    playToneSafe(1568, 180, 190);
}
void play_fail_tone()
{
    playToneSafe(330, 180, 200);
    playToneSafe(196, 300, 320);
}
void play_open_card_register_tone()
{
    playToneSafe(523, 100, 110);
    playToneSafe(1047, 180, 190);
}
void play_close_card_register_tone()
{
    playToneSafe(1047, 100, 110);
    playToneSafe(523, 180, 190);
}
void play_card_registered_tone()
{
    playToneSafe(1568, 100, 110);
    playToneSafe(2093, 180, 190);
}
void play_card_removed_tone()
{
    playToneSafe(2093, 100, 110);
    playToneSafe(1568, 180, 190);
    playToneSafe(440, 200, 220);
    playToneSafe(880, 300, 320);
}