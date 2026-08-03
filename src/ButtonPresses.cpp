#include "../include/ButtonPresses.h"

#ifdef factory_scale
ButtonPresses::ButtonPresses()
{

    pinMode(calibrateButtonPin, INPUT_PULLUP);
    pinMode(upButtonPin, INPUT_PULLUP);
    pinMode(downButtonPin, INPUT_PULLUP);
    pinMode(tareButtonPin, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(calibrateButtonPin), calibrateButtonPinIsr, RISING);
    attachInterrupt(digitalPinToInterrupt(tareButtonPin), tareButtonPinIsr, FALLING);
}

void ButtonPresses::upButtonPressDetect()
{
    PollingPressDetector(upButtonPin, &upButtonTriggerFlag);
}

void ButtonPresses::downButtonPressDetect()
{
    PollingPressDetector(downButtonPin, &downButtonTriggerFlag);
}

#endif

#ifdef crane_scale

ButtonPresses::ButtonPresses()
{

    pinMode(calibrateButtonPin, INPUT_PULLUP);
    pinMode(upButtonPin, INPUT_PULLUP);
    pinMode(downButtonPin, INPUT_PULLUP);
    pinMode(modeButtonPin, INPUT_PULLUP);
    pinMode(tareButtonPin, INPUT_PULLUP);
    pinMode(zeroButtonPin, INPUT_PULLUP);
    pinMode(displayChangeButtonPin,INPUT_PULLUP);
    
    attachInterrupt(digitalPinToInterrupt(calibrateButtonPin), calibrateButtonPinIsr, FALLING);
    attachInterrupt(digitalPinToInterrupt(tareButtonPin), tareButtonPinIsr, FALLING);
}

void ButtonPresses::upButtonPressDetect()
{
    // function to detect upButton presses
    PollingPressDetector(upButtonPin, &upButtonTriggerFlag);
}

void ButtonPresses::downButtonPressDetect()
{
    // function to detect downButton presses
    PollingPressDetector(downButtonPin, &downButtonTriggerFlag);
}

void ButtonPresses::modeButtonPressDetect()
{
    // function to detect modeButton presses
    PollingPressDetector(modeButtonPin, &modeButtonTriggerFlag);
}

void ButtonPresses::zeroButtonPressDetect()
{
    // function to detect zeroButton presses
    PollingPressDetector(zeroButtonPin, &zeroButtonTriggerFlag);
}

void ButtonPresses::displayChangeButtonPressDetect()
{
    // function to detect displayChangeButton presses
    PollingPressDetector(displayChangeButtonPin,&displayChangeButtonTriggerFlag);
}

#endif

void calibrateButtonPinIsr()
{
    // function to detect calibrate button presses
    static unsigned long firstTime = 0;
    unsigned long secondTime = millis();
    long timeGap = secondTime - firstTime;
    if (timeGap > 0)
    {
        if (timeGap > 500)
        {
            ButtonPresses::calibrateButtonPinPressesCount++;
            firstTime = secondTime;
        }
    }
    else
    {
        timeGap = (4294967295 - firstTime) + secondTime;
        if (timeGap > 500)
        {
            ButtonPresses::calibrateButtonPinPressesCount++;
            firstTime = secondTime;
        }
    }
}

void tareButtonPinIsr()
{
    // function to detect tare button presses
    static unsigned long firstTime = 0;
    unsigned long secondTime = millis();
    long timeGap = secondTime - firstTime;
    if (timeGap > 0)
    {
        if (timeGap > 500)
        {
            ButtonPresses::tareButtonTriggerFlag = true;
            firstTime = secondTime;
        }
    }
    else
    {
        timeGap = (4294967295 - firstTime) + secondTime;
        if (timeGap > 500)
        {
            ButtonPresses::tareButtonTriggerFlag = true;
            firstTime = secondTime;
        }
    }
}

void ButtonPresses::PollingPressDetector(unsigned char pin, bool *triggerFlag)
{
    // function to detect button presses which use polling method.(includes software debouncing)
    /*
        parameters:
            pin-> button connection
            *triggerFlag -> address of the relative trigger flag for the passed pin.
    */

    if (digitalRead(pin) == 0)
    {
        static unsigned long firstTime = 0;
        unsigned long secondTime = millis();
        long timeGap = secondTime - firstTime;
        if (timeGap > 0)
        {
            if (timeGap > 500)
            {
                *triggerFlag = true;
                indicatorObjInButtonPresses.buzzerOnForTime(50);
                firstTime = secondTime;
            }
        }
        else
        {
            timeGap = (4294967295 - firstTime) + secondTime;
            if (timeGap > 500)
            {
                *triggerFlag = true;
                indicatorObjInButtonPresses.buzzerOnForTime(50);
                firstTime = secondTime;
            }
        }
    }
}