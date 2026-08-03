
#include "../include/BellScale.h"

unsigned char BellScale::modeSelector()
{
    // function to select between calibrate mode and, measuring mode.
    /*
        mode -> pass 0/1/2 to switch between measuring mode, calibration setting mode, calibration start mode

        return:
            mode
    */
    unsigned char mode = 0;
    mode = buttonPressesObj.calibrateButtonPinPressesCount;

    if (mode == 3)
    {
        indicatorsObj.buzzerOnForTime(50);
        asm volatile("  jmp 0");
    }

    return mode;
}

void BellScale::calibrationSetting(Bluetooth *bluetoothObjAdd, BellScale *bellscaleAdd)
{
    // function to edit calibration settings.

    /*
        parameters:
            *bluetoothObjAdd -> address of the Bluetooth class object 
            *bellscaleAdd -> address of the BellScale class
    */

    indicatorsObj.buzzerOnForTime(50);
    sevenSegmentObj.showContent("", "clb-", "", "clb-", activeDisplay);
    saturateCirculerBufferInCalibration(); // ignore first 50 samples till buffer gets saturated.

    // store baselineAdcValueCalibration in EEPROM
    baselineAdcValueCalibration = long(getMovingAveragedAnalogValue());
    eepromHandleObj.storeLongValue(baselineAdcValueCalibration, 101);

    calibrateSettingsWeight = errorObj.positiveMaxLoad; // begin calibrate weight at scales maximum
    while (buttonPressesObj.calibrateButtonPinPressesCount == 1)
    {
        String BluetoothReciveDataCapture = bluetoothObjAdd->getRecivedDataViaBluetooth();
        bluetoothObjAdd->BluetoothCommandCenter(BluetoothReciveDataCapture, &(bellscaleAdd->buttonPressesObj), &(bellscaleAdd->indicatorsObj));
        buttonPressesObj.downButtonPressDetect();
        buttonPressesObj.upButtonPressDetect();
        if (buttonPressesObj.downButtonTriggerFlag)
        {
            if (calibrateSettingsWeight > minimumCalibrationWeight)
            {
                calibrateSettingsWeight = calibrateSettingsWeight - weightStepInCalibrationSettingMode;
            }
            buttonPressesObj.downButtonTriggerFlag = false;
        }

        if (buttonPressesObj.upButtonTriggerFlag)
        {
            if (calibrateSettingsWeight < maximumCalibrationWeight)
            {
                calibrateSettingsWeight = calibrateSettingsWeight + weightStepInCalibrationSettingMode;
            }
            buttonPressesObj.upButtonTriggerFlag = false;
        }
        if (consoleDebug)
        {
            Serial.print("calibrate weight :");
            Serial.println(calibrateSettingsWeight);
        }
        
        String calibrateSettingsWeightString = (String)((int)calibrateSettingsWeight) + ".0";
#ifdef crane_scale

        sevenSegmentObj.showContent(calibrateSettingsWeightString, "clb-", calibrateSettingsWeightString, "clb-", activeDisplay);
#endif

#ifdef factory_scale

#endif
    }
}

void BellScale::autoCalbrationStart()
{
    // function to start auto calibration process.

    /*
        known weight = adc value of hx711/ calibration factor
    */

    indicatorsObj.buzzerOnForTime(50);
    saturateCirculerBufferInCalibration(); // ignore first 50 samples till buffer gets saturated.

    long adcValue = long(getMovingAveragedAnalogValue()) - baselineAdcValueCalibration; // -baselineAdcValueCalibration for account the initial weight prior to actual weight
    calibrationFactor = adcValue / calibrateSettingsWeight;
    eepromHandleObj.storeFloatValue(calibrationFactor, 106);
    indicatorsObj.buzzerOnForTime(200);
    if (consoleDebug)
    {
        Serial.print("calibration weight :");
        Serial.println(calibrateSettingsWeight);
        Serial.print("calibration factor :");
        Serial.println(calibrationFactor);
        Serial.println("calibration complete");
    }
#ifdef crane_scale
    sevenSegmentObj.showContent("donE", "clb-", "donE", "clb-", activeDisplay);
#endif
#ifdef factory_scale

#endif
    while (1)
    {
        yield();
        indicatorsObj.tareLedOn();
        delay(200);
        indicatorsObj.tareLedOff();
        indicatorsObj.zeroLedOn();
        delay(200);
        indicatorsObj.zeroLedOff();
        modeSelector();
    }
}

