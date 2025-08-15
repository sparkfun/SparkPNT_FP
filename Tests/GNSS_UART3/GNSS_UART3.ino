/*
  Test Flex GNSS UART3

  Create a simple Bluetooth SPP to GNSS UART3 link
  With the Flex mosaic-X5 installed:
    Pair the ESP32 with your Android phone
    Open Serial Bluetooth Terminal
    Communicate with the X5: send "help" to get the command list in return

  If you've run RTK Everywhere on the Flex first, UART3 may be set to 230400
  baud. Adjust GNSS_BAUD if needed.
*/

// ---------------------------------------

#include <SparkFun_I2C_Expander_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_I2C_Expander_Arduino_Library

SFE_PCA95XX io(PCA95XX_PCA9534); // Create a PCA9534

// ---------------------------------------

#include "BluetoothSerial.h"

String device_name = "Flex_GNSS_UART3";

// Check if Bluetooth is available
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

// Check Serial Port Profile
#if !defined(CONFIG_BT_SPP_ENABLED)
#error Serial Port Profile for Bluetooth is not available or not enabled. It is only available for the ESP32 chip.
#endif

BluetoothSerial SerialBT;

// ---------------------------------------

#define GNSS_BAUD 230400 // Adjust if needed. X5 defaults to 115200

#define mySerialUART 2
#define mySerialTX 17
#define mySerialRX 14

HardwareSerial mySerial(mySerialUART);

// ---------------------------------------

void setup()
{
  Serial.begin(115200);
  delay(250);
  Serial.println("SparkFun Flex GNSS UART3 example");

  // ---------------------------------------

  mySerial.begin(GNSS_BAUD, SERIAL_8N1, mySerialRX, mySerialTX);

  // ---------------------------------------

  Wire.begin(15, 4); //SDA, SCL - RTK Flex

  Serial.println();
  for (byte address = 0; address < 127; address++ )
  {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0)
    {
      Serial.print("Device found at address 0x");
      if (address < 0x10)
        Serial.print("0");
      Serial.println(address, HEX);
    }
  }
  Serial.println("Done");

  // ---------------------------------------

  SerialBT.begin(device_name);  //Bluetooth device name
  //SerialBT.deleteAllBondedDevices(); // Uncomment this to delete paired devices; Must be called after begin
  Serial.printf("The device with name \"%s\" is started.\r\nNow you can pair it with Bluetooth!\r\n", device_name.c_str());

  // ---------------------------------------

  while (Serial.available())
    Serial.read();

  Serial.println("Starting IO expander");
  if (io.begin(0x21) == false) //Flex is at 0x21
  {
    Serial.println("PCA95xx not detected. Please check wiring. Freezing...");
    while (1)
      if (Serial.available()) ESP.restart();
  }

  // Don't set PWRKILL (pin 7) or GNSS reset (pin 5) to low
  for (int i = 0; i <= 7; i++)
  {
    if (i == 5 || i == 7)
      io.digitalWrite(i, HIGH);
    else
      io.digitalWrite(i, LOW);
    io.pinMode(i, OUTPUT);
  }

  // ---------------------------------------

  Serial.println("Connect via Serial Bluetooth Terminal then:");
  Serial.println("  Send a line ending to get the \"COM3>\" prompt");
  Serial.println("  Send the \"SSSSSSSSSS\" (10 S) escape sequence if needed");
  Serial.println("  Send \"help\" to get the full command list in return");
  Serial.println();
}

// ---------------------------------------

void loop() {
  while (mySerial.available()) {
    SerialBT.write(mySerial.read());
  }
  while (SerialBT.available()) {
    mySerial.write(SerialBT.read());
  }
}
