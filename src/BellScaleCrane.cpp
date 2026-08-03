#include "../include/BellScaleCrane.h"

int integerPartOfGrossWeight = 0;
int decimalPartOfGrossWeight = 0;

String BellScaleCrane::grossWeight(float actualWeight, DataTransfer *DataTransferObj)
{
    // function to get gross weight (divisional weight)
    /*
        parameters:
            actualWeight-> weight aquired from loadcell
            *DataTransferObj -> address of a DataTransfer class object

        return:
            grossWeight -> this is not the output weight of the loadcell. This is devisioned weight according to the d value of the scale.
    */

    double integerPartOfWeight;
    double decimalPartOfWeight;

    float integerPartOfActualLoadcellWeight = 0.0f;
    float decimalPartOfActualLoadcellWeight = 0.0f;

    String grossWeight = "";

    decimalPartOfWeight = modf((double)actualWeight, &integerPartOfWeight);

    integerPartOfActualLoadcellWeight = (float)integerPartOfWeight;
    decimalPartOfActualLoadcellWeight = (float)decimalPartOfWeight;

    // // make the valud to completely disregard the decimal point.
    // if((decimalPartOfActualLoadcellWeight <= 0.995 || decimalPartOfActualLoadcellWeight >= -0.995){
    //     integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
    //     decimalPartOfGrossWeight = 9;
    // }

    if (decimalPartOfActualLoadcellWeight >= 0.995 || decimalPartOfActualLoadcellWeight <= -0.995)
    {
        if (decimalPartOfActualLoadcellWeight >= 0)
        {
            integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight + 1;
            decimalPartOfGrossWeight = 0;
        }
        else
        {
            integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight - 1;
            decimalPartOfGrossWeight = 0;
        }
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.895 || decimalPartOfActualLoadcellWeight <= -0.895)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 9;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.795 || decimalPartOfActualLoadcellWeight <= -0.795)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 8;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.695 || decimalPartOfActualLoadcellWeight <= -0.695)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 7;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.595 || decimalPartOfActualLoadcellWeight <= -0.595)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 6;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.495 || decimalPartOfActualLoadcellWeight <= -0.495)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 5;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.395 || decimalPartOfActualLoadcellWeight <= -0.395)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 4;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.295 || decimalPartOfActualLoadcellWeight <= -0.295)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 3;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.195 || decimalPartOfActualLoadcellWeight <= -0.195)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 2;
    }
    else if (decimalPartOfActualLoadcellWeight >= 0.095 || decimalPartOfActualLoadcellWeight <= -0.095)
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 1;
    }
    else
    {
        integerPartOfGrossWeight = (int)integerPartOfActualLoadcellWeight;
        decimalPartOfGrossWeight = 0;
    }

    grossWeight = String(integerPartOfGrossWeight) + "." + String(decimalPartOfGrossWeight);

    if (actualWeight <= -0.095 && integerPartOfActualLoadcellWeight == 0)
    {
        grossWeight = "-" + String(integerPartOfGrossWeight) + "." + String(decimalPartOfGrossWeight);
    }

    if (consoleDebug)
    {
        Serial.print("Gross weight");
        Serial.println(grossWeight);
    }
    DataTransferObj->set_aw(grossWeight + "0");

    return grossWeight;
}

