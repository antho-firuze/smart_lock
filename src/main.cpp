#include <Arduino.h>
#include <ESP32Servo.h>
#include <MFRC522.h>
#include <Preferences.h>

// ESP32-C3 Mini Safe Pins
const int LED_PIN = 8; // Internal LED PIN ESP32-C3 Mini
const int SERVO_PIN = 10;
const int SWITCH_PIN = 2;
const int BUZZER_PIN = 1;
const int SENSOR_PIN = 0;

// ESP32-C3 Mini SPI Pins
const int SS_PIN = 7;
const int MOSI_PIN = 6;
const int MISO_PIN = 5;
const int SCK_PIN = 4;
const int RST_PIN = 3;

// LED Settings
enum LedState
{
  LED_OFF,
  LED_SOLID_ON,
  LED_BLINK_SLOW,
  LED_BLINK_NORMAL,
  LED_BLINK_FAST
};
LedState currentLedState = LED_BLINK_NORMAL;
unsigned long previousMillis = 0;
bool ledHardwareOn = false;

// Servo Settings
Servo myServo;
int OPEN_ANGLE = 135;  // Adjust to your key slot open angle
int CLOSED_ANGLE = 45; // Adjust to your key slot closed angle

// Door Sensor & Timer State
bool isDoorLocked = false;
bool isWaitingToLocked = false;
unsigned long sensorClosedTime = 0;
unsigned long AUTO_CLOSE_DELAY = 3000;

// Door Sensor Debounce Variables
int lastSensorState = HIGH;
int stableSensorState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY = 50;

// Switch Button & Timer State
bool isWaitingSwitchToLocked = false;
unsigned long switchPressedTime = 0;
unsigned long AUTO_CLOSE_SWITCH_DELAY = 5000;

// Switch Debounce Variables
int lastSwitchState = HIGH;
int stableSwitchState = HIGH;
unsigned long lastSwitchDebounceTime = 0;
const unsigned long SWITCH_DEBOUNCE_DELAY = 50;

// RFID Settings
MFRC522 mfrc522(SS_PIN, RST_PIN);
Preferences preferences;
// Replace with your Master Card's UID (used to toggle registration mode)
String MASTER_UID = "F5 02 D7 24";
// Registration mode variables
bool registerMode = false;
unsigned long regStartTime = 0;
const unsigned long REG_TIMEOUT = 10000; // 10 seconds to scan a new card
// Replace with your authorized card's UID (in uppercase, space-separated)
String ACCEPTED_UID = "C7 59 51 27";
// Non-blocking timer variables
bool isOpen = false;
unsigned long openStartTime = 0;
unsigned long AUTO_CLOSE_RFID_DELAY = 3000; // 3 seconds in milliseconds

// ESP-NOW Settings
unsigned long lastRecvTime = 0;
bool btnPressed = false;

// General Functions [Header] ==============================================
void load_config();
void autolock_cancel_for_door_sensor();
void autolock_cancel_for_switch();
void autolock_cancel_for_rfid();
void door_locked();
void moveServoTo(int angle);

#include "littlefs_function.h"
#include "ap_function.h"
#include "webserver_function.h"

#include "led_functions.h"
#include "servo_functions.h"
#include "buzzer_functions.h"
#include "door_sensor_functions.h"
#include "switch_functions.h"
#include "rfid_functions.h"
#include "espnow_function.h"

void setup()
{
  Serial.begin(115200);
  delay(1500);
  Serial.println("ESP32-C3 Mini booted!");

  littleFS_setup();
  load_config();
  led_setup();
  buzzer_setup();
  servo_setup();
  door_sensor_setup();
  switch_setup();
  rfid_setup();

  ap_setup();
  webserver_setup();
  espnow_setup();
}

void loop()
{
  led_monitor();
  door_sensor_monitor();
  switch_monitor();
  rfid_monitor();
  espnow_monitor();

  if (Serial.available())
  {
    int angle = Serial.parseInt();
    moveServoTo(angle);
  }
}

// General Functions [Definition] ==============================================
void load_config()
{
  OPEN_ANGLE = littleFS_get("OPEN_ANGLE", String(OPEN_ANGLE).c_str()).toInt();
  CLOSED_ANGLE = littleFS_get("CLOSED_ANGLE", String(CLOSED_ANGLE).c_str()).toInt();
  AUTO_CLOSE_DELAY = littleFS_get("AUTO_CLOSE_DELAY", String(AUTO_CLOSE_DELAY).c_str()).toInt();
  AUTO_CLOSE_SWITCH_DELAY = littleFS_get("AUTO_CLOSE_SWITCH_DELAY", String(AUTO_CLOSE_SWITCH_DELAY).c_str()).toInt();
  AUTO_CLOSE_RFID_DELAY = littleFS_get("AUTO_CLOSE_RFID_DELAY", String(AUTO_CLOSE_RFID_DELAY).c_str()).toInt();
  Serial.println("Boot state: Config is LOADED!");
}
void autolock_cancel_for_door_sensor()
{
  isWaitingToLocked = false;
  Serial.println("Door sensor cancel auto locked!\n");
}
void autolock_cancel_for_switch()
{
  isWaitingSwitchToLocked = false;
  Serial.println("Switch cancel auto locked!\n");
}
void autolock_cancel_for_rfid()
{
  isOpen = false;
  Serial.println("RFID sensor cancel auto locked!\n");
}
void door_locked()
{
  isWaitingSwitchToLocked = false;
  isWaitingToLocked = false;
  isOpen = false;
  isDoorLocked = true;
  led_off();
  play_locked_tone();
  slot_closed();
}
// Helper to move servo cleanly without timer conflicts
void moveServoTo(int angle)
{
  delay(400); // Give the PWM signal/buzzer time to released
  if (!myServo.attached())
  {
    myServo.setPeriodHertz(50);
    myServo.attach(SERVO_PIN, 500, 2400);
  }
  myServo.write(angle);
  delay(400);       // Give the servo physical time to reach the angle
  myServo.detach(); // Stop PWM signal so buzzer/noise never causes jitter
}
