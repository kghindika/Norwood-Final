#ifndef Error_h
#define Error_h

#include "Arduino.h"

class Error
{

private:
public:
    float positiveMaxLoad; // maximum +load bear by the scale
    float positiveMaxTare; // maximum +tare bear by the scale
    float negativeMaxTare; // maximum -tare bear by the scale
    float positiveMaxZero; // maximum +zero bear by the scale
    float negativeMaxZero; // maximum -zero bear by the scale

    Error(float positiveMaxLoad_p, float positiveMaxTare_p, float negativeMaxTare_p, float positiveMaxZero_p, float negativeMaxZero_p)
    {
        positiveMaxLoad = positiveMaxLoad_p;
        positiveMaxTare = positiveMaxTare_p;
        negativeMaxTare = negativeMaxTare_p;
        positiveMaxZero = positiveMaxZero_p;
        negativeMaxZero = negativeMaxZero_p;
    }

    unsigned char overLoadAfterTaredError(float taredWeight, float measuringWeight);
    unsigned char zeroingAfterTaredError(bool isTareActivated);
    unsigned char overLoadError(float measuringWeight);
    unsigned char initialZeroOutOfRangeError(float initialZeoredWeight);
    unsigned char maximumTareWeightExceedError(bool isTareActivated, float taredWeight);
    unsigned char doubleTareError(bool isTareActivated);
    unsigned char runtimeZeroOutOfRangeError(float semiAutomaticZeroWeight);
    unsigned char initialReleaseCalibrationFactorZeroError(float calibrationFactor);
};

#endif