void BellScaleCrane::deductionModeSetter(DataTransfer *DataTransferObj)
{
    // function to set deduction mode from the scale buttons.
    /*
        parameters:
            *DataTransferObj -> address of a DataTransfer class object

    */

  //  String myactual=DataTransferObj->get_aw();       as a String
    float  beforRound=getWeight();  //get actual Weight
    String floatString = String(beforRound, 1);
    float f_actual=floatString.toFloat();


    if (consoleDebugF)
    {
        Serial.println("Inside deduction mode setter fuction");
    }

   /*

    if (buttonPressesObj.externalBluetoothDeductionWeightMode_1_SetterFlag)
    {
        deductionMode = 1;
        additionalDeductionWeight = 0; // reverse back additional deduction when setting main mode
        buttonPressesObj.externalBluetoothDeductionWeightMode_1_SetterFlag = false;

        percentageValue=-1;
    }

    */

   


          //set the weight value
    for (int i = 0; i < 21; i++) 
    {
    
    if (buttonPressesObj.externalBluetoothDeductionWeightModeSetterFlag[i]) 
      {
        deductionMode = i ; // Mode is 1-based (1, 2, 3)
        additionalDeductionWeight = 0;
        buttonPressesObj.externalBluetoothDeductionWeightModeSetterFlag[i] = false;
        percentageValue = -1;
        break; // Stop checking once we find the active flag
      }
    }

    for(int i = 0; i < 36;++i)
    {
        if(buttonPressesObj.percentageDeductionWeightModeSetterFlag[i] )
        {
        deductionMode = 0;

        float pdw=(f_actual * i)/ 100.0;

        additionalDeductionWeight =pdw;
        buttonPressesObj.percentageDeductionWeightModeSetterFlag[i]= false;

        percentageValue=i; //percentage is 1

        }



    }



    

    /*

     if (buttonPressesObj.percentageDeductionWeightMode_2_SetterFlag)
    {
        deductionMode = 0;

        float pdw=(f_actual * 2.0)/ 100.0;

        additionalDeductionWeight =(int)pdw;
        buttonPressesObj.percentageDeductionWeightMode_2_SetterFlag = false;

        percentageValue=2; //percentage is 2
    }

    */

    if (percentageValue > 0)
   {
    float pdw = (f_actual * percentageValue) / 100.0;
    additionalDeductionWeight = pdw;
    }



    if (buttonPressesObj.modeButtonTriggerFlag)
    {
        deductionMode = deductionMode + 1;
        if (deductionMode == 4)
        { // only have 3 deduction modes,(1,2,3) At iitial stage mode is 1.
            deductionMode = 1;
        }

        additionalDeductionWeight = 0; // reverse back additional deduction when setting main mode
        buttonPressesObj.modeButtonTriggerFlag = false;
    }


    Serial.print("Percentage value is: ");
    Serial.println(percentageValue);

    if(percentageValue==-1)
             DataTransferObj->set_mode(String(deductionMode));
    else
    {
        String pval=String(percentageValue);
        String mpval=pval+"%";
        DataTransferObj->set_mode(mpval);

        
       
    
    }
        

    // indicate the appropriate lights for deduction mode
    deductionModeIndicatorMethod();
    if (consoleDebug)
    {
        Serial.print("Main Deduction mode:");
        Serial.println(deductionMode);
    }
}



void BellScaleCrane::deductionModeIndicatorMethod()
{


    // function to set appropriate LED for relevant deduction mode.
    /*

    if (deductionmode == 0 || deductionmode == 1) 
    {
        indicatorsObj.only_zero();
        return;
       
    }

    if (deductionmode == 2 || deductionmode == 3 || deductionmode == 4) 
    {
       indicatorsObj.only_lowOrMode_1LedOn();
       return;
    }

    if (deductionmode == 5 || deductionmode == 6 || deductionmode == 7) 
    {
       indicatorsObj.only_averageOrMode_2LedOn();
        return;
    }

    if (deductionmode == 8 || deductionmode == 9 || deductionmode == 10) 
    {
       indicatorsObj.only_highOrMode_3Led();
        return;
    }
        */
    if(!buttonPressesObj.percentageFlag)
    {
       indicatorsObj.only_lowOrMode_1LedOn();
       return;
    }
    else
    {
        indicatorsObj.only_zero();
        return;
    }
        


    
}
    







