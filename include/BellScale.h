#ifndef BellScale_h
#define BellScale_h

#include "GlobalVarFunc.h"
#include "Arduino.h"
#include "HX711.h"
#include "Error.h"
#include "EepromHandle.h"
#include "ButtonPresses.h"
#include "FirFilter.h"
#include "Indicators.h"
#include "SevenSegment.h"
#include "DataTransfer.h"
#include "Rfid.h"
#include "Bluetooth.h"

class BellScale
{

public:
    long baselineAdcValueInitialRuntime = 0; // should be allocate value in start up(checker va)
    long baselineAdcValueCalibration = 0;    // should be allcate value in calibration
    float calibrationFactor = 0.00000f;      // This value should be replace with value inside the EEPROM at start up.

    Error errorObj;                   // object to handle errors
    ButtonPresses buttonPressesObj;   // object to handle button presses
    FirFilter movingAverageFilterObj; // struct member to handle moving average filter
    Indicators indicatorsObj;         // object to handle indicators
    SevenSegment sevenSegmentObj;     // object to handle seven segment display
    Rfid RfidObj;                     // object to handle RFID
    EepromHandle eepromHandleObj;     // object to handle eeprom

#ifdef crane_scale
    char activeDisplay = 'A';
#endif

    BellScale(float positiveMaxLoad, float positiveMaxTare, float negativeMaxTare, float positiveMaxZero, float negativeMaxZero, unsigned char dt, unsigned char sck, unsigned char gain)
        : hx711Object(dt, sck, gain),
          errorObj(positiveMaxLoad, positiveMaxTare, negativeMaxTare, positiveMaxZero, negativeMaxZero),
          RfidObj(ss_rfidPin, rst_rfidPin, &indicatorsObj)
    {
        // constructor
        firFilterInit(&movingAverageFilterObj);
    }

    unsigned char modeSelector();
    void calibrationSetting(Bluetooth *bluetoothObjAdd, BellScale *bellscaleAdd);
    bool autoZero();
    void manualZero();
    long getAnalogReadFromHx711();
    void loadCalibrationFactorAndBaslineAtCalibration();
    void loadBluetoothSerialNumber(DataTransfer *DataTransferObj);
    void bluetoothSerialNumberInputter();
    bool checkForZeroValueCalibrationFactor();
    void autoCalbrationStart();
    float getMovingAveragedAnalogValue();
    float getWeight();
    void tareFunction(long toBeBaselineAdcValurRunTimeForTare);
    void manualTare();
    bool checkInitialZero(String grossWeight);
    void checkOverLoadConditions(float measuredWeight);

    typedef struct
    {
        String stabilizerBuf[firFilterLength] = {"0", "0", "0", "0", "0"};
        unsigned char stabilizerBufIndex = 0;

    } stabilizer;
    stabilizer stabilizerObj; // member object to handle stabilizer struct.

    void checkWeightStability(stabilizer *sta, String grossWeight);

#ifdef crane_scale
    void buttonPressCheckerInMeasuringMode();
#endif

private:
    HX711 hx711Object; // object to interface with HX711 library

    bool isTareActivated = false;
    bool isZeroActivated = false;
    float offsetWeight; // weight difference from baseline
    long offsetAnalogValue;
    float calibrateSettingsWeight = 0.00000f;
    float tareWeight = 0.0f;

    void saturateCirculerBuffer(unsigned char ignoreSampleCount = 10);
    void saturateCirculerBufferInCalibration(unsigned char ignoreSampleCount = 50);
    void filteringAdcValues();
    void filterAdcValuesWithCondition();
    long getAverageFilteredAdcValue();
    void zeroFunction(long toBeBaselineAdcValueRunTimeForZero);
    void resetFunction();
};

#endif