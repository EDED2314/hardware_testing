#pragma once

// Experiment Flight. Pin names are the schematic net names, from ISS-PCB branch
// experimental-flight (boards/Experiment-Flight).

// LR2021 (NiceRF LoRa2021-915MHz), on SPI2
#define LR2021_GPIO7 1
#define LR2021_GPIO8 2
#define LR2021_GPIO9 3
#define LR2021_nRST 4
#define LR2021_CS 5
#define LR2021_BUSY 11

// GPS (NEO-F10N, UART only)
#define N_GNSS_RESET 6 // low resets the GPS
#define GNSS_EXT_INT 7
#define LNA_EN 8	   // driven by the GPS, leave as input
#define B_UART_RX 9	   // GPS TXD
#define B_UART_TX 10   // GPS RXD

// LEDs
#define LED_RED 12
#define LED_ORANGE 13
#define LED_BLUE 14

// Flash (MKDV4GIL-AST SD NAND)
#define FLASH_DAT1 15
#define FLASH_DAT0 16
#define FLASH_CMD 17
#define FLASH_CLK 18
#define FLASH_DAT3 21
#define FLASH_DAT2 26

// SPI2: LR2021 and the two MAX31856 thermocouple chips
#define SPI2_MOSI 33
#define SPI2_MISO 34
#define MAX31856_CS_1 35 // U9, thermocouple T_1 on J10.1/J10.2
#define MAX31856_CS_2 47 // U8, thermocouple T_2 on J10.3/J10.4
#define SPI2_SCK 48

// I2C: ADS7138 (0x14) and AS5600 (0x36)
#define I2C_SCL 36
#define I2C_SDA 37

// SPI1: IMU, magnetometer, barometer
#define MAG_INT 38
#define LSM_CS 39
#define MAG_CS 40
#define MS5611_CS 41
#define SPI1_SCK 42
#define SPI1_MOSI 43
#define SPI1_MISO 44

// ADS7138 channels (the nets are VBAT_SENSE, 5V_SENSE, 3V3_SENSE, PRESSURE_SENSE)
#define VBAT_SENSE 1	 // VBAT through 100k/100k
#define SENSE_5V 2		 // 5V through 100k/100k
#define SENSE_3V3 3		 // 3V3 through 100k/100k
#define PRESSURE_SENSE 6 // PRESSURE+ (J11.1) through 4.7k/10k
