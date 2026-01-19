#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

// Define the hardware type for the MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

// Define the number of devices (4 x 8x8 matrices)
#define MAX_DEVICES 4

// Define the pins connected to 
#define CLK_PIN 5
#define CS_PIN 6
#define DATA_PIN 7

// Create a Parola object
MD_Parola display = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Scroll settings
#define SCROLL_SPEED 100  // Lower = faster scroll
#define PAUSE_TIME 0      // Time between messages
#define SCROLL_EFFECT PA_SCROLL_LEFT

// Message to scroll
const char* message = "THIS IS COOL! GREAT PROJECT";

void setup() {
  // Initialize serial
  Serial.begin(115200);

  // Initialize the display
  display.begin();
  display.setIntensity(10);  // Brightness level (0 to 15)
  display.displayClear();

  // Set scroll behavior
  display.displayText(message, PA_CENTER, SCROLL_SPEED, PAUSE_TIME, SCROLL_EFFECT, SCROLL_EFFECT);
}

void loop() {
  // Animate the display
  if (display.displayAnimate()) {
    // Restart scrolling after it finishes
    display.displayReset();
  }
}
