#pragma once

// Feather Duo MK2. Pin names are the schematic net names, from ISS-PCB branch
// FeatherDuoMK2 (boards/Feather/Feather_Duo_Eth).
// The E22, the LR2021 and the W5500 each have their own SPI bus (bridges R29-R34 are DNP).

// E22-400MM22S (SX1268)
#define E22_BUSY 1
#define E22_MISO 2
#define E22_MOSI 3
#define E22_CS 4
#define E22_SCK 5
#define E22_DI01 6 // DIO1
#define E22_RXEN 7
#define E22_TXEN 8
#define E22_RESET 9
#define E22_DI02 17
#define E22_DI03 21

// LR2021 (NiceRF LoRa2021-915MHz)
#define LR2021_GPIO7 10
#define LR2021_GPIO8 11
#define LR2021_GPIO9 16
#define LR2021_nRST 18
#define LR2021_MISO 26
#define LR2021_SCK 33
#define LR2021_CS 34
#define LR2021_MOSI 47
#define LR2021_BUSY 48

// LEDs
#define LED_BLUE 12
#define LED_GREEN 13
#define LED_ORANGE 14
#define LED_RED 15

// W5500 Ethernet
#define PMODE0 35 // PMODE0-2 have 10k pull-ups, which select auto-negotiation. Leave them as inputs.
#define PMODE1 36
#define W5500_MISO 37
#define W5500_SCK 38
#define W5500_MOSI 39
#define W5500_CS 40
#define W5500_RESET 41
#define W5500_INT 42
#define PMODE2 44

#define IO46 46 // header J6.1
