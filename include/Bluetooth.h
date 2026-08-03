#ifndef Bluetooth_h
#define Bluetooth_h

#include "GlobalVarFunc.h"
#include "Arduino.h"
#include "DataTransfer.h"
#include "ButtonPresses.h"
#include "Indicators.h"



class Bluetooth
{

private:
    String PrepareJsonData(DataTransfer *DataTransferObj);
    int cn_value = 0;
    int rup_value = 0;
    bool perFlag=false;
    bool parseBluetoothString(char* str, int &cn, int &rup);
public:
    Bluetooth();
    void initBluetooth();
    void sendDataViaBluetooth(DataTransfer *DataTransferObj);
    String getRecivedDataViaBluetooth();
    void BluetoothCommandCenter(String &bluetoothCommand,ButtonPresses *ButtonPressesObjInBluetoothClass,Indicators *IndicatorsObjInBluetoothClass);
};

#endif