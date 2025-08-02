/*
   A simple SD mount test.
*/
#include "SdFat.h"

int pin_spiSCK = 18;
int pin_spiPICO = 21; //microSD SDI
int pin_spiPOCI = 19; //microSD SDO
int pin_spiCS = 22;
int pin_sd_cd = 39;

SdFs sd;

void setup()
{
  Serial.begin(115200);
  delay(250);
  Serial.println("SD connection test");

  pinMode(pin_sd_cd, INPUT_PULLUP);

  SPI.begin(pin_spiSCK, pin_spiPOCI, pin_spiPICO, pin_spiCS);

#define SD_CONFIG SdSpiConfig(pin_spiCS, SHARED_SPI, SD_SCK_MHZ(16))
  //#define SD_CONFIG SdSpiConfig(pin_spiCS, DEDICATED_SPI, SD_SCK_MHZ(16))

  if (sd.cardBegin(SD_CONFIG) == false)
    Serial.println("SD initialization failed!!!");
  else
    Serial.println("SD initialized");
}

void loop()
{
  if (digitalRead(pin_sd_cd) == LOW)
    Serial.println("Card detected!");
  else
    Serial.println("No card detected");

  if (Serial.available()) ESP.restart();

  delay(500);
}
