#ifndef Indicators_h
#define Indicators_h

#include "GlobalVarFunc.h"
#include "arduino.h"

class Indicators
{

public:
    Indicators();
    void tareLedOn();
    void tareLedOff();
    void zeroLedOn();
    void zeroLedOff();
    void buzzerOn();
    void buzzerOff();
    void initialZeroLedOn();
    void initialZeroLedOff();
    void stableLedOn();
    void stableLedOff();
    void buzzerOnForTime(unsigned int delayTime);
    void tareAndzeroBothOn();
    void tareAndzeroBothOff();

#ifdef crane_scale
    void only_zero();                   // new function
    void only_lowOrMode_1LedOn();
    void only_averageOrMode_2LedOn();
    void only_highOrMode_3Led();

    //put fucntion prototype here
   // void new_mode_five();
    
    void only_displayA_LedOn();
    void only_displayB_LedOn();

#endif

private:
    unsigned char initialLed = 57;
    unsigned char stableLed = 56;
    unsigned char tareLed = 6;
    unsigned char zeroLed = 7;
    unsigned char buzzer = 9;
#ifdef crane_scale
    unsigned char lowOrMode_1Led = 10;
    unsigned char averageOrMode_2Led = 4;
    unsigned char highOrMode_3Led = 3;
    unsigned char displayA_Led = 13;
    unsigned char displayB_Led = 14;

#endif

};

#endif