float BellScaleCrane::additionalDeductionWeightSetter(String grossWeight, DataTransfer *DataTransferObj)
{

    // function to set additional deduction weight settings
    /*
        parameters:
            grossWeight-> measured gross weight
            *DataTransferObj -> address of a DataTransfer class object

        return:
            totalDeduction -> total deduction weight(deductionMode weight + additionalDeductionWeight)
    */
    if (consoleDebugF)
    {
        Serial.println("Inside the additionalDeductionWeightSetter function");
    }
    static bool additionalDeductionModeActivated = false;
    unsigned char maximumDeductionWeight = 5;
    unsigned char minimumDeductionWeight = 1;

    float totalDeduction = additionalDeductionWeight + deductionMode;

    if (buttonPressesObj.upButtonTriggerFlag)
    {
        // up button pressed
        if (totalDeduction < maximumDeductionWeight)
        {
            additionalDeductionWeight = additionalDeductionWeight + 1;
            additionalDeductionModeActivated = true;
        }
        buttonPressesObj.upButtonTriggerFlag = false;
    }
    if (buttonPressesObj.downButtonTriggerFlag)
    {
        // down button pressed
        if (totalDeduction > 1)
        {
            additionalDeductionWeight = additionalDeductionWeight - 1;
            additionalDeductionModeActivated = true;
        }
        buttonPressesObj.downButtonTriggerFlag = false;
    }

    if ((grossWeight.equals("0.0") == true) && additionalDeductionModeActivated == true)
    {
        additionalDeductionWeight = 0;
    }

    if (consoleDebug)
    {
        Serial.print("additional deduction weight:");
        Serial.println(additionalDeductionWeight);
        Serial.print("total deduction weight:");
        Serial.println(totalDeduction);
    }
    DataTransferObj->set_dw(String(totalDeduction));

    return totalDeduction;
}


// String BellScaleCrane::deductedWeight(String grossWeight, DataTransfer *DataTransferObj)
// {

//     // Function to get deducted weight(net weight): deducted weight = gross weight - deducted weight
//     /*
//         parameters:
//             grossWeight -> output of getWeight() function
//             *DataTransferObj -> address of a DataTransfer class object

//         return:
//             deductedWeight -> deducted weight(net weight)

//     */

//     float totalDeductionWeight = deductionMode + additionalDeductionWeight;

//     String deductedWeight = "0.0";

//     String integerPart = "";
//     String decimalPart = "";

//     bool minusDetectFlag = false;

//     int integerPartInt;
//     int decimalPartInt;

//     unsigned char decimalPointIndex;

//     if (grossWeight[0] == '-')
//     {
//         minusDetectFlag = true;
//     }

//     for (unsigned char i = 0; i < grossWeight.length(); i++)
//     {
//         if (grossWeight[i] == '.')
//         {
//             decimalPointIndex = i;
//             break;
//         }
//     }

//     for (unsigned char i = 0; i < decimalPointIndex; i++)
//     {
//         integerPart = integerPart + grossWeight[i];
//     }
//     integerPartInt = integerPart.toInt();

//     for (unsigned char i = decimalPointIndex + 1; i < grossWeight.length(); i++)
//     {
//         decimalPart = decimalPart + grossWeight[i];
//     }
//     decimalPartInt = decimalPart.toInt();

//     if (consoleDebug)
//     {
//         Serial.println("integerPart and decimalPart of deductedWeight function:");
//         Serial.print("integerPart:");
//         Serial.println(integerPartInt);
//         Serial.print("decimalPart:");
//         Serial.println(decimalPartInt);
//     }

//     if (minusDetectFlag)
//     {
//         deductedWeight = "0";
//         DataTransferObj->set_nw(deductedWeight);
//         deductedWeight = "0.0";
//         return deductedWeight;
//     }
//     else
//     {
//         // Special case: deductionMode = 0
//         /*
        
//         if (deductionMode == 0)
//         {
//             // Net weight = integer part
//             int netInt = integerPartInt;
//             DataTransferObj->set_nw(String(netInt));

//             // Deducted weight = decimal part exactly
//             if (decimalPart.length() > 0)
//             {
//                 deductedWeight = "0." + decimalPart; // preserve all decimals
//             }
//             else
//             {
//                 deductedWeight = "0.0";
//             }
//             DataTransferObj->set_dw(String(deductedWeight));
//             return deductedWeight;
//         }

//         */

//         // Existing logic for deductionMode > 0
//         if (decimalPartInt >= affectingRoundUpValue)
//         {
//             integerPartInt = integerPartInt + 1;
//         }

//         int roundedUpWeight = integerPartInt;

