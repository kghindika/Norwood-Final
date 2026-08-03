#ifndef Rfid_h
#define Rfid_h

#include "GlobalVarFunc.h"
#include "Arduino.h"
#include "../others/hardware/arduino/avr/libraries/SPI/src/SPI.h"
//#include "../others/MFRC522/src/MFRC522.h"
#include "MFRC522.h"
#include "DataTransfer.h"
#include "Indicators.h"

#define ss_rfidPin 53
#define rst_rfidPin 5

class Rfid
{
    /*
        pin configuration on  RFID
        RST - 5
        MISO - 50
        MOSI - 51
        SCK - 52
        SDA/SS/CS - 53

    */

public:
    String customizedUid = "0";
    Indicators *IndicatorsObjAddress;
    Rfid(unsigned char ssPinRfideModule,
         unsigned char rstPinRfidModule,Indicators *indicatorObjAdd) : MFRC522Obj(ssPinRfideModule, rstPinRfidModule)
    {
        IndicatorsObjAddress = indicatorObjAdd;
        
    }
    void initializeRfidModuleForOperations();
    unsigned long getCustomizedUidFromCard(DataTransfer *DataTransferObjInRfidClass);
    

private:
    MFRC522 MFRC522Obj; // object to handle MFRC522 class of the third party library
    bool readCardSerialIfNewCardPresent();
    
    
};

#endif