/*

*/

#include <SparkFun_I2C_Expander_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_I2C_Expander_Arduino_Library

SFE_PCA95XX io(PCA95XX_PCA9534); // Create a PCA9534

void setup()
{
  Serial.begin(115200);
  delay(150);
  Serial.println("SparkFun PCA95XX example");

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
  //delay(100);
}

void loop()
{
  if (Serial.available())
  {
    byte incoming = Serial.read();
    if (incoming == 'r')
    {
      ESP.restart();
    }
    else if (incoming == 's')
    {
      Serial.println("Starting IO expander");
      if (io.begin(0x21) == false) //Flex is at 0x21
      {
        Serial.println("PCA95xx not detected. Please check wiring. Freezing...");
        while (1)
          if (Serial.available()) ESP.restart();
      }

      //Don't set PWRKILL (pin 7) to low
      for (int i = 0; i < 4; i++)
      {
        io.digitalWrite(i, LOW);
        io.pinMode(i, OUTPUT);
      }
      io.digitalWrite(5, HIGH); //Drive GNSS high out of reset
      io.pinMode(5, OUTPUT);
      io.digitalWrite(7, HIGH);
      io.pinMode(7, OUTPUT);
    }
    //Don't touch 0, SW1 connects to USB for programming
    else if (incoming >= '1' && incoming <= '7')
    {
      int number = incoming - '0';

      if (io.digitalRead(number) == LOW)
      {
        Serial.printf("%d high\r\n", number);
        io.digitalWrite(number, HIGH);
      }
      else //if(io.digitalRead() == HIGH)
      {
        Serial.printf("%d low\r\n", number);
        io.digitalWrite(number, LOW);
      }
    }
  }

}
