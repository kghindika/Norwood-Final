#include "../include/Rfid.h"

void Rfid::initializeRfidModuleForOperations()
{
    // Function to initialize RFID. Should call prior to having any rfid communication.
    SPI.begin(); // initializing SPI bus(must do to operate successfully)
    MFRC522Obj.PCD_Init();
    MFRC522::MIFARE_Key key;
}

bool Rfid::readCardSerialIfNewCardPresent()
{
    // Funtion to check new card is near the reader and if yes, function reads card's uid

    /*
        return:
            true -> if uid is aquired, false -> if uid is unable to aquire
    */
    bool IsNewCardPresentCapture = MFRC522Obj.PICC_IsNewCardPresent(); // PICC_IsNewCardPresent return true if new card presents
    if (IsNewCardPresentCapture == false)
    {
        return false;
    }

    /*
    By PICC_ReadCardSerial, it will replace uid inside MFRC522 library(Struct uid) by card's uid if reader could read it.
    if it is possible to read uid, it returns true if not, it returns false.
    */
    bool isPossibleToReadUID = MFRC522Obj.PICC_ReadCardSerial();
    if (isPossibleToReadUID)
    {
        return true;
    }
    else
    {
        return false;
    }
}

unsigned long Rfid::getCustomizedUidFromCard(DataTransfer *DataTransferObjInRfidClass)
{
    // function to get Customized id, here we consider first 5 bytes for our id.
    /*
        parameters:
            *DataTransferObjInRfidClass -> address of the DataTransfer class object
        return:
            recreatedUid -> coustomize Uid of the rfid card
    */

    unsigned long CustomizedUid = 0;

    bool isCardSerialReadSuccessfully = readCardSerialIfNewCardPresent();
    if (isCardSerialReadSuccessfully)
    {
            char idLengthByteWise = 4;
            String hexValue = "";
            for (char i = idLengthByteWise; i >= 0; i--)
            {
                hexValue.concat(String(MFRC522Obj.uid.uidByte[i] < 0x10 ? "0" : ""));
                hexValue.concat(String(MFRC522Obj.uid.uidByte[i], HEX));
            }

            int nextInt;
            for (int i = 0; i < hexValue.length(); i++)
            {
                nextInt = int(hexValue.charAt(i));
                if (nextInt >= 48 && nextInt <= 57)
                {
                    nextInt = map(nextInt, 48, 57, 0, 9);
                }
                if (nextInt >= 65 && nextInt <= 70)
                {
                    nextInt = map(nextInt, 65, 70, 10, 15);
                }
                if (nextInt >= 97 && nextInt <= 102)
                {
                    nextInt = map(nextInt, 97, 102, 10, 15);
                }
                nextInt = constrain(nextInt, 0, 15);

                CustomizedUid = (CustomizedUid * 16) + nextInt;
            }
            this->customizedUid = (String)CustomizedUid;
            DataTransferObjInRfidClass->set_id(String(CustomizedUid));
            MFRC522Obj.PICC_HaltA();
            MFRC522Obj.PCD_StopCrypto1();
            IndicatorsObjAddress->buzzerOnForTime(100);
            return CustomizedUid;
       
    }
    CustomizedUid = 0;
    this->customizedUid = (String)CustomizedUid;
    DataTransferObjInRfidClass->set_id(String(CustomizedUid));
    return CustomizedUid;
}