//         int deductedWeightInInt = roundedUpWeight - totalDeductionWeight;
//         if (deductedWeightInInt <= 0)
//         {
//             deductedWeight = "0";
//             DataTransferObj->set_nw(deductedWeight);
//             deductedWeight = "0.0";
//             return deductedWeight;
//         }
//         else
//         {
//             deductedWeight = String(deductedWeightInInt);
//             DataTransferObj->set_nw(deductedWeight);
//             deductedWeight = String(deductedWeightInInt) + ".0";
//             return deductedWeight;
//         }
//     }
// }


// String BellScaleCrane::deductedWeight(String grossWeight, DataTransfer *DataTransferObj)
// {
//     float gross = grossWeight.toFloat();

//     float totalDeduction = 0;


//     String st=DataTransferObj->get_rp();
//     affectingRoundUpValue=st.toInt();


//     Serial.print("Round Val :");
//     Serial.println(affectingRoundUpValue);




//     // STEP 1: Decide deduction type
//     if (percentageValue == -1)
//     {
//         // FIXED MODE
//         totalDeduction = deductionMode;
//     }
//     else
//     {
//         // PERCENTAGE MODE
//         totalDeduction = (gross * additionalDeductionWeight / 100.0);
//     }

//     // STEP 2: subtract first
//     float net = gross - totalDeduction;

//     // STEP 3: rounding (1 decimal system)
//     int wholePart = (int)net;
//     float decimalPart = net - wholePart;

//     if (decimalPart >= (affectingRoundUpValue / 10.0))
//     {
//         wholePart++;
//     }

//     float finalValue = wholePart;

//     // STEP 4: safety check (no negative weight)
//     if (finalValue <= 0)
//     {
//         DataTransferObj->set_nw("0");
//         return "0.0";
//     }

//     // STEP 5: output
//     String result = String((int)finalValue) + ".0";
//     DataTransferObj->set_nw(String((int)finalValue));

//     return result;
// }

////////////////
String BellScaleCrane::deductedWeight(String grossWeight, DataTransfer *DataTransferObj)
{
    

    // 1. Handle negative weights early
    if (grossWeight.startsWith("-"))
    {
     //   Serial.println("Minus weight detected. Returning 0.0");
        DataTransferObj->set_nw("0.0");
    //    Serial.println("=================================");
        return "0.0";
    }

    // 2. Perform math using floats to preserve exact decimals
    float grossWeightFloat = grossWeight.toFloat();
    float totalDeduction = (float)deductionMode + additionalDeductionWeight; 
    float netWeightFloat = grossWeightFloat - totalDeduction;

    if (netWeightFloat <= 0.0)
    {
        DataTransferObj->set_nw("0.0");
       // Serial.println("Net weight <= 0.0. Returning 0.0");
     //   Serial.println("=================================");
        return "0.0";
    }

    // 3. Convert Net Weight to String to extract integer and decimal parts
    String netWeightStr = String(netWeightFloat, 2); 
    
    int decimalPointIndex = netWeightStr.indexOf('.');
    String integerPart = netWeightStr.substring(0, decimalPointIndex);
    String decimalPart = netWeightStr.substring(decimalPointIndex + 1);

    int integerPartInt = integerPart.toInt();
    int firstDecimalDigit = decimalPart.substring(0, 1).toInt(); 

  //  Serial.print("Exact Net Weight: "); Serial.println(netWeightStr);
  //  Serial.print("Integer Part: "); Serial.println(integerPartInt);
 //   Serial.print("First Decimal Digit: "); Serial.println(firstDecimalDigit);
 //   Serial.print("affectingRoundUpValue: "); Serial.println(affectingRoundUpValue);

    // 4. Mathematical Roundup Check based on affectingRoundUpValue
 //   Serial.print("Roundup Check: ");
 //   Serial.print(firstDecimalDigit);
 //   Serial.print(" >= ");
 //   Serial.println(affectingRoundUpValue);

    if (firstDecimalDigit >= affectingRoundUpValue)
    {
      //  Serial.println("ROUNDUP APPLIED");
        integerPartInt += 1; 
    }
    else
    {
       // Serial.println("ROUNDUP NOT APPLIED");
    }

    // 5. Package and send final values
    // Save the exact calculated string to your database/object
    

    // Return the cleanly rounded whole number with a ".0" extension
    String returningWeight = String(integerPartInt) + ".0";
    

     DataTransferObj->set_nw(returningWeight);
 //   Serial.print("Final NW Saved: "); Serial.println(netWeightStr);
 //   Serial.print("Returning (Rounded): "); Serial.println(returningWeight);
 //   Serial.println("=================================");

    return returningWeight;
}
//////////////



