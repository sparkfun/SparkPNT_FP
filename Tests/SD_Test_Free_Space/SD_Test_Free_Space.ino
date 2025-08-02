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

SdFile logFile;
uint64_t sdCardSize;
uint64_t sdFreeSpace;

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

  csd_t csd;
  sd.card()->readCSD(&csd); // Card Specific Data
  sdCardSize = (uint64_t)512 * sd.card()->sectorCount();

  sd.volumeBegin();

  // Find available cluster/space
  sdFreeSpace = sd.vol()->freeClusterCount(); // This takes a few seconds to complete
  sdFreeSpace *= sd.vol()->sectorsPerCluster();
  sdFreeSpace *= 512L; // Bytes per sector

  String cardSize;
  stringHumanReadableSize(cardSize, sdCardSize);
  String freeSpace;
  stringHumanReadableSize(freeSpace, sdFreeSpace);
  Serial.printf("SD card size: %s / Free space: %s\r\n", cardSize, freeSpace);
}

void loop()
{
  if (Serial.available()) ESP.restart();

  delay(500);
}

// Make size of files human readable
void stringHumanReadableSize(String &returnText, uint64_t bytes)
{
    char suffix[5] = {'\0'};
    char readableSize[50] = {'\0'};
    float cardSize = 0.0;

    if (bytes < 1024)
        strcpy(suffix, "B");
    else if (bytes < (1024 * 1024))
        strcpy(suffix, "KB");
    else if (bytes < (1024 * 1024 * 1024))
        strcpy(suffix, "MB");
    else
        strcpy(suffix, "GB");

    if (bytes < (1024))
        cardSize = bytes; // B
    else if (bytes < (1024 * 1024))
        cardSize = bytes / 1024.0; // KB
    else if (bytes < (1024 * 1024 * 1024))
        cardSize = bytes / 1024.0 / 1024.0; // MB
    else
        cardSize = bytes / 1024.0 / 1024.0 / 1024.0; // GB

    if (strcmp(suffix, "GB") == 0)
        snprintf(readableSize, sizeof(readableSize), "%0.1f %s", cardSize, suffix); // Print decimal portion
    else if (strcmp(suffix, "MB") == 0)
        snprintf(readableSize, sizeof(readableSize), "%0.1f %s", cardSize, suffix); // Print decimal portion
    else if (strcmp(suffix, "KB") == 0)
        snprintf(readableSize, sizeof(readableSize), "%0.1f %s", cardSize, suffix); // Print decimal portion
    else
        snprintf(readableSize, sizeof(readableSize), "%.0f %s", cardSize, suffix); // Don't print decimal portion

    returnText = String(readableSize);
}
