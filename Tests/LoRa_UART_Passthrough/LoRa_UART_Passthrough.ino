/*
  Test Flex LoRa UART

  Create a simple LoRa UART to USB passthrough

  Note: the Flex schematic refers to the STM32 UART as UART. In reality, it is UART1.
  RX : PA10. TX : PA9

  This will connect CH342 B to LoRa UART for STM32 CubeProgrammer firmware update

  Remove the Flex GNSS module and use jumper wires to link: Flex GNSS UART1 to UART2
  (TX -> RX and RX -> TX)

  * * * * * * * * * * ^
  * * * * * * * * * *

  * * * * * * * * * *
  * * * * * * * * * *

  A * B * * * * * * *
  * * * * B A * * * *

  STM32 CubeProgrammer settings:
  UART
  Port: set this to the CH342 B USB UART
  Baudrate: 57600
  Parity: None
  RTS: LOW <-- This avoids the reset when the CubeProgrammer connects to COM
  DTR: LOW <-- This avoids the reset when the CubeProgrammer connects to COM

  Connect and program the STM32 with RTK_Torch_STM32_LoRa_v2_0_2.bin

*/

// ---------------------------------------

#include <SparkFun_I2C_Expander_Arduino_Library.h> // Click here to get the library: http://librarymanager/All#SparkFun_I2C_Expander_Arduino_Library

SFE_PCA95XX io(PCA95XX_PCA9534); // Create a PCA9534

const int gpioExpanderSwitch_S1 = 0; // Controls U16 switch 1: connect ESP UART0 to CH342 or SW2
const int gpioExpanderSwitch_S2 = 1; // Controls U17 switch 2: connect SW1 to RS232 Output or GNSS UART4
const int gpioExpanderSwitch_S3 = 2; // Controls U18 switch 3: connect ESP UART2 to GNSS UART3 or LoRa UART2
const int gpioExpanderSwitch_S4 = 3; // Controls U19 switch 4: connect GNSS UART2 to 4-pin JST TTL Serial or LoRa UART0
const int gpioExpanderSwitch_LoraEnable = 4;   // LoRa_EN
const int gpioExpanderSwitch_GNSS_Reset = 5;   // RST_GNSS
const int gpioExpanderSwitch_LoraBoot = 6;     // LoRa_BOOT0 - Used for bootloading the STM32 radio IC
const int gpioExpanderSwitch_PowerFastOff = 7; // PWRKILL
const int gpioExpanderNumSwitches = 8;

// ---------------------------------------

HardwareSerial loraSerial(2);

void setup()
{
  Serial.begin(57600); // Run Serial at 57600 baud

  loraSerial.setRxBufferSize(2048);
  loraSerial.setTimeout(1);
  loraSerial.begin(115200, SERIAL_8N1, 26, 27); // Run LoraSerial at 115200 baud

  delay(250);

  Wire.begin(15, 4); //SDA, SCL - RTK Flex

  while (Serial.available())
    Serial.read();

  while (io.begin(0x21) == false) //Flex is at 0x21
  {
    if (Serial.available()) ESP.restart();
  }

  // Don't set PWRKILL (pin 7) or GNSS reset (pin 5) to low
  for (int i = 0; i < gpioExpanderNumSwitches; i++)
  {
    if (i == gpioExpanderSwitch_GNSS_Reset || i == gpioExpanderSwitch_PowerFastOff)
      io.digitalWrite(i, HIGH);
    else
      io.digitalWrite(i, LOW);
    io.pinMode(i, OUTPUT);
  }

  io.digitalWrite(gpioExpanderSwitch_S4, HIGH); // Route ESP32 UART1 to LoRa UART via SW4

  io.digitalWrite(gpioExpanderSwitch_LoraEnable, HIGH); // Turn off VCC_3V2

  delay(250);

  io.digitalWrite(gpioExpanderSwitch_LoraBoot, HIGH); // Pull LoRa BOOT0 HIGH
  io.digitalWrite(gpioExpanderSwitch_LoraEnable, LOW); // Turn on VCC_3V2

  delay(100);

  while (Serial.available())
    Serial.read();
  while (loraSerial.available())
    loraSerial.read();  

  io.digitalWrite(gpioExpanderSwitch_LoraBoot, LOW); // Pull LoRa BOOT0 LOW
}

// ---------------------------------------

void loop() {

  // Passthrough

  if (Serial.available()) {
    loraSerial.write(Serial.read());
  }
  
  if (loraSerial.available()) {
    Serial.write(loraSerial.read());
  }
}
