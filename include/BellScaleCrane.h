#ifndef BellScaleCrane_h
#define BellScaleCrane_h

#define dtPinOfHx711ForCraneScale 55
#define sckPinOfHx711ForCraneScale 54
#define gainOfHx711 128

#include "GlobalVarFunc.h"
#include "Arduino.h"
#include "math.h"
#include "BellScale.h"

class BellScaleCrane : public BellScale
{

private:
    unsigned char affectingRoundUpValue = 10; // 5 represents .5 round up, 6 represents .6 round up, 7 represents .7 round up and so on.

    void deductionModeIndicatorMethod();
    String makeFloatVariableToTwoDecimalPrecision(float value);
    float mapActualBatteryVoltageToPresentableBatteryVoltage(float value);

public:
    unsigned char deductionMode = 1; // deduction modes : mode_1-1kg deduct, mode_2-2kg deduct, mode_3-3kg deduct
    float additionalDeductionWeight = 0;
    //custom variable
    int percentageValue=-1;  //not a percentage a descreate value

    BellScaleCrane(float positiveMaxLoad, float positiveMaxTare, float negativeMaxTare, float positiveMaxZero, float negativeMaxZero, unsigned char dt, unsigned char sck, unsigned char gain) : BellScale(positiveMaxLoad, positiveMaxTare, negativeMaxTare, positiveMaxZero, negativeMaxZero, dt, sck, gain) {
                                                                                                                                                                                                     // constructor
                                                                                                                                                                                                 };

    String grossWeight(float actualWeight, DataTransfer *DataTransferObj);
    String deductedWeight(String grossWeight, DataTransfer *DataTransferObj);
    void roundUpValueSetter(DataTransfer *DataTransferObj);
    void deductionModeSetter(DataTransfer *DataTransferObj);
    float additionalDeductionWeightSetter(String grossWeight, DataTransfer *DataTransferObj);
    char detectActiveDisplay();
    void automaticShutdownDueToIdle(bool isZeroDetectd);
    void BatteryChecker(DataTransfer *DataTransferObj);
    void load_affectingRoundUpValue(DataTransfer *DataTransferObj);
};

#endif
