/*
  Power button GPIO: Good
  Adapter detection: Good

  Bluetooth LED: Good
  Battery LED: Good
  GNSS LED: On v2.1 of Flex, there is no GNSS LED available on the front panel. Only BT and PPS.

  Manual Power Off Override: Good
  Fast Software Power Off: Good

  Beeper: Too quiet

  Logging: SD interface can detect a card
  SD Card detect: Good

  LoRa:
  GNSS reset:
*/
#include <SPI.h> //Built-in

int pin_powerSenseAndControl = 34;
int pin_powerFastOff = 23;
int pin_modeButton = 25;
int pin_powerAdapterDetect = 36; // Goes low when USB cable is plugged in
int pin_bluetoothStatusLED = 32;
int pin_gnssStatusLED = 13;
int pin_beeper = 33;
int pin_microSD_CardDetect = 39;


//int pin_usbSelect = 21; //Not really on schematic? Marked as USB_SEL but goes nowhere. Detaches CH342 from USB bus.
//int pin_usbSelect2 = 12; //On schematic as GPIO12/MTDI connected to U18. Works: connects to LG290P UART1
//
//int pin_loraEnable = 19; //POCI, controller input

#include "Wire.h"

void setup()
{
  Serial.begin(115200);
  delay(150);
  Serial.println("SparkFun RTK FP Testing");

  //  pinMode(pin_loraBoot, OUTPUT);
  //  digitalWrite(pin_loraBoot, LOW);
  //
  //  pinMode(pin_loraEnable, INPUT);
  //digitalWrite(pin_loraEnable, LOW);

  pinMode(pin_powerSenseAndControl, INPUT); //No pullup

  pinMode(pin_powerFastOff, OUTPUT);
  digitalWrite(pin_powerFastOff, LOW); // Low = Stay on. High = turn off.

  pinMode(pin_modeButton, INPUT_PULLUP); //Requires pullup

  pinMode(pin_powerAdapterDetect, INPUT_PULLUP);

  pinMode(pin_bluetoothStatusLED, OUTPUT);
  digitalWrite(pin_bluetoothStatusLED, LOW);

  pinMode(pin_gnssStatusLED, OUTPUT);

  pinMode(pin_beeper, OUTPUT);

  pinMode(pin_microSD_CardDetect, INPUT_PULLUP);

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

    else if (incoming == 'p')
    {
      Serial.println("Turning fast power to high");
      delay(50); //Allow print to finish

      digitalWrite(pin_powerFastOff, HIGH);
      //digitalWrite(pin_powerFastOff, LOW); // Low = Stay on. High = turn off.
      Serial.println("We should be off!");
      delay(250);
      Serial.println("We should not be here!");
    }
    else if (incoming == 'b')
    {
      Serial.println("Turning on Bluetooth LED");
      digitalWrite(pin_bluetoothStatusLED, HIGH);
    }
    else if (incoming == 'B')
    {
      Serial.println("Driving Bluetooth LED low");
      digitalWrite(pin_bluetoothStatusLED, LOW);
    }

    else if (incoming == 'g')
    {
      Serial.println("Turning on pin_gnssStatusLED");
      digitalWrite(pin_gnssStatusLED, HIGH);
    }
    else if (incoming == 'G')
    {
      Serial.println("Driving pin_gnssStatusLED low");
      digitalWrite(pin_gnssStatusLED, LOW);
    }
    else if (incoming == 'w')
    {
      Serial.println("Beeper");
      //digitalWrite(pin_beeper, HIGH);
      analogWrite(pin_beeper, 251);
      delay(250);
      analogWrite(pin_beeper, 0);
      //digitalWrite(pin_beeper, LOW);
    }
  }

  if (digitalRead(pin_powerSenseAndControl) == LOW)
  {
    Serial.println("Power button pressed!");
    delay(200);
  }

  if (digitalRead(pin_modeButton) == LOW)
  {
    Serial.println("Fn button pressed!");
    delay(200);
  }

  if (digitalRead(pin_powerAdapterDetect) == LOW)
    digitalWrite(pin_bluetoothStatusLED, HIGH);
  else
    digitalWrite(pin_bluetoothStatusLED, LOW);

  if (digitalRead(pin_microSD_CardDetect) == LOW)
  {
    Serial.println("SD card detected!");
    delay(200);
  }
}