char BellScaleCrane::detectActiveDisplay()
{
    // Function to detect online seven segment module type at a given time
    /*
        return:
            active display type(A or B based on the active display type)
    */

    static bool currentlyActiveDisplay = 0; // 0 for dispaly A , 1 for display B

    if (buttonPressesObj.displayChangeButtonTriggerFlag)
    {
        currentlyActiveDisplay = currentlyActiveDisplay ^ 1;
        buttonPressesObj.displayChangeButtonTriggerFlag = false;
    }

    if (!currentlyActiveDisplay)
    {
        activeDisplay = 'A';
        indicatorsObj.only_displayA_LedOn();
        return 'A';
    }

    if (currentlyActiveDisplay)
    {
        activeDisplay = 'B';
        indicatorsObj.only_displayB_LedOn();
        return 'B';
    }
}

void BellScaleCrane::load_affectingRoundUpValue(DataTransfer *DataTransferObj)
{
    // Function to load roundup value from EEPROM
    unsigned char captureEepromValue = eepromHandleObj.readUnsignedChar(affectingRoundUpValueEepromStoreAndReadStartByte);
    if (consoleDebug)
    {
        Serial.print("captureEepromValue:");
        Serial.println(captureEepromValue);
    }

    if ((captureEepromValue != 5 && //.5 round up
         captureEepromValue != 6 && //.6 round up
         captureEepromValue != 7 && //.7 round up
         captureEepromValue != 8 && //.8 round up
         captureEepromValue != 9 &&
         captureEepromValue != 10) ||
        isnan(captureEepromValue))
    {
        unsigned char defualtAffectingRoundUpValue = 10; // settings for spc no roundup limitation
        eepromHandleObj.storeUnsignedChar(defualtAffectingRoundUpValue, affectingRoundUpValueEepromStoreAndReadStartByte);
        affectingRoundUpValue = defualtAffectingRoundUpValue;
        DataTransferObj->set_rp(String(affectingRoundUpValue));
        return;
    }
    affectingRoundUpValue = captureEepromValue;
    DataTransferObj->set_rp(String(affectingRoundUpValue));
}

void BellScaleCrane::roundUpValueSetter(DataTransfer *DataTransferObj)
{
    // Function to set up round up value
    /*
        parameters:
            *DataTransferObj -> address of a DataTransfer class object

    */

    // setting up round up value via external bluetooth device

     for(int i=0;i < 9;++i)
    {
        if(buttonPressesObj.externalBluetoothRoundUpTriggerFlag[i])
        {

        affectingRoundUpValue = i+1;
        eepromHandleObj.storeUnsignedChar(affectingRoundUpValue, affectingRoundUpValueEepromStoreAndReadStartByte);
        buttonPressesObj.externalBluetoothRoundUpTriggerFlag[i]= false;

        }
    }

    /*
    if (buttonPressesObj.externalBluetoothRoundUp5TriggerFlag)
    {
        affectingRoundUpValue = 5;
        eepromHandleObj.storeUnsignedChar(affectingRoundUpValue, affectingRoundUpValueEepromStoreAndReadStartByte);
        buttonPressesObj.externalBluetoothRoundUp5TriggerFlag = false;
    }

    */
   

    DataTransferObj->set_rp(String(affectingRoundUpValue));
}

