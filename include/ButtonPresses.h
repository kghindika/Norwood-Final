
#ifndef ButtonPresses_h
#define ButtonPresses_h

#include "Arduino.h"
#include "GlobalVarFunc.h"
#include "Indicators.h"

#ifdef factory_scale

class ButtonPresses
{

public:
    ButtonPresses();
    bool upButtonTriggerFlag = false;
    bool downButtonTriggerFlag = false;

    static volatile unsigned char calibrateButtonPinPressesCount;
    static volatile bool tareButtonTriggerFlag;
    static volatile bool zeroButtonTriggerFlag;
    void PollingPressDetector(unsigned char pin, bool *triggerFlag);
    void upButtonPressDetect();
    void downButtonPressDetect();

private:
    unsigned char calibrateButtonPin = 18;
    unsigned char upButtonPin = 15;
    unsigned char downButtonPin = 11;
    unsigned char tareButtonPin = 20;
    // unsigned char zeroButtonPin = 12; define in main since it uses PCINT library
};

void calibrateButtonPinIsr();
void tareButtonPinIsr();

#endif

#ifdef crane_scale

class ButtonPresses
{

public:
    ButtonPresses();

    bool upButtonTriggerFlag = false;
    bool downButtonTriggerFlag = false;
    bool modeButtonTriggerFlag = false;
    bool zeroButtonTriggerFlag = false;
    bool displayChangeButtonTriggerFlag = false;

    /*

    bool externalBluetoothRoundUp5TriggerFlag = false;
    bool externalBluetoothRoundUp6TriggerFlag = false;
    bool externalBluetoothRoundUp7TriggerFlag = false;
    bool externalBluetoothRoundUp8TriggerFlag = false;
    bool externalBluetoothRoundUp9TriggerFlag = false;
    bool externalBluetoothRoundUp10TriggerFlag = false;
    
    */
    bool externalBluetoothRoundUpTriggerFlag[10];
    bool externalBluetoothSnUpdateTriggerFlag = false;

    /*

    bool externalBluetoothDeductionWeightMode_0_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_1_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_2_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_3_SetterFlag = false;

    //hashan addtional flags for new modes

    bool externalBluetoothDeductionWeightMode_4_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_5_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_6_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_7_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_8_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_9_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_10_SetterFlag = false;


    bool externalBluetoothDeductionWeightMode_11_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_12_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_13_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_14_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_15_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_16_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_17_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_18_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_19_SetterFlag = false;
    bool externalBluetoothDeductionWeightMode_20_SetterFlag = false;


    */
    bool externalBluetoothDeductionWeightModeSetterFlag[21];



    

    //hashans flags for percentage calculations

    /*

    bool percentageDeductionWeightMode_0_SetterFlag = false;
    bool percentageDeductionWeightMode_1_SetterFlag = false;
    bool percentageDeductionWeightMode_2_SetterFlag = false;
    bool percentageDeductionWeightMode_3_SetterFlag = false;
    bool percentageDeductionWeightMode_4_SetterFlag = false;
    bool percentageDeductionWeightMode_5_SetterFlag = false;
    bool percentageDeductionWeightMode_6_SetterFlag = false;
    bool percentageDeductionWeightMode_7_SetterFlag = false;
    bool percentageDeductionWeightMode_8_SetterFlag = false;
    bool percentageDeductionWeightMode_9_SetterFlag = false;
    bool percentageDeductionWeightMode_10_SetterFlag = false;

    bool percentageDeductionWeightMode_11_SetterFlag = false;
    bool percentageDeductionWeightMode_12_SetterFlag = false;
    bool percentageDeductionWeightMode_13_SetterFlag = false;
    bool percentageDeductionWeightMode_14_SetterFlag = false;
    bool percentageDeductionWeightMode_15_SetterFlag = false;
    bool percentageDeductionWeightMode_16_SetterFlag = false;
    bool percentageDeductionWeightMode_17_SetterFlag = false;
    bool percentageDeductionWeightMode_18_SetterFlag = false;
    bool percentageDeductionWeightMode_19_SetterFlag = false;
    bool percentageDeductionWeightMode_20_SetterFlag = false;
    bool percentageDeductionWeightMode_21_SetterFlag = false;


    bool percentageDeductionWeightMode_22_SetterFlag = false;
    bool percentageDeductionWeightMode_23_SetterFlag = false;
    bool percentageDeductionWeightMode_24_SetterFlag = false;
    bool percentageDeductionWeightMode_25_SetterFlag = false;
    bool percentageDeductionWeightMode_26_SetterFlag = false;
    bool percentageDeductionWeightMode_27_SetterFlag = false;
    bool percentageDeductionWeightMode_28_SetterFlag = false;
    bool percentageDeductionWeightMode_29_SetterFlag = false;
    bool percentageDeductionWeightMode_30_SetterFlag = false;
    bool percentageDeductionWeightMode_31_SetterFlag = false;
    bool percentageDeductionWeightMode_32_SetterFlag = false;

    bool percentageDeductionWeightMode_33_SetterFlag = false;
    bool percentageDeductionWeightMode_34_SetterFlag = false;
    bool percentageDeductionWeightMode_35_SetterFlag = false;

    bool percentageDeductionWeightMode_35_SetterFlag = false;
    */

     bool percentageDeductionWeightModeSetterFlag[36];
    






    bool percentageFlag=false;        //flag for check whether is this a percentage value or not

    int externalBluetoothRoundUpValue = 10; // default round up value

    static volatile unsigned char calibrateButtonPinPressesCount;
    static volatile bool tareButtonTriggerFlag;

    void PollingPressDetector(unsigned char pin, bool *triggerFlag);
    void upButtonPressDetect();
    void downButtonPressDetect();
    void modeButtonPressDetect();
    void zeroButtonPressDetect();
    void displayChangeButtonPressDetect();

private:
    unsigned char calibrateButtonPin = 18;     // int
    unsigned char upButtonPin = 15;            // polling
    unsigned char downButtonPin = 16;          // polling
    unsigned char tareButtonPin = 20;          // int
    unsigned char modeButtonPin = 8;           // polling
    unsigned char zeroButtonPin = 17;          // polling
    unsigned char displayChangeButtonPin = 12; // polling
    Indicators indicatorObjInButtonPresses;    // object to handle indicators
};

void calibrateButtonPinIsr();
void tareButtonPinIsr();

#endif

#endif
