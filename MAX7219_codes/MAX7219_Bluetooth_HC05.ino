#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <SoftwareSerial.h>

// Define the hardware type for the MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

// Define the number of devices (4 x 8x8 matrices)
#define MAX_DEVICES 4

// Define the pins connected to MAX7219
#define CLK_PIN 5
#define CS_PIN 6
#define DATA_PIN 7

// Define HC-05 Bluetooth pins
#define rxPin 2  // Connect to HC-05 TX pin
#define txPin 3  // Connect to HC-05 RX pin

// Create objects
MD_Parola display = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
SoftwareSerial bluetooth(rxPin, txPin);

// Scroll settings
#define SCROLL_SPEED 100  // Lower = faster scroll
#define PAUSE_TIME 0      // Time between messages
#define SCROLL_EFFECT PA_SCROLL_LEFT

// Message buffer
#define MAX_MESSAGE_LENGTH 200
char currentMessage[MAX_MESSAGE_LENGTH] = "Waiting for Bluetooth message...";
char incomingMessage[MAX_MESSAGE_LENGTH];
int messageIndex = 0;
bool newMessageReceived = false;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  bluetooth.begin(9600);

  // Initialize the display
  display.begin();
  display.setIntensity(2);  // Brightness level (0 to 15)
  display.displayClear();

  // Set initial scroll behavior
  display.displayText(currentMessage, PA_CENTER, SCROLL_SPEED, PAUSE_TIME, SCROLL_EFFECT, SCROLL_EFFECT);
}

void loop() {
  // Check for incoming Bluetooth data
  readBluetoothMessage();

  // Update display if new message received
  if (newMessageReceived) {
    updateDisplay();
    newMessageReceived = false;
  }

  // Animate the display
  if (display.displayAnimate()) {
    display.displayReset();  // Restart scrolling after it finishes
  }
}

void readBluetoothMessage() {
  while (bluetooth.available()) {
    char incomingChar = bluetooth.read();

    // Check for message termination (newline or carriage return)
    if (incomingChar == '\n' || incomingChar == '\r') {
      if (messageIndex > 0) {
        incomingMessage[messageIndex] = '\0';  // Null terminate string

        // Copy to current message buffer
        strncpy(currentMessage, incomingMessage, MAX_MESSAGE_LENGTH - 1);
        currentMessage[MAX_MESSAGE_LENGTH - 1] = '\0';  // Ensure null termination

        // Debug output
        Serial.print("Received: ");
        Serial.println(currentMessage);

        // Send confirmation back to Bluetooth device
        bluetooth.print("Message received: ");
        bluetooth.println(currentMessage);

        // Reset for next message
        messageIndex = 0;
        newMessageReceived = true;
      }
    }

    // Add character to buffer if there's space
    else if (messageIndex < MAX_MESSAGE_LENGTH - 1) {
      incomingMessage[messageIndex] = incomingChar;
      messageIndex++;
    }

    // Buffer overflow protection
    else {
      Serial.println("Warning: Message too long, truncating");
      messageIndex = 0;  // Reset buffer
    }
  }  // end while
}

void updateDisplay() {
  // Clear display and set new message
  display.displayClear();
  display.displayText(currentMessage, PA_CENTER, SCROLL_SPEED, PAUSE_TIME, SCROLL_EFFECT, SCROLL_EFFECT);
  display.displayReset();  // Start animation immediately
}

// Function to handle special commands
void processSpecialCommands(String message) {
  message.toUpperCase();

  // Want to set display speed
  if (message.startsWith("SPEED:")) {
    int newSpeed = message.substring(6).toInt();
    if (newSpeed >= 25 && newSpeed <= 500) {  // Valid speed range
      display.setSpeed(newSpeed);
      bluetooth.println("Speed updated to: " + String(newSpeed));
    }

    else {
      bluetooth.println("Invalid speed. Use something between 25-500");
    }
  }  // end if

  // Want to set display brightness
  else if (message.startsWith("BRIGHTNESS:")) {
    int brightness = message.substring(11).toInt();

    if (brightness >= 0 && brightness <= 10) {  // Valid brightness range
      display.setIntensity(brightness);
      bluetooth.println("Brightness updated to: " + String(brightness));
    }

    else {
      bluetooth.println("Invalid brightness. Use something between 0-10");
    }
  }  // end else-if

  // Want to clear the display
  else if (message == "CLEAR") {
    strcpy(currentMessage, " ");
    updateDisplay();
    bluetooth.println("Display cleared");
  }  // end else-if

  // Want to see the current message displaying
  else if (message == "STATUS") {
    bluetooth.println("Display is running normally");
    bluetooth.print("Current message: ");
    bluetooth.println(currentMessage);
  }
}