#ifndef SevenSegment_h
#define SevenSegment_h

#include "GlobalVarFunc.h"
#include "Arduino.h"
#include "ShiftRegister74HC595.h"

#define digitMapperBufferLength 22

class SevenSegment
{

private:
    const unsigned char segmentDI_pin = 58;
    const unsigned char segmentCK_pin = 59;
    const unsigned char segmentLE_pin = 2;
    ShiftRegister74HC595<segmentCount> sr;
    void mapper(String displayString, unsigned char *buffer);
    void displayDataOnSegments(unsigned char *buffer);
#ifdef crane_scale
    void bufferMerger(unsigned char numberOfBuffers = 2);
#endif

public:
    SevenSegment() : sr(segmentDI_pin, segmentCK_pin, segmentLE_pin)
    {
        pinMode(segmentDI_pin, OUTPUT);
        pinMode(segmentCK_pin, OUTPUT);
        pinMode(segmentLE_pin, OUTPUT);

        digitalWrite(segmentDI_pin, LOW);
        digitalWrite(segmentCK_pin, LOW);
        digitalWrite(segmentLE_pin, LOW);
    };
    void blankDisplay();

#ifdef crane_scale
    void showContent(String displayString1_A, String displayString2_A, String displayString1_B, String displayString2_B, char activeDisplayAtTheTime);
#endif

#ifdef factory_scale
    void showContent(String displayString);
#endif
};

#endif