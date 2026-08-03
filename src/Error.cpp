#include "../include/Error.h"

unsigned char Error::overLoadAfterTaredError(float taredWeight, float measuringWeight)
{
    // Addition of tared weight and measuring weight(after tared) should be in range of negativeMaxLoad and positiveMaxLoad
    if ((taredWeight + measuringWeight) > positiveMaxLoad)
    {
        return 1;
    }

    return 0;
}

unsigned char Error::zeroingAfterTaredError(bool isTareActivated)
{
    // Error function when zero button is pressed and, when tare is already activated
    if (isTareActivated)
    {
        return 2;
    }

    return 0;
}

unsigned char Error::overLoadError(float measuringWeight)
{
    // Error function when loaded weight exceed maximum weight of the scale
    if (measuringWeight > positiveMaxLoad)
    {
        return 3;
    }

    return 0;
}

unsigned char Error::initialZeroOutOfRangeError(float initialZeoredWeight)
{
    // Error function to output error when baseline weight at scale start up is outside the range.
    /*
        parameters:
            initailZeoredWeight -> (baselineAdcValueInitialRuntime - baselineAdcValueCalibration)/calibration factor
    */
    if (initialZeoredWeight <= negativeMaxZero || initialZeoredWeight >= positiveMaxZero)
    {
        return 4;
    }

    return 0;
}

unsigned char Error::maximumTareWeightExceedError(bool isTareActivated, float taredWeight)
{
    // Error function to output error when tare weight is outside the range
    /*
        parameters:
            isTareActivated -> true when tare is active, false when tare is inactive
            taredWeight -> (measuredAdcValue - baselineAdcValueInitialRuntime)/calibration factor
    */
    if ((isTareActivated) && (taredWeight <= negativeMaxTare || taredWeight >= positiveMaxTare))
    {
        return 5;
    }

    return 0;
}

unsigned char Error::doubleTareError(bool isTareActivated)
{
    // Error function to output error when tare button is pressed twice back to back.
    /*
        parameters:
            isTareActivated -> true when tare is active, false when tare is inactive

    */

    if (isTareActivated)
    {
        return 6;
    }

    return 0;
}

unsigned char Error::runtimeZeroOutOfRangeError(float semiAutomaticZeroWeight)
{
    // Error function to output error when runtimezero range out of the range
    // runtimeZero is also known as semi-automatic zero(activate through zero button press)
    /*
        parameters:
            semiAutomaticZeroWeight -> (measuredAdcValue - initialRuntimeBaseline)/calibration factor
    */
    if (semiAutomaticZeroWeight <= negativeMaxZero || semiAutomaticZeroWeight >= positiveMaxZero)
    {

        return 7;
    }

    return 0;
}

unsigned char Error::initialReleaseCalibrationFactorZeroError(float calibrationFactor)
{
    // Error function to output error when calibration factor stored in EEPROM is zero(In product initial release > calibrationFactor = 0.00).
    /*
        parameters:
            calibrationFactor -> calibration factor stored in EEPROM
    */
    if (calibrationFactor == 0)
    {
        return 8;
    }
    if (isnan(calibrationFactor))
    {
        return 8;
    }

    return 0;
}