void BellScaleCrane::automaticShutdownDueToIdle(bool isZeroDetected)
{
    // Function to shutdown the scale automatically due to not measuring weights for 3 miniutes consecotively.
    /*
        parameters:
            isZeroDetected -> should pass return value of checkInitialZero()
    */
    static bool executeOnlyOnce_1 = true;
    unsigned char electronicSwitchTriggerPin = 19;
    unsigned long timeGapBeforeShutdown = 180000; // 180000
    if (executeOnlyOnce_1)
    {
        pinMode(electronicSwitchTriggerPin, OUTPUT);
        digitalWrite(electronicSwitchTriggerPin, LOW);
        executeOnlyOnce_1 = false;
    }

    static bool executeOnlyOnce_2 = true;
    if (isZeroDetected)
    {
        static unsigned long firstTime = millis();
        if (executeOnlyOnce_2)
        {
            firstTime = millis();
            executeOnlyOnce_2 = false;
        }
        unsigned long secondTime = millis();
        long duration = secondTime - firstTime;
        if (duration >= 0)
        {
            if (duration >= timeGapBeforeShutdown)
            {
                sevenSegmentObj.showContent("", "OFF", "", "OFF", detectActiveDisplay());
                indicatorsObj.buzzerOnForTime(1000);
                delay(1000);
                digitalWrite(electronicSwitchTriggerPin, HIGH);
                while (1)
                    ;
            }
        }
        if (duration < 0)
        {
            duration = ((maximumValueForUnsignedLongDataType - secondTime) + firstTime);
            if (duration >= timeGapBeforeShutdown)
            {
                sevenSegmentObj.showContent("", "OFF", "", "OFF", detectActiveDisplay());
                indicatorsObj.buzzerOnForTime(1000);
                delay(1000);
                digitalWrite(electronicSwitchTriggerPin, LOW);
                while (1)
                    ;
            }
        }
    }
    else
    {
        executeOnlyOnce_2 = true;
    }
}

void BellScaleCrane::BatteryChecker(DataTransfer *DataTransferObj)
{
    // function to check battery level of the scale
    unsigned char batteryPositiveTermial = 61;
    static float availableBatteryVoltage = 0.0f;
    float numberOfAdcQuantizations = 1024.0f;
    long analogValue = analogRead(batteryPositiveTermial);
    availableBatteryVoltage = (analogValue * (vRefPositive - vRefNegative)) / numberOfAdcQuantizations;
    float presentableBatteryVolatgeCapture = mapActualBatteryVoltageToPresentableBatteryVoltage(availableBatteryVoltage);
    String presentableBatteryVolatgeWithTwoDecimalPrecision = makeFloatVariableToTwoDecimalPrecision(presentableBatteryVolatgeCapture);
    if (consoleDebug)
    {
        Serial.print("availablePresentableBatteryVoltage:");
        Serial.println(presentableBatteryVolatgeWithTwoDecimalPrecision);
    }
    DataTransferObj->set_vt(presentableBatteryVolatgeWithTwoDecimalPrecision);
}

float BellScaleCrane::mapActualBatteryVoltageToPresentableBatteryVoltage(float value)
{
    // Function to get divider voltage and map values in the range of 4.0 ~ 1.8
    /*
        original Battery voltages       divider voltage(3.3/8.2 ratio)         mapping values
                4                                    2.8521                          4
               3.5                                   2.3886                          3
                3                                    1.9252                          2

        amplifiyingFactor and offsetFactor calculations
        upper potion->
            2.8521*Amp + off = 4
            2.3886*Amp + off = 3   By solving --> Amp = 2.1597, off = -2.1533

        Lower potion->
            2.3886*Amp + off = 3
            1.9252*Amp + off = 2   By solving --> Amp = 2.1579, off = -2.1545

    */
    float presentableBatteryVoltage = 0.0f;
    float amplifiyingFactor;
    float offsetFactor;

    if (value >= 2.3886f)
    {
        amplifiyingFactor = 2.1597f;
        offsetFactor = -2.1533f;
        presentableBatteryVoltage = (value * amplifiyingFactor) + (offsetFactor);
    }
    else
    {
        amplifiyingFactor = 2.1579f;
        offsetFactor = -2.1545f;
        presentableBatteryVoltage = (value * amplifiyingFactor) + (offsetFactor);
    }
    return presentableBatteryVoltage;
}

String BellScaleCrane::makeFloatVariableToTwoDecimalPrecision(float value)
{
    // Function to get float varaible only with two decimal precision.

    int intValue = static_cast<int>(round(value * 100));
    float floatWithTwoDecimals = intValue / 100.0f;

    return String(floatWithTwoDecimals);
}
