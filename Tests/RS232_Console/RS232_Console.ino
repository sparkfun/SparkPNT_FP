/*
  Test Flex 5-pin RS232 connections
*/

#include <SparkFun_I2C_Expander_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_I2C_Expander_Arduino_Library

SFE_PCA95XX io(PCA95XX_PCA9534); // Create a PCA9534

void setup()
{
  Serial.begin(115200);
  delay(250);
  Serial.println("SparkFun Flex RS232 example");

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

  while (Serial.available())
    Serial.read();

  Serial.println("Starting IO expander");
  if (io.begin(0x21) == false) //Flex is at 0x21
  {
    Serial.println("PCA95xx not detected. Please check wiring. Freezing...");
    while (1)
      if (Serial.available()) ESP.restart();
  }

  Serial.println("RS232 test via 5-pin connector: pin 2 TXD_O (White wire), pin 5 RXD_I (Blue wire)");

  //Don't set PWRKILL (pin 7) or GNSS reset (pin 5) to low
  for (int i = 0; i <= 7; i++)
  {
    if (i == 5 || i == 7)
      io.digitalWrite(i, HIGH);
    else
      io.digitalWrite(i, LOW);
    io.pinMode(i, OUTPUT);
  }
}

void loop()
{
  static bool RS232 = false;

  Serial.printf("r : Reset ESP32;  s : Swap to %s\r\n", RS232 ? "USB (CH342)" : "RS232");
  Serial.flush();

  while (Serial.available())
  {
    byte incoming = Serial.read();
    if (incoming == 'r')
    {
      ESP.restart();
    }
    else if (incoming == 's')
    {
      // USB (CH342):
      // SW1: A<->B0, GPIO 0 Low
      // SW2: Don't care
      //
      // RS232:
      // SW1: A<->B1, GPIO 0 High
      // SW2: A<->B0, GPIO 1 Low

      RS232 ^= true; // Toggle

      io.digitalWrite(0, RS232 ? HIGH : LOW);
    }
  }

  delay(500);
}
