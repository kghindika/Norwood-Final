
#define crane_scale // change macro name definition according to usage.(factory scale -> factory_scale , crane scale -> crane_scale) 
#define _scale
#define consoleDebug 0
#define consoleDebugF 0
#define BluetoothDataTransfer 1 // enable or disable bluetooth data transfer, 0-disable/1-enable
#define __AVR_ATmega2560__
#define maximumValueForUnsignedLongDataType 4294967295
#include "Arduino.h"

// definitions for SevenSegment.h and SevenSegment.cpp
#define digitsPerSegment 4 
//----------------------------------------------

#ifdef factory_scale
// definitions for BellScale.h and BellScale.cpp
#define minimumCalibrationWeight 20.00
#define maximumCalibrationWeight 800.00
#define weightStepInCalibrationSettingMode 20.00
#define maxLoadPositive 800.00
#define maxTarePositive 90.00
#define maxTareNegative -1.00
#define maxZeroPositive 24.00
#define maxZeroNegative -24.00
//----------------------------------------------

// definitions for SevenSegment.h and SevenSegment.cpp
#define segmentCount 4
//----------------------------------------------

// global variable for SevenSegment.cpp
extern unsigned char displayDigitBuffer1[digitsPerSegment]; 
//----------------------------------------------

#endif

#ifdef crane_scale
// definitions for BellScale.h and BellScale.cpp
#define minimumCalibrationWeight 5.00
#define maximumCalibrationWeight 60.00
#define weightStepInCalibrationSettingMode 5.00
#define maxLoadPositive 60.00
#define maxTarePositive 60.00
#define maxTareNegative -1.00
#define maxZeroPositive 1.80
#define maxZeroNegative -1.80
//----------------------------------------------

// definitions for SevenSegment.h and SevenSegment.cpp
#define segmentCount 8
//----------------------------------------------

// global variable for SevenSegment.cpp
extern unsigned char displayDigitBuffer1[digitsPerSegment];     //displayDigitBuffer1 used to display deducted weight
extern unsigned char displayDigitBuffer2[digitsPerSegment];     //displayDigitBuffer2 used to display gross weight
extern unsigned char concatedDisplayDigitBuffer[segmentCount];
//----------------------------------------------

// definitions for BellScaleCrane.cpp
#define vRefPositive 3.3f
#define vRefNegative 0
#define adcNumberOfQuantization 1024

#endif


// global varible for ButtonPresses.cpp.
extern int integerPartOfGrossWeight;
extern int decimalPartOfGrossWeight;

//--------------------------------------------------


// global varible for Bluetooth.cpp
extern String BluetoothSerialNumberToEmbed;
//--------------------------------------------------

