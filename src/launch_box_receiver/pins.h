#pragma once

// Launch Box Receiver. Pin names are the schematic net names, from ISS-PCB branch
// launch-box-receiver (boards/Launch_Box/Receiver/Launch_Box_Receiver).

// ADC inputs. Each sits behind a 200k/22k divider unless noted.
#define IGN2_SENSE 1	   // low side of igniter 2
#define IGN1_SENSE 2	   // low side of igniter 1
#define CMP_OUT_REG_RAIL 4 // 3V3 through 200k/26.1k (net cmp_out_reg_rail, comparator U4 is DNP)
#define CMP_IN_REG_RAIL 5  // VSYS (net cmp_in_reg_rail)
#define VPRYO_SENSE 6	   // V_IGN, spelled as on the schematic

// Outputs
#define CONTINUITY_1_LED 8 // D5 blue and J8.1
#define CONTINUITY_2_LED 9 // D6 blue and J8.3
#define ALARM 10		   // FET Q3, alarm on J9
#define FIRE_1 11		   // FET Q1, igniter 1
#define FIRE_2 12		   // FET Q2, igniter 2
#define LED_BLUE 15
#define LED_GREEN 16
#define LED_ORANGE 17
#define LED_RED 18

// TPS25990 eFuse (I2C 0x40)
#define PG 21
#define I2C_SDA 40
#define I2C_SCL 41
#define SMBUS_ALERT 42
#define NFAULT 47
#define VBAT_ENABLE 48 // EN/UVLO, high turns the 12 V output on

// E22-900MM22S (SX1262)
#define SX1262_GPIO_2 13 // DIO2
#define SX1262_GPIO_1 14 // DIO1
#define SX1262_BUSY 26
#define SX1262_RESET 33
#define SPI0_MISO 34
#define SPI0_MOSI 35
#define SPI0_SCK 36
#define SX1262_TX_EN 37
#define SX1262_RX_EN 38
#define SX1262_CS 44
