# esp-spi-recovery
Recovery tool using ESP-32, a 64Mb/8MB bios chip, a phone, and a browser. 

## Configuration
### Microcontroller
I opted for an ESP-32 DEVKIT V1 because it was what I had lying around, but anything similar supported by Arduino IDE/ArduinoDroid can be used.
ArduinoDroid was used to compile and flash because I could not compile on web with ChromeOS.
ESP-32 boards and Arduino boards, as well as other common microcontrollers should be supported by ArduinoDroid and ArduinoIDE (with extra board imports).

### Web Interface
Since my ESP32 DEVKIT did not have enough flash (4MB) for the SPI chip (8MB), I used WebSerial to stream the file to the ESP-32 which then sent the write commands followed by the information in a 256 bit buffer. The WebSerial connection and ESP32 communicate via. encoded characters (i for ID, r for read, w for write, etc.) and the ESP32 sends back via Serial.print(), an Arduino C++ function. 

### BIOS Chip
I used a 64Mb (8MB) BIOS chip ([GD25Q64C - datasheet](https://www.mouser.com/datasheet/2/870/gd25q64c_v3_2_20210513-1668107.pdf?srsltid=AfmBOopYgcAmIvdgzhWg8_fSmiHpjWovlir-5ora2x4bYQIXVK5rvy_d)) from an ASUS A78M-E motherboard from an ASUS D415MT (from 2014/2015 ish). This layout should work with a Winbound W25Q64FV/FW or Micron N25Q64A, or other 8 pin 8MB BIOS chips.
