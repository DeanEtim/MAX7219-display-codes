/**
 * Digital Clock with RTC and MAX7219 LED Matrix (4-in-1)
 * Uses Arduino Mega and DS3231 RTC module
 * Displays time in 12-hour format
 */

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <DS3231.h>
#include <Wire.h>

// Define the hardware type for the MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

// Define the number of devices in the matrix
#define MAX_DEVICES 4

// Define the hardware pins for MAX7219
#define CLK_PIN 5
#define CS_PIN 6
#define DATA_PIN 7

// Create the Parola display instance
MD_Parola display = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Create the clock object
DS3231 clock;
RTCDateTime time;

// Variables to hold the time
unsigned int fHour = 0;
unsigned int fMinutes = 0;
unsigned int fSec = 0;
bool isPM = false;
char timeStr[9];                   // HH:MM AM/PM + null terminator
bool colonState = true;            // For blinking colon
unsigned long previousMillis = 0;  // For timing the colon blink
const long blinkInterval = 500;   // Blink every half second

// Display settings
#define SCROLL_SPEED 100  // Lower values = faster scrolling
#define PAUSE_TIME 1000   // Pause time between scrolling messages (in ms)

// Display effects
#define TIME_EFFECT PA_PRINT
#define TIME_ALIGN PA_CENTER

void setup() {
  // Initialize serial communications for debugging
  Serial.begin(115200);
  Serial.println("Digital Clock with MAX7219 and DS3231");

  // Initialize the display
  display.begin();
  display.setIntensity(10);  // Set brightness (0-15)
  display.displayClear();

  // Set display effects and alignment
  display.setTextAlignment(TIME_ALIGN);
  display.setTextEffect(TIME_EFFECT, TIME_EFFECT);

  // Initialize the RTC module
  clock.begin();

  // Uncomment the line below to set the RTC to the compile time
  // clock.setDateTime(__DATE__, __TIME__);

  // Or set time manually (YYYY, MM, DD, HH, MM, SS)
  // clock.setDateTime(2025, 5, 21, 9, 9, 0);
  Serial.println("Setup complete");
}

void loop() {
  // Update time
  updateTime();

  // Display time
  displayTime();

  // Short delay
  delay(500);
}

void updateTime() {
  // Get current time from the RTC module
  time = clock.getDateTime();

  // Update hour, minute, second variables
  fHour = time.hour;
  fMinutes = time.minute;
  fSec = time.second;

  // Convert to 12-hour format
  isPM = (fHour >= 12);

  if (fHour == 0) {
    fHour = 12;  // 12 AM
  } else if (fHour > 12) {
    fHour = fHour - 12;  // Convert from 24-hour to 12-hour format
  }

  // Format the time string with AM/PM indicator
  sprintf(timeStr, "%2d:%02d%s", fHour, fMinutes, isPM ? "PM" : "AM");

  // Debug output to serial
  Serial.println(timeStr);
}

void displayTime() {
  // Check if the display animation is complete
  if (display.displayAnimate()) {
    // Set new text to display
    display.displayText(timeStr, TIME_ALIGN, SCROLL_SPEED, PAUSE_TIME, TIME_EFFECT, TIME_EFFECT);

    // Reset and restart the animation
    display.displayReset();
  }
}

// Function to set the time manually (can be called from setup or added to buttons)
void setClockTime(int year, int month, int day, int hour, int minute, int second) {
  clock.setDateTime(year, month, day, hour, minute, second);
  Serial.println("Time set manually");
}