float BellScale::getMovingAveragedAnalogValue()
{
    // function to get adc value which undergo in moving average filter

    /*
        return:
            filteredValue -> filtered adc value of HX711
    */

    long inputToFirFilterUpdate = getAnalogReadFromHx711();
    float filteredValue = firFilterUpdate(&movingAverageFilterObj, float(inputToFirFilterUpdate));
    return filteredValue;
}

bool BellScale::autoZero()
{
    // function to auto zero at start up. leads to E-04 if initial zero out of the range
    /*
        return:
            true -> if autoZero can not perform
            false -> if autoZero is succsessfull
    */
    saturateCirculerBufferInCalibration();  // ignore first 50 samples till buffer gets saturated.
    baselineAdcValueInitialRuntime = long(getMovingAveragedAnalogValue());
    float initailZeroWeight = 0.0f;
    initailZeroWeight = (baselineAdcValueInitialRuntime - baselineAdcValueCalibration) / calibrationFactor;
    if (consoleDebug)
    {
        Serial.print("initailZeroWeight :");
        Serial.println(initailZeroWeight);
    }
    unsigned char errorCode = errorObj.initialZeroOutOfRangeError(initailZeroWeight);
    if (errorCode == 4)
    {
        if (consoleDebug)
        {
            Serial.println("E-04");
        }

#ifdef crane_scale
        sevenSegmentObj.showContent("E-04", "", "E-04", "", activeDisplay);
#endif
#ifdef factory_scale
        sevenSegmentObj.showContent("E-04");
#endif
        indicatorsObj.buzzerOnForTime(800);
        return true;
    }
    zeroFunction(baselineAdcValueInitialRuntime);
    return false;
}

