/*
  Test Flex LoRa UART2

  Create a simple LoRa UART2 to USB passthrough

  This will connect CH342 B to LoRa UART2 for STM32 Cube firmware update
*/

// ---------------------------------------

#include <SparkFun_I2C_Expander_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_I2C_Expander_Arduino_Library

SFE_PCA95XX io(PCA95XX_PCA9534); // Create a PCA9534

// ---------------------------------------

HardwareSerial loraSerial(2);

void setup()
{
  Serial.begin(57600); // Run Serial at 57600 baud

  loraSerial.setRxBufferSize(2048);
  loraSerial.setTimeout(1);
  loraSerial.begin(115200, SERIAL_8N1, 14, 17); // Run LoraSerial at 115200 baud

  while (Serial.available())
    Serial.read();

  if (io.begin(0x21) == false) //Flex is at 0x21
  {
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

  io.digitalWrite(2, HIGH); // Route ESP32 UART2 to LoRa UART2 via SW3

  io.digitalWrite(6, HIGH); // Pull LoRa BOOT0 HIGH

  io.digitalWrite(4, HIGH); // Bring LoRa out of reset

  delay(50);

  io.digitalWrite(6, LOW); // Pull LoRa BOOT0 LOW
}

// ---------------------------------------

void loop() {

  // Passthrough

  while (Serial.available()) {
    loraSerial.write(Serial.read());
  }
  
  while (loraSerial.available()) {
    Serial.write(loraSerial.read());
  }
}
