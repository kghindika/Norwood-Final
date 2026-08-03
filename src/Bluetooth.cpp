#include "../include/Bluetooth.h"

String BluetoothSerialNumberToEmbed = "";

Bluetooth::Bluetooth()
{
}

void Bluetooth::initBluetooth()
{
    Serial.begin(9600, SERIAL_8N1); // buad - 9600, parity - No, stopBit - 1 (configure this accoring to HC-05 uart settings)
    while (!Serial)
        ;

    // Serial.println("Serial done");
}

String Bluetooth::PrepareJsonData(DataTransfer *DataTransferObj)
{
    // function to prepare scale data into JSON format

    /*
        Below shows the data transfer by scale via bluetooth(Prasad version)
            Serial.print("{\"e\":\"");
            Serial.print(0);
            Serial.print("\",\"id\":\"");
            Serial.print(hex_num);
            Serial.print("\",\"sn\":\"");
            Serial.print(SN);
            Serial.print("\",\"aw\":\"");
            Serial.print(WithDecimal);
            Serial.print("\",\"dw\":\"");
            Serial.print(deductibleVale);
            Serial.print("\",\"nw\":\"");
            Serial.print(NetWegihtBl);//RoundValues(scale.get_units()));
            Serial.print("\",\"bx\":\"");
            Serial.print(0);
            Serial.print("\",\"vt\":\"");
            Serial.print(voltage);
            Serial.println("\"}");

    */

    String jsonData = "";
    jsonData = "{\"e\":\"" + DataTransferObj->get_e() + "\",\"id\":\"" + DataTransferObj->get_id() + "\",\"sn\":\"" + DataTransferObj->get_sn() + "\",\"aw\":\"" + DataTransferObj->get_aw() + "\",\"dw\":\"" + DataTransferObj->get_dw() + "\",\"nw\":\"" + DataTransferObj->get_nw() + "\",\"bx\":\"" + DataTransferObj->get_bx() + "\",\"rp\":\"" + DataTransferObj->get_rp() + "\",\"md\":\"" + DataTransferObj->get_md() + "\",\"or\":\"" + DataTransferObj->get_or_() + "\",\"mode\":\"" + DataTransferObj->get_mode() + "\",\"vt\":\"" + DataTransferObj->get_vt() + "\"}";

    return jsonData;
}

void Bluetooth::sendDataViaBluetooth(DataTransfer *DataTransferObj)
{
    // function to send data via bluetooth or print data to console.
    static unsigned long firstTime = millis();
    unsigned long secondTime = millis();
    long duration = secondTime - firstTime;
    if (duration > 300 || (((DataTransferObj->get_id()).equals("0")) == false))
    {
        firstTime = secondTime;

        String preparedJsonData = PrepareJsonData(DataTransferObj);
        if (BluetoothDataTransfer)
        {
            Serial.println(preparedJsonData);
        }
    }
}

String Bluetooth::getRecivedDataViaBluetooth()
{

    // Function to read data coming from external module which is connected via bluetooth
    /*
        HC-05 uses bluetooth v2.0 , it typically ranges in 1-3mbps(Mega bits per second)
        If we thinkon worst case: data rate would be 1mbps.
        On 1 mbps datarate, for transfer 1 bit it only takes 1 micro second.
        Assuming our largest data lenth is 10 characters, to transfer 10 characters, it only takes 10micro seconds.
    */

    Serial.setTimeout(10); // To be on the safe side, lets set 10 milliseconds as time out to the readString().

    String recivedData = "";
    if (Serial.available() > 0)
    {
        recivedData = Serial.readString();
    }
    return recivedData;
}

void Bluetooth::BluetoothCommandCenter(String &bluetoothCommand, ButtonPresses *ButtonPressesObjInBluetoothClass, Indicators *IndicatorsObjInBluetoothClass)
{
    // Function to control scale through bluetooth commands
  //  Serial.print("Bluetooth command received:");
    Serial.println(bluetoothCommand);

    if (bluetoothCommand.equals("Calib"))
    {
        // Calibration mode button pressed on external bluetooth device
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPresses::calibrateButtonPinPressesCount++;

        return;
    }

    if (bluetoothCommand.equals("up"))
    {
        // up button pressed on external bluetooth device
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->upButtonTriggerFlag = true;
        return;
    }

    if (bluetoothCommand.equals("down"))
    {
        // down button pressed on external bluetooth device
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->downButtonTriggerFlag = true;
        return;
    }

    if (bluetoothCommand[0] == 'S' && bluetoothCommand[1] == 'N')
    {
        // S/N update button pressed on external bluetooth device
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->externalBluetoothSnUpdateTriggerFlag = true;
        BluetoothSerialNumberToEmbed = "";
        unsigned char i = 2;
        do
        {
            BluetoothSerialNumberToEmbed += bluetoothCommand[i];
            i++;
        } while (i < bluetoothCommand.length());

        if (consoleDebug)
        {
            Serial.print("Bluetooth SerialNumber ToEmbed:");
            Serial.println(BluetoothSerialNumberToEmbed);
        }

        return;
    }

    char inputChar[32];
    bluetoothCommand.toCharArray(inputChar, 32);

    if (parseBluetoothString(inputChar, cn_value, rup_value)) 
    {
     
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->externalBluetoothRoundUpTriggerFlag[rup_value - 1] = true; //set the round value
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);

        if(perFlag)
        {

             ButtonPressesObjInBluetoothClass->percentageDeductionWeightModeSetterFlag[cn_value]=true;

        }
        else
        {
            
            ButtonPressesObjInBluetoothClass->externalBluetoothDeductionWeightModeSetterFlag[cn_value]=true;

        }


    } 



   
    /*

    if (bluetoothCommand.equals("Cny1"))
    {
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->externalBluetoothDeductionWeightMode_1_SetterFlag = true;
        ButtonPressesObjInBluetoothClass->percentageFlag=false;
    }
    
    */

   
    ////////////////////hashsan percentage fuctions goes here
    /*

    if (bluetoothCommand.equals("Cny1p"))
    {
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->percentageDeductionWeightMode_1_SetterFlag= true;
        ButtonPressesObjInBluetoothClass->percentageFlag=true;
    }

    */
/////////////////////////////////////////////////////////////////////////////////

/*

    if (bluetoothCommand.equals("Rup5"))
    {
        // Rup5 button pressed on external bluetooth device
        IndicatorsObjInBluetoothClass->buzzerOnForTime(50);
        ButtonPressesObjInBluetoothClass->externalBluetoothRoundUp5TriggerFlag = true;
        return;
    }

*/
   
}

bool Bluetooth::parseBluetoothString(char* str, int &cn, int &rup)
{
    
  if (sscanf(str, "Cny%dp_Rup%d", &cn, &rup) == 2) 
  {
    perFlag=true;       //percentage value
    return true; 
  }
  
  // Format 2: Cnyxp_Rupx (e.g., "Cny3p_Rup4")
  // Note: Format 1 and 2 actually use the same pattern "Cny%dp_Rup%d" 
  // because %d automatically handles 1, 2, or more digits!

  // Format 3: Cnyxx_Rupx or Cnyx_Rupx (e.g., "Cny12_Rup5" or "Cny3_Rup4")
  if (sscanf(str, "Cny%d_Rup%d", &cn, &rup) == 2) 
  {
    perFlag=false;            //descreate value
    return true;
  }

  return false; // If no format matched
}

