#ifndef EepromHandle_h
#define EepromHandle_h

#include "GlobalVarFunc.h"
#include "EEPROM.h"

#define baselineAdcValueCalibrationStoreAndReadStartByte 101
#define calibrationFactorEepromStoreAndReadStartByte 106
#define bluetoothSerialNumberEepromStoreAndReadStartByte 111
#define affectingRoundUpValueEepromStoreAndReadStartByte 116

class EepromHandle{
    
    private:
        

    public:
        EepromHandle(){

        };

        void storeUnsignedChar(unsigned char byteValue,int eepromByteToWrite);
        void storeIntValue(int twoByteValue,int eepromStartByteToWrite);
        void storeUnsignedIntValue(unsigned int twoByteValue,int eepromStartByteToWrite);
        void storeFloatValue(float fourByteValue,int eepromStartByteToWrite);
        void storeLongValue(long fourByteValue,int eepromStartByteToWrite);


        unsigned char readUnsignedChar(int eepromByteToRead);
        int readIntValue(int eepromStartByteToRead);
        unsigned int readUnsignedIntValue(int eepromStartByteToRead);
        float readFloatValue(unsigned int eepromStartByteToRead);
        long readLongValue(unsigned int eepromStartByteToRead);


};


#endif