#ifndef BellScaleFactory_h
#define BellScaleFactory_h


#include "Arduino.h"
#include "../include/BellScale.h"

class BellScaleFactory : public BellScale
{

private:
    
public:

    BellScaleFactory(float positiveMaxLoad, float positiveMaxTare, float negativeMaxTare, float positiveMaxZero, float negativeMaxZero, unsigned char dt, unsigned char sck, unsigned char gain) : BellScale(positiveMaxLoad,positiveMaxTare,negativeMaxTare,positiveMaxZero,negativeMaxZero,dt,sck,gain)
    {
        //constructor
    }
    
};

#endif