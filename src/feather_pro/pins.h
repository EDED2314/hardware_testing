#pragma once

// Feather Pro. Pin names are the schematic net names, from ISS-PCB branch
// Feather-Pro-dev-Schematics (boards/Feather_Pro).

// SPI bus: LR2021, E22 and LCD
#define SPI_MOSI 7
#define SPI_SCK 8
#define SPI_MISO 9

// I2C bus: ADS7138 (0x14), MAX17048 (0x36), INA745 (0x44)
#define I2C_SCL 5
#define I2C_SDA 6

// LR2021 (NiceRF LoRa2021-915MHz)
#define LR2021_BUSY 1
#define LR2021_CS 2
#define LR2021_nRST 4
#define LR2021_GPIO9 10
#define LR2021_GPIO8 11
#define LR2021_GPIO7 12

// E22-400MM22S (SX1268). TXEN is not on an MCU pin: it is wired to the radio's own DIO2.
#define E22_DIO1 14
#define E22_DIO3 15
#define E22_CS 16
#define E22_BUSY 17
#define E22_RESET 18
#define E22_RXEN 21

// LCD (Adafruit 2.2" TFT, product 1480)
#define LCD_RST 26
#define LCD_CS 33
#define LCD_BL 43
#define LCD_D_C 44

// microSD. Only DAT0 reaches the MCU, so the bus is 1-bit.
#define SD_CLK 35
#define SD_DAT0 36
#define SD_CMD 48

// Buttons, low when pressed
#define BUTTON_UP 34
#define BUTTON_LEFT 38
#define BUTTON_CENTER 39
#define BUTTON_RIGHT 40
#define BUTTON_DOWN 41

#define ADS_ALERT 13
#define INA_ALERT 42
#define BUZZER 47

// ADS7138 channels, not MCU pins. Use them as ADCAddress{...}.
#define GPIO_0 0 // header J8.1
#define GPIO_1 1 // header J8.2
#define LED_RED 2
#define LED_ORANGE 3
#define LED_GREEN 4
#define LED_BLUE 5
#define MAX_ALERT 7 // MAX17048 alert, low when active
