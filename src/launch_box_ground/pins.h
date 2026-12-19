#pragma once

// Launch Box Ground. Pin names are the schematic net names, from ISS-PCB branch
// launch-box-ground (boards/Launch_Box/Ground/Launch_Box_Ground).

// LEDs. Each pin lights an on-board LED and a panel LED on screw terminal J7.
#define LED_RED_IGNITER_1_ARMED 1	   // D4 red, J7.1
#define LED_RED_IGNITER_2_ARMED 2	   // D5 red, J7.3
#define LED_RED_IGNITER_1_CONTINUITY 3 // D2 green, J7.5
#define LED_RED_IGNITER_2_CONTINUITY 4 // D3 green, J7.7

// Switches, high when closed. Each on-board button sits in parallel with a panel switch on a screw terminal.
#define ARMED_1 5 // SW1, J8
#define ARMED_2 6 // SW2, J9
#define LAUNCH 7  // SW3, J6

// E22-900MM22S (SX1262)
#define SX1262_CS 12
#define SPI0_SCK 14
#define SPI0_MOSI 16
#define SPI0_MISO 18
#define SX1262_RESET 34
#define SX1262_BUSY 37
#define SX1262_RX_EN 39
#define SX1262_TX_EN 40
#define SX1262_GPIO_2 41 // DIO2
#define SX1262_GPIO_1 42 // DIO1

#define BUZZER 26
