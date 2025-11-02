#ifndef APP_LOGIC_H
#define APP_LOGIC_H

#include <Arduino.h>

class AppLogic {
public:
    static void init();
    static void update();
    
    static unsigned long lastBlink;
    static unsigned long lastPrint;
    static bool ledState;
    static bool nextPageButtonState;
    static bool prevPageButtonState;
    static bool lastNextButtonState;
    static bool lastPrevButtonState;
    static unsigned long debounceDelay;
    static unsigned long lastPageTurn;
    static bool pageTurnFeedback;
    static unsigned long feedbackStartTime;
};

#endif