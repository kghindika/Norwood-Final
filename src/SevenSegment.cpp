#include "../include/SevenSegment.h"

void SevenSegment::mapper(String displayString, unsigned char *buffer)
{
    // function to prepare data to display in seven segment.
    /*
        parameter:
            displayString -> string form of data that need to display on a seven segment module
            *buffer -> address of buffer we need to store encoded digit display data
    */

    if (consoleDebugF)
    {
        Serial.println("Inside the seven segment mapper function");
        Serial.print("string to display :");
        Serial.println(displayString);
    }

    /*
    D.P g f e d c b a   segment LEDS
    8   7 6 5 4 3 2 1   represent bits
    1   0 1 0 0 0 1 1   ex: o
    */

    unsigned char digitMapper[digitMapperBufferLength] = {
        0b11000000, // 0     192   64
        0b11111001, // 1     249   121
        0b10100100, // 2     164   36
        0b10110000, // 3     176   48
        0b10011001, // 4     153   25
        0b10010010, // 5     146   18
        0b10000010, // 6     131   3
        0b11111000, // 7     248   120
        0b10000000, // 8     128   0
        0b10011000, // 9     152   24
        0b10000000, // .     128   0
        0b11111111, //       255   127
        0b10000110, // E     134
        0b10111111, // -     191
        0b10100001, // d     161
        0b10100111, // c     198
        0b11001111, // l
        0b10000011, // b
        0b11000000, // D
        0b10100011, // o
        0b10101011,  // n
        0b10001110  //F
    };

    unsigned char decimalPointPlace = 0;
    int j = 0;
    bool decimalPointAvailableFlag = false;
    for (int i = (digitsPerSegment - 1); i >= 0; i--) //(digitsPerSegment-1) -> we take 0 as well to represent one digit of the segment
    {
        int asciiValue = displayString[displayString.length() - 1 - j];
        j++;
        switch (asciiValue)
        {
        case 48:
         
        case 79:
            buffer[i] = digitMapper[0];
            break;

        case 49:
            buffer[i] = digitMapper[1];
            break;

        case 50:
            buffer[i] = digitMapper[2];
            break;

        case 51:
            buffer[i] = digitMapper[3];
            break;

        case 52:
            buffer[i] = digitMapper[4];
            break;

        case 53:
            buffer[i] = digitMapper[5];
            break;

        case 54:
            buffer[i] = digitMapper[6];
            break;

        case 55:
            buffer[i] = digitMapper[7];
            break;

        case 56:
            buffer[i] = digitMapper[8];
            break;

        case 57:
            buffer[i] = digitMapper[9];
            break;

        case 46:
            decimalPointAvailableFlag = true;
            decimalPointPlace = i;
            i = i + 1;
            break;

        case 0:
            buffer[i] = digitMapper[11];
            break;

        case 69:
            buffer[i] = digitMapper[12];
            break;

        case 45:
            buffer[i] = digitMapper[13];
            break;

        case 100:
            buffer[i] = digitMapper[14];
            break;

        case 99:
            buffer[i] = digitMapper[15];
            break;

        case 108:
            buffer[i] = digitMapper[16];
            break;

        case 98:
            buffer[i] = digitMapper[17];
            break;

        case 68:
            buffer[i] = digitMapper[18];
            break;

        case 111:
            buffer[i] = digitMapper[19];
            break;

        case 110:
            buffer[i] = digitMapper[20];
            break;

        case 70:
            buffer[i] = digitMapper[21];
            break;

        default:
            buffer[i] = digitMapper[11];
        }
    }

    if (decimalPointAvailableFlag)
    {
        buffer[decimalPointPlace] = buffer[decimalPointPlace] & 0b01111111;
        decimalPointAvailableFlag = true;
    }
}

void SevenSegment::displayDataOnSegments(unsigned char *buffer)
{
    sr.setAll(buffer);
}

#ifdef crane_scale

unsigned char displayDigitBuffer1[digitsPerSegment] = {255};
unsigned char displayDigitBuffer2[digitsPerSegment] = {255};
unsigned char concatedDisplayDigitBuffer[segmentCount] = {255};

void SevenSegment::bufferMerger(unsigned char numberOfBuffers)
{
    // function to merge buffers if we have more than one seven segment module
    /*
        parameters:
            numberOfBuffers-> number of seven segment modules we are using
    */
    // for factory scale we have 1 module
    // for crane scale we have 2 modules
    // for platform scale we have 3 modules

    for (unsigned char i = 0; i < numberOfBuffers * digitsPerSegment; i++)
    {
        // since seven segment digit module uses FIFO method we should send displayDigitBuffer1 data first
        if (i <= 3)
        {
            concatedDisplayDigitBuffer[i] = displayDigitBuffer1[i];
        }
        if (i > 3 && i <= 7)
        {
            concatedDisplayDigitBuffer[i] = displayDigitBuffer2[i - 4];
        }
    }
}

void SevenSegment::showContent(String displayString1_A, String displayString2_A, String displayString1_B, String displayString2_B, char activeDisplayAtTheTime)
{
    // function to display required data on seven segment display
    /*
        parameters:
            displayString1_A -> data to show on segment module 1 for display A
            displayString2_A -> data to show on segment module 2 for display A
            displayString1_B -> data to show on segment module 1 for display B
            displayString2_B -> data to show on segment module 2 for display B
            activeDisplayAtTheTime -> active display at a perticuler time, can active display A or B by display change button.
    */

    if (activeDisplayAtTheTime == 'A')
    {
        mapper(displayString2_A, displayDigitBuffer2);
        mapper(displayString1_A, displayDigitBuffer1);
        bufferMerger();
        displayDataOnSegments(concatedDisplayDigitBuffer);
        return;
    }

    if (activeDisplayAtTheTime == 'B')
    {
        mapper(displayString2_B, displayDigitBuffer2);
        mapper(displayString1_B, displayDigitBuffer1);
        bufferMerger();
        displayDataOnSegments(concatedDisplayDigitBuffer);
        return;
    }
}

void SevenSegment::blankDisplay()
{
    // Function to have blank seven segment display
    sr.setAllHigh();
}

#endif

#ifdef factory_scale

unsigned char displayDigitBuffer1[digitsPerSegment] = {255};

void SevenSegment::showContent(String displayString)
{
    mapper(displayString, displayDigitBuffer1);
    displayDataOnSegments(displayDigitBuffer1);
}
#endif
