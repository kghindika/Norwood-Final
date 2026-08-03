

#include "../include/EepromHandle.h"

void EepromHandle::storeUnsignedChar(unsigned char byteValue, int eepromByteToWrite)
{
    // function to store unsigned char values to EEPROM
    /*
    parameters:
        byteValue -> unsigend char value to store in eeprom
        eepromByteToWrite -> unsigned char needs only one byte, this is the byte address
    */

    EEPROM.write(eepromByteToWrite, byteValue);

}

void EepromHandle::storeIntValue(int twoByteValue, int eepromStartByteToWrite)
{
    // function to store int values to EEPROM
    /*
    parameters:
        twoByteValue -> int value which is needed to store in eeprom
        eepromStartByteToWrite -> int needs two bytes, this should be the starting address
    */
    EEPROM.put(eepromStartByteToWrite, twoByteValue);
}

void EepromHandle::storeUnsignedIntValue(unsigned int twoByteValue, int eepromStartByteToWrite)
{
    // function to store  unsigned int values to EEPROM
    /*
    parameters:
        twoByteValue -> unsigned int value which is needed to store in eeprom
        eepromStartByteToWrite -> unsigned int needs two bytes, this should be the starting address
    */
    EEPROM.put(eepromStartByteToWrite, twoByteValue);
}

void EepromHandle::storeFloatValue(float fourByteValue, int eepromStartByteToWrite)
{
    // function to store  float values to EEPROM
    /*
    parameters:
        fourByteValue -> float value which is needed to store in eeprom
        eepromStartByteToWrite -> float needs four bytes, this should be the starting address
    */

    EEPROM.put(eepromStartByteToWrite, fourByteValue);
}

void EepromHandle::storeLongValue(long fourByteValue, int eepromStartByteToWrite)
{
    // function to store  long values to EEPROM
    /*
    parameters:
        fourByteValue -> long value which is needed to store in eeprom
        eepromStartByteToWrite -> long needs four bytes, this should be the starting address
    */
    EEPROM.put(eepromStartByteToWrite, fourByteValue);
}

unsigned char EepromHandle::readUnsignedChar(int eepromByteToRead)
{
    // function to read unsigned char values from EEPROM
    /*
    parameters:
        eepromByteToRead -> address of the byte to read
    */
    unsigned char getUnsignedCharValue = 0;
    getUnsignedCharValue = EEPROM.get(eepromByteToRead, getUnsignedCharValue);
    return getUnsignedCharValue;
}

int EepromHandle::readIntValue(int eepromStartByteToRead)
{
    // function to read int values to EEPROM
    /*
    parameters:
        eepromStartByteToRead -> address of the starting byte to read
    */
    int getIntValue = 0;
    getIntValue = EEPROM.get(eepromStartByteToRead, getIntValue);
    return getIntValue;
}

unsigned int EepromHandle::readUnsignedIntValue(int eepromStartByteToRead)
{
    // function to read unsigned int values to EEPROM
    /*
    parameters:
        eepromStartByteToRead -> address of the starting byte to read
    */

    unsigned int getunsignedIntValue = 0;
    getunsignedIntValue = EEPROM.get(eepromStartByteToRead, getunsignedIntValue);
    return getunsignedIntValue;
}

float EepromHandle::readFloatValue(unsigned int eepromStartByteToRead)
{
    // function to read float values to EEPROM
    /*
    parameters:
        eepromStartByteToRead -> address of the starting byte to read
    */

    float getFloatValue = 0.0;
    getFloatValue = EEPROM.get(eepromStartByteToRead, getFloatValue);
    return getFloatValue;
}

long EepromHandle::readLongValue(unsigned int eepromStartByteToRead)
{
    // function to read long values to EEPROM
    /*
    parameters:
        eepromStartByteToRead -> address of the starting byte to read
    */
   long getLongValue = 0;
   getLongValue = EEPROM.get(eepromStartByteToRead,getLongValue);
   return getLongValue;
}