void BellScale::manualZero()
{
    // Function to manually zero the scale by zero button.

    if (buttonPressesObj.zeroButtonTriggerFlag)
    {
        if (consoleDebugF)
        {
            Serial.println("Inside the manual zero function");
        }

        unsigned char errorCode = errorObj.zeroingAfterTaredError(isTareActivated);
        if (errorCode == 2)
        {
            if (consoleDebug)
            {
                Serial.println("E-02");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-02", "", "E-02", "", activeDisplay);
#endif
#ifdef factory_scale
            sevenSegmentObj.showContent("E-02");
#endif

            indicatorsObj.buzzerOnForTime(800);
            buttonPressesObj.zeroButtonTriggerFlag = false;
            return;
        }
        saturateCirculerBuffer(); // here we pass 10 to minimize time taken to saturate the buffer
        long toBeBaselineAdcValueRunTimeForZero = long(getMovingAveragedAnalogValue());
        float runTimeZeroWeight = 0.0f;
        runTimeZeroWeight = (toBeBaselineAdcValueRunTimeForZero - baselineAdcValueInitialRuntime) / calibrationFactor;
        if (consoleDebug)
        {
            Serial.print("runTimeZeroWeight :");
            Serial.println(runTimeZeroWeight);
        }
        errorCode = errorObj.runtimeZeroOutOfRangeError(runTimeZeroWeight);
        if (errorCode == 7)
        {
            if (consoleDebug)
            {
                Serial.println("E-07");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-07", "", "E-07", "", activeDisplay);
#endif
#ifdef factory_scale
            sevenSegmentObj.showContent("E-07");
#endif
            indicatorsObj.buzzerOnForTime(800);
        }
        else
        {
            zeroFunction(toBeBaselineAdcValueRunTimeForZero);
            indicatorsObj.zeroLedOn();
            isZeroActivated = true;
        }
        buttonPressesObj.zeroButtonTriggerFlag = false;
    }
}

void BellScale::manualTare()
{
    // funtion to execute when tare button is pressesd. By a ISR, ButtonPresses::tareButtonTriggerFlag will be set when button pressed.
    if (ButtonPresses::tareButtonTriggerFlag)
    {
        indicatorsObj.buzzerOnForTime(50);
        if (consoleDebugF)
        {
            Serial.println("Inside the manual tare function");
        }
        unsigned char errorCode = errorObj.doubleTareError(isTareActivated);
        if (errorCode == 6)
        {
            if (consoleDebug)
            {
                Serial.println("E-06");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-06", "", "E-06", "", activeDisplay);
#endif
#ifdef factory_scale
            sevenSegmentObj.showContent("E-06");
#endif

            indicatorsObj.buzzerOnForTime(800);
            ButtonPresses::tareButtonTriggerFlag = false;
            return;
        }

        saturateCirculerBuffer(); // here we pass 10 to minimize time taken to saturate the buffer
        long toBeBaselineAdcValurRunTimeForTare = long(getMovingAveragedAnalogValue());
        tareWeight = 0.0f;
        tareWeight = (toBeBaselineAdcValurRunTimeForTare - baselineAdcValueInitialRuntime) / calibrationFactor;
        if (consoleDebug)
        {
            Serial.print("tareWeight :");
            Serial.println(tareWeight);
        }

        errorCode = errorObj.maximumTareWeightExceedError(ButtonPresses::tareButtonTriggerFlag, tareWeight);
        if (errorCode == 5)
        {
            if (consoleDebug)
            {
                Serial.println("E-05");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-05", "", "E-05", "", activeDisplay);
#endif
#ifdef factory_scale
            sevenSegmentObj.showContent("E-05");
#endif
            indicatorsObj.buzzerOnForTime(800);
        }
        else
        {
            tareFunction(toBeBaselineAdcValurRunTimeForTare);
            indicatorsObj.tareLedOn();
            isTareActivated = true;
        }
    }
    ButtonPresses::tareButtonTriggerFlag = false;
}

void BellScale::saturateCirculerBuffer(unsigned char ignoreSampleCount)
{
    // function to ignore first 10 samples of the circuler buffer till buffer get saturated in measuring mode.

    /*
        ignoreSampleCount -> sample count that we need to ignore
    */
    unsigned long first = millis();
    ;
    for (unsigned char i = 0; i < ignoreSampleCount; i++)
    {
        getMovingAveragedAnalogValue();
    }
    unsigned long second = millis();
    if (consoleDebug)
    {
        Serial.print("time taken:");
        Serial.println(second - first);
    }
}

void BellScale::saturateCirculerBufferInCalibration(unsigned char ignoreSampleCount)
{
    // function to ignore first 100 samples of the circuler buffer till buffer get saturated in calibration mode.

    /*
        ignoreSampleCount -> sample count that we need to ignore
    */
    unsigned long first = millis();
    indicatorsObj.tareAndzeroBothOn();
    for (unsigned char i = 0; i < ignoreSampleCount; i++)
    {
        getMovingAveragedAnalogValue();
    }
    indicatorsObj.tareAndzeroBothOff();
    unsigned long second = millis();
    if (consoleDebug)
    {
        Serial.print("time taken:");
        Serial.println(second - first);
    }
}

void BellScale::zeroFunction(long toBeBaselineAdcValueRunTimeForZero)
{
    // Function to set scale to zero
    if (consoleDebugF)
    {
        Serial.println("Inside the zero function");
    }
    offsetAnalogValue = toBeBaselineAdcValueRunTimeForZero;
}

void BellScale::tareFunction(long toBeBaselineAdcValurRunTimeForTare)
{
    // function defined for tare function. This tare function is not same as HX711 library tare function.
    if (consoleDebugF)
    {
        Serial.println("Inside the tare function");
    }

    offsetAnalogValue = toBeBaselineAdcValurRunTimeForTare;
}

long BellScale::getAnalogReadFromHx711()
{
    // function to read original adc value from HX711.(uses HX711.h library)
    /*
    return:
        hx711Object.read_average(1) -> original adc value of hx711
    */
    return hx711Object.read_average(1);
}

void BellScale::loadBluetoothSerialNumber(DataTransfer *DataTransferObj)
{
    // Function to load bluetoothSerialNumber to RAM from the EEPROM
    String sn;
    long bluetoothSerialNumber = eepromHandleObj.readLongValue(bluetoothSerialNumberEepromStoreAndReadStartByte);
    if (isnan(bluetoothSerialNumber) || bluetoothSerialNumber <= 0)
    {
        // If value stored in EEPROM is nan or zero.
        sn = "000000";
        DataTransferObj->set_sn(sn);
    }
    else
    {
        sn = String(bluetoothSerialNumber);
        DataTransferObj->set_sn(sn);
    }
}

void BellScale::bluetoothSerialNumberInputter()
{
    // Function to programme/embed bluetooth serial number into the scale.
    if (buttonPressesObj.externalBluetoothSnUpdateTriggerFlag)
    {
        eepromHandleObj.storeLongValue(BluetoothSerialNumberToEmbed.toInt(), bluetoothSerialNumberEepromStoreAndReadStartByte);
        buttonPressesObj.externalBluetoothSnUpdateTriggerFlag = false;
        asm volatile("  jmp 0"); // restart the micro controller
    }
}

void BellScale::loadCalibrationFactorAndBaslineAtCalibration()
{
    // Function to load calibration factor to RAM from the EEPROM.
    calibrationFactor = eepromHandleObj.readFloatValue(calibrationFactorEepromStoreAndReadStartByte);
    baselineAdcValueCalibration = eepromHandleObj.readLongValue(baselineAdcValueCalibrationStoreAndReadStartByte);
    indicatorsObj.buzzerOnForTime(50);
}

bool BellScale::checkForZeroValueCalibrationFactor()
{
    /*
        Funcion to check wheather the calibration factor stored in EEPROM is zero or NaN. In initial release of the
        product, EEPROM has calibration factor of value zero(0.00). If the value is zero, direct it to
        calibration straight-away.
    */

    /*
         return:
             true - for E-08 error
             false - for no E-08 error
    */
    if (consoleDebug)
    {
        Serial.print("calibration factor :");
        Serial.println(calibrationFactor);
    }

    unsigned char captureErrorCode = errorObj.initialReleaseCalibrationFactorZeroError(calibrationFactor);

    if (captureErrorCode == 8)
    {
        if (consoleDebug)
        {
            Serial.println("E-08");
        }

#ifdef crane_scale
        sevenSegmentObj.showContent("E-08", "", "E-08", "", activeDisplay);
#endif
#ifdef factory_scale
        sevenSegmentObj.showContent("E-08");
#endif
        indicatorsObj.buzzerOnForTime(800);
        return true;
    }
    else
    {
        return false;
    }
}

float BellScale::getWeight()
{
    // function to get weight values, provide weight with higest resolution. d=minimum weight step HX711 can translate

    /*
        return:
            weight -> measured weight
    */

    float weight = 0.0f;
    weight = (long(getMovingAveragedAnalogValue()) - offsetAnalogValue) / calibrationFactor;
    if (consoleDebug)
    {
        Serial.print("Actual weight(d=minimum):");
        Serial.println(weight);
    }
    return weight;
}

bool BellScale::checkInitialZero(String grossWeight)
{
    // function to check weight is in zero when there is no load.
    /*
        parameters:
            grossWeight -> gross weight calculated by grossWeight().
        return:
            true -> if equals to 0, false -> if equals to 1
    */
    if (grossWeight.equals("0.0"))
    {
        indicatorsObj.initialZeroLedOn();
        return true;
    }
    else
    {
        indicatorsObj.initialZeroLedOff();
        return false;
    }
}

void BellScale::checkWeightStability(stabilizer *sta, String grossWeight)
{
    // function to check weight stability in measuring mode
    /*
        parameters:
            *sta -> address of the stabilizer struct object 
            grossWeight -> output of the grossWeight() function
    */

    sta->stabilizerBuf[sta->stabilizerBufIndex] = grossWeight;
    sta->stabilizerBufIndex++;
    if (sta->stabilizerBufIndex == firFilterLength)
    {
        sta->stabilizerBufIndex = 0;
    }

    if ((sta->stabilizerBuf[0].equals(sta->stabilizerBuf[firFilterLength - 1]) && sta->stabilizerBuf[0].equals(sta->stabilizerBuf[int((firFilterLength - 1) / 2)])) && (grossWeight.equals("0.0") == false))
    {
        indicatorsObj.stableLedOn();
    }
    else
    {
        indicatorsObj.stableLedOff();
    }
}

void BellScale::checkOverLoadConditions(float measuredWeight)
{
    // function to check both overload coditions(1-normal overload,2-overload after tared)
    /*
        parameters:
            measuredWeight -> weight return by the getWeight() function.
    */
    if (isTareActivated)
    {
        unsigned char captureErrorCode = errorObj.overLoadAfterTaredError(tareWeight, measuredWeight);
        if (captureErrorCode == 1)
        {
            if (consoleDebug)
            {
                Serial.println("E-01");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-01", "", "E-01", "", activeDisplay);
#endif
#ifdef factory_scale

#endif
            indicatorsObj.buzzerOnForTime(800);
        }
    }

    if (!isTareActivated)
    {
        unsigned char captureErrorCode = errorObj.overLoadError(measuredWeight);
        if (captureErrorCode == 3)
        {
            if (consoleDebug)
            {
                Serial.println("E-03");
            }

#ifdef crane_scale
            sevenSegmentObj.showContent("E-03", "", "E-03", "", activeDisplay);
#endif
#ifdef factory_scale

#endif
            indicatorsObj.buzzerOnForTime(800);
        }
    }
}

#ifdef crane_scale

void BellScale::buttonPressCheckerInMeasuringMode()
{
    // Function to check button intaractions
    buttonPressesObj.downButtonPressDetect();
    buttonPressesObj.upButtonPressDetect();
    buttonPressesObj.modeButtonPressDetect();
    buttonPressesObj.zeroButtonPressDetect();
    buttonPressesObj.displayChangeButtonPressDetect();
}

#endif
