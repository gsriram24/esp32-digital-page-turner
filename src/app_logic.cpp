#include "app_logic.h"
#include "BleKeyboard.h"

BleKeyboard bleKeyboard;

// Static member initialization
unsigned long AppLogic::lastBlink = 0;
unsigned long AppLogic::lastPrint = 0;
bool AppLogic::ledState = false;
bool AppLogic::nextPageButtonState = false;
bool AppLogic::prevPageButtonState = false;
bool AppLogic::lastNextButtonState = false;
bool AppLogic::lastPrevButtonState = false;
unsigned long AppLogic::lastPageTurn = 0;
bool AppLogic::pageTurnFeedback = false;
unsigned long AppLogic::feedbackStartTime = 0;

void AppLogic::init() {
    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(4, INPUT_PULLUP);  // Next page button
    pinMode(13, INPUT_PULLUP); // Previous page button (moved from GPIO12 to GPIO13)
    
    bleKeyboard.begin();
    
    Serial.println("Piano Page Turner Ready");
    Serial.println("GPIO4 = Next page | GPIO13 = Previous page");
}

void AppLogic::update() {
    static unsigned long lastButtonPress = 0;
    const unsigned long minTimeBetweenPresses = 50;  // Minimum ms between button presses
    
    // Button reading (active LOW with pullup)
    bool nextReading = !digitalRead(4);
    bool prevReading = !digitalRead(13);
    
    // Check if enough time has passed since last button press
    if ((millis() - lastButtonPress) > minTimeBetweenPresses) {
        // Next page button
        if (nextReading && !nextPageButtonState) {
            nextPageButtonState = true;
            pageTurnFeedback = true;
            feedbackStartTime = millis();
            lastButtonPress = millis();
            if (bleKeyboard.isConnected()) {
                bleKeyboard.write(KEY_RIGHT_ARROW);
                Serial.println("Next page");
            }
        }
        
        // Previous page button
        if (prevReading && !prevPageButtonState) {
            prevPageButtonState = true;
            pageTurnFeedback = true;
            feedbackStartTime = millis();
            lastButtonPress = millis();
            if (bleKeyboard.isConnected()) {
                bleKeyboard.write(KEY_LEFT_ARROW);
                Serial.println("Previous page");
            }
        }
    }
    
    // Reset button states when released
    if (!nextReading) nextPageButtonState = false;
    if (!prevReading) prevPageButtonState = false;
    
    // LED behavior
    unsigned long currentTime = millis();
    
    // Touch feedback - blink for 200ms when touched
    if (pageTurnFeedback) {
        if (currentTime - feedbackStartTime < 200) {
            if (currentTime - lastBlink >= 50) {
                ledState = !ledState;
                digitalWrite(LED_BUILTIN, ledState);
                lastBlink = currentTime;
            }
        } else {
            pageTurnFeedback = false;
            digitalWrite(LED_BUILTIN, LOW);
            ledState = false;
        }
    }
    // Connection status - fast blink when not connected, off when connected
    else if (!bleKeyboard.isConnected()) {
        if (currentTime - lastBlink >= 200) {  // Fast blink when not paired
            ledState = !ledState;
            digitalWrite(LED_BUILTIN, ledState);
            lastBlink = currentTime;
        }
    } else {
        // Connected - LED stays off
        digitalWrite(LED_BUILTIN, LOW);
        ledState = false;
    }
}

