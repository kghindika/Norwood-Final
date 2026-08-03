#include "../include/Indicators.h"

Indicators::Indicators()
{
    pinMode(initialLed, OUTPUT);
    pinMode(stableLed, OUTPUT);
    pinMode(tareLed, OUTPUT);
    pinMode(zeroLed, OUTPUT);
    pinMode(buzzer, OUTPUT);

    digitalWrite(initialLed, LOW);
    digitalWrite(stableLed, LOW);
    digitalWrite(tareLed, LOW);
    digitalWrite(zeroLed, LOW);
    digitalWrite(buzzer, LOW);

#ifdef crane_scale
    pinMode(lowOrMode_1Led, OUTPUT);
    pinMode(averageOrMode_2Led, OUTPUT);
    pinMode(highOrMode_3Led, OUTPUT);
    pinMode(displayA_Led, OUTPUT);
    pinMode(displayB_Led, OUTPUT);

    digitalWrite(lowOrMode_1Led, LOW);
    digitalWrite(averageOrMode_2Led, LOW);
    digitalWrite(highOrMode_3Led, LOW);
    digitalWrite(displayA_Led, LOW);
    digitalWrite(displayB_Led, LOW);
#endif
}

void Indicators::tareLedOn()
{
    digitalWrite(tareLed, HIGH);
}

void Indicators::tareLedOff()
{
    digitalWrite(tareLed, LOW);
}

void Indicators::zeroLedOn()
{
    digitalWrite(zeroLed, HIGH);
}

void Indicators::zeroLedOff()
{
    digitalWrite(zeroLed, LOW);
}

void Indicators::initialZeroLedOn()
{
    digitalWrite(initialLed, HIGH);
}

void Indicators::initialZeroLedOff()
{
    digitalWrite(initialLed, LOW);
}

void Indicators::buzzerOn()
{
    digitalWrite(buzzer, HIGH);
}

void Indicators::buzzerOff()
{
    digitalWrite(buzzer, LOW);
}

void Indicators::buzzerOnForTime(unsigned int delayTime)
{
    // function to trigger buzzer for provided time
    /*
        parameters:
            delayTime -> buzzer triggering time
    */
    digitalWrite(buzzer, HIGH);
    delay(delayTime);
    digitalWrite(buzzer, LOW);
}

void Indicators::tareAndzeroBothOn()
{
    digitalWrite(tareLed, HIGH);
    digitalWrite(zeroLed, HIGH);
}

void Indicators::tareAndzeroBothOff()
{
    digitalWrite(tareLed, LOW);
    digitalWrite(zeroLed, LOW);
}

void Indicators::stableLedOn()
{
    digitalWrite(stableLed, HIGH);
}

void Indicators::stableLedOff()
{
    digitalWrite(stableLed, LOW);
}

#ifdef crane_scale



void Indicators::only_zero()
{
    digitalWrite(lowOrMode_1Led, LOW);
    digitalWrite(averageOrMode_2Led, LOW);
    digitalWrite(highOrMode_3Led, LOW);
}

void Indicators::only_lowOrMode_1LedOn()
{
    // function to indicate low led only. Since at a given time only one deduction mode can be activated.
    digitalWrite(lowOrMode_1Led, HIGH);
    digitalWrite(averageOrMode_2Led, LOW);
    digitalWrite(highOrMode_3Led, LOW);
}

void Indicators::only_averageOrMode_2LedOn()
{
    // function to indicate average led only. Since at a given time only one deduction mode can be activated.
    digitalWrite(lowOrMode_1Led, LOW);
    digitalWrite(averageOrMode_2Led, HIGH);
    digitalWrite(highOrMode_3Led, LOW);
}

void Indicators::only_highOrMode_3Led()
{
    // function to indicate high led only. Since at a given time only one deduction mode can be activated.
    digitalWrite(lowOrMode_1Led, LOW);
    digitalWrite(averageOrMode_2Led, LOW);
    digitalWrite(highOrMode_3Led, HIGH);
}
  

// function  to signal mode 4
/*
void Indicators::new_mode_five()
{
    // function to indicate high led only. Since at a given time only one deduction mode can be activated.
    digitalWrite(lowOrMode_1Led, HIGH);
    digitalWrite(averageOrMode_2Led, HIGH);
    digitalWrite(highOrMode_3Led, LOW);
}
    */


void Indicators::only_displayA_LedOn()
{
    // function to indicate only displayA led. Since at a given time only one deduction mode can be activated.
    digitalWrite(displayA_Led, HIGH);
    digitalWrite(displayB_Led, LOW);
}

void Indicators::only_displayB_LedOn()
{
    // function to indicate only displayB led. Since at a given time only one deduction mode can be activated.
    digitalWrite(displayA_Led, LOW);
    digitalWrite(displayB_Led, HIGH);
}

#endif