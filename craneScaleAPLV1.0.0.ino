// Main program of the crane scale

#include "include/GlobalVarFunc.h"
#include "include/BellScaleCrane.h"
#include "include/ButtonPresses.h"
#include "include/Bluetooth.h"
#include "include/DataTransfer.h"
#include "include/Rfid.h"

volatile unsigned char ButtonPresses::calibrateButtonPinPressesCount = 0;
volatile bool ButtonPresses::tareButtonTriggerFlag = false;

BellScaleCrane bellScaleCraneObj(maxLoadPositive, maxTarePositive, maxTareNegative, maxZeroPositive, maxZeroNegative, dtPinOfHx711ForCraneScale, sckPinOfHx711ForCraneScale, gainOfHx711);
DataTransfer DataTransferObj;   // object to handle necessary scale data to bluetooth transmission.
Bluetooth BluetoothObj;

void setup()
{
  BluetoothObj.initBluetooth();
  bellScaleCraneObj.RfidObj.initializeRfidModuleForOperations();
  bellScaleCraneObj.BatteryChecker(&DataTransferObj);
  bellScaleCraneObj.sevenSegmentObj.showContent(DataTransferObj.get_vt(),"-dc-",DataTransferObj.get_vt(),"-dc-",(bellScaleCraneObj.detectActiveDisplay()));
}

void loop()
{
  String BluetoothReciveDataCapture = BluetoothObj.getRecivedDataViaBluetooth();
  BluetoothObj.BluetoothCommandCenter(BluetoothReciveDataCapture, &bellScaleCraneObj.buttonPressesObj, &bellScaleCraneObj.indicatorsObj);
  unsigned char modeCapture = bellScaleCraneObj.modeSelector(); // mode - 0 -> measuring mode,mode - 1 -> calibration settings mode,mode - 2 -> calibration start mode

  if (modeCapture == 0)
  {
    // measuring mode
    static bool executeOnlyOnce_1 = true;
    static bool executeOnlyOnce_2 = true;
    static bool isCalibrationFactorIsZero = false;
    static bool isE04Occured = false;
    static bool isE04OccuredAtAnyInvoke = false;

    if (executeOnlyOnce_1)
    {
      bellScaleCraneObj.loadBluetoothSerialNumber(&DataTransferObj);
      bellScaleCraneObj.load_affectingRoundUpValue(&DataTransferObj);
      bellScaleCraneObj.loadCalibrationFactorAndBaslineAtCalibration();
      isCalibrationFactorIsZero = bellScaleCraneObj.checkForZeroValueCalibrationFactor();
      executeOnlyOnce_1 = false;
    }
    if (!isCalibrationFactorIsZero)
    {

      if (executeOnlyOnce_2)
      {

        isE04Occured = bellScaleCraneObj.autoZero();
        if (isE04Occured)
        {
          executeOnlyOnce_2 = true;
          isE04OccuredAtAnyInvoke = true;
        }
        else
        {
          executeOnlyOnce_2 = true;
          if (!isE04OccuredAtAnyInvoke)
          {
            executeOnlyOnce_2 = false;
            if (consoleDebug)
            {
              Serial.println("Scale pre-settings are completed");
            }
          }
        }
      }

      if (!isE04OccuredAtAnyInvoke && !isE04Occured)
      {
        bellScaleCraneObj.buttonPressCheckerInMeasuringMode(); // checking more than once to achive responsiveness
        bellScaleCraneObj.manualTare();
        bellScaleCraneObj.manualZero();

        float myac=bellScaleCraneObj.getWeight();
        String floatString = String(myac, 1);
        float actualWeightFromLoadCell=floatString.toFloat();
       // float actualWeightFromLoadCell = bellScaleCraneObj.getWeight();

        
        String grossWeight = bellScaleCraneObj.grossWeight(actualWeightFromLoadCell, &DataTransferObj);
        bellScaleCraneObj.checkOverLoadConditions(actualWeightFromLoadCell);
        bool isZero = bellScaleCraneObj.checkInitialZero(grossWeight);
        bellScaleCraneObj.automaticShutdownDueToIdle(isZero);
        bellScaleCraneObj.checkWeightStability(&bellScaleCraneObj.stabilizerObj, grossWeight);
        bellScaleCraneObj.buttonPressCheckerInMeasuringMode(); // checking more than once to achive responsiveness
        bellScaleCraneObj.deductionModeSetter(&DataTransferObj);
        // String BluetoothReciveDataCapture = BluetoothObj.getRecivedDataViaBluetooth();
        // BluetoothObj.BluetoothCommandCenter(BluetoothReciveDataCapture, &bellScaleCraneObj.buttonPressesObj, &bellScaleCraneObj.indicatorsObj);
        int totalDeductionWeightCapture = bellScaleCraneObj.additionalDeductionWeightSetter(grossWeight, &DataTransferObj);
        bellScaleCraneObj.roundUpValueSetter(&DataTransferObj); 
        String deductedWeight = bellScaleCraneObj.deductedWeight(grossWeight, &DataTransferObj);
        
        char activeDisplayCapture = bellScaleCraneObj.detectActiveDisplay();
        bellScaleCraneObj.sevenSegmentObj.showContent(deductedWeight, grossWeight, (String)totalDeductionWeightCapture, grossWeight, activeDisplayCapture);
        bellScaleCraneObj.buttonPressCheckerInMeasuringMode(); // checking more than once to achive responsiveness
        // bellScaleCraneObj.checkOverLoadConditions(bellScaleCraneObj.getWeight(), bellScaleCraneObj.grossWeight(bellScaleCraneObj.getWeight()));
        bellScaleCraneObj.bluetoothSerialNumberInputter();
        bellScaleCraneObj.BatteryChecker(&DataTransferObj);
        bellScaleCraneObj.RfidObj.getCustomizedUidFromCard(&DataTransferObj);
        BluetoothObj.sendDataViaBluetooth(&DataTransferObj);
      }
    }
  }

  if (modeCapture == 1)
  {
    // calibration settings mode
    bellScaleCraneObj.calibrationSetting(&BluetoothObj,&bellScaleCraneObj);
  }

  if (modeCapture == 2)
  {
    // calibration start mode
    bellScaleCraneObj.autoCalbrationStart();
  }
}
