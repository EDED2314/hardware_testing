/* basic testing script for feather pro board bringup */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <SD_MMC.h>

#include "pins.h"
#include "common/i2c_util.h"
#include "common/radio_ping.h"
#include "common/emmc_functions.h"
#include "ads7138-q1.h"
#include "ina745b.h"

#include <Adafruit_ILI9341.h>

#define WAIT_FOR_SERIAL

// #define MCU_TEST
//  expect 0x14 (ADS7138), 0x44 (INA745) and, with a battery plugged in, 0x36 (MAX17048)
//  #define I2C_SCAN
//  the four LEDs hang off the ADS7138, so this is also the LED test
//  #define ENABLE_ADS
//  the MAX17048 is powered from VBAT, so it only answers with a battery plugged in
//  #define ENABLE_FUEL_GAUGE
//  #define ENABLE_INA
//  #define ENABLE_BUTTONS
//  #define ENABLE_LCD
//  // needs a card in the slot at boot
#define ENABLE_SD
// #define ENABLE_BUZZER

// Attach antennas first
// #define ENABLE_E22
// #define ENABLE_LR2021

#ifdef ENABLE_E22
#define E22_FREQ 430.0 // MHz, same as the old MIDAS test
SX1268 e22 = new Module(E22_CS, E22_DIO1, E22_RESET, E22_BUSY, SPI);
#endif

#ifdef ENABLE_LR2021
#define LR2021_FREQ 915.0 // MHz, the module is the 915 MHz variant
LR2021 lr2021 = new Module(LR2021_CS, LR2021_GPIO9, LR2021_nRST, LR2021_BUSY, SPI);
#endif

#ifdef ENABLE_ADS
bool light_state = false;
#endif

#ifdef ENABLE_INA
ina745b INA(0x44); // A1 = 3V3, A0 = GND
#endif

#ifdef ENABLE_LCD
Adafruit_ILI9341 LCD(LCD_CS, LCD_D_C, LCD_RST);
#endif

void setup()
{
	Serial.begin(9600);

	Serial.println("HELLO");

#ifdef WAIT_FOR_SERIAL
	while (!Serial)
	{
	};
	Serial.println("Serial ready");
#endif

	delay(1000);

	SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

	Wire.begin(I2C_SDA, I2C_SCL);
	Serial.println("Initialized SPI");

	pinMode(LR2021_CS, OUTPUT);
	pinMode(E22_CS, OUTPUT);
	pinMode(LCD_CS, OUTPUT);

	digitalWrite(LR2021_CS, HIGH);
	digitalWrite(E22_CS, HIGH);
	digitalWrite(LCD_CS, HIGH);

#ifdef ENABLE_ADS
	if (!ADS7138Init())
	{
		Serial.println("could not init ads");
	}
	else
	{
		Serial.println("ads init successfully");
	}

	adcPinMode(ADCAddress{LED_RED}, OUTPUT);
	adcPinMode(ADCAddress{LED_ORANGE}, OUTPUT);
	adcPinMode(ADCAddress{LED_GREEN}, OUTPUT);
	adcPinMode(ADCAddress{LED_BLUE}, OUTPUT);
	adcPinMode(ADCAddress{MAX_ALERT}, INPUT);
#endif

#ifdef ENABLE_INA
	INA.init();
#endif

#ifdef ENABLE_BUTTONS
	// pulled up on the board
	pinMode(BUTTON_UP, INPUT);
	pinMode(BUTTON_DOWN, INPUT);
	pinMode(BUTTON_LEFT, INPUT);
	pinMode(BUTTON_RIGHT, INPUT);
	pinMode(BUTTON_CENTER, INPUT);
#endif

#ifdef ENABLE_LCD
	pinMode(LCD_BL, OUTPUT);
	digitalWrite(LCD_BL, HIGH);

	LCD.begin();
	// a working panel answers 0x9C here. 0x00 or 0xFF means nothing came back on MISO.
	Serial.printf("LCD power mode: 0x%02X\n", LCD.readcommand8(ILI9341_RDMODE));
	LCD.setTextSize(3);
#endif

#ifdef ENABLE_SD
	// CMD and DAT0 have 10k pull-ups, so both must idle high with or without a card. When DAT0 sits low the
	// SD driver only says "sdmmc_host_start_command returned 0x107". The weak pull-downs make a missing
	// pull-up read 0, as a short to ground does.
	pinMode(SD_CMD, INPUT_PULLDOWN);
	pinMode(SD_DAT0, INPUT_PULLDOWN);
	delay(1);
	Serial.printf("SD idle CMD: %d DAT0: %d (both must be 1)\n", digitalRead(SD_CMD), digitalRead(SD_DAT0));

	SD_MMC.setPins(SD_CLK, SD_CMD, SD_DAT0);
	if (!SD_MMC.begin("/sd", true))
	{
		Serial.println("SD mount FAILED");
	}
	else
	{
		Serial.printf("SD card size: %llu MB\n", SD_MMC.cardSize() / (1024 * 1024));
		writeFile(SD_MMC, "/hwtest.txt", "hello");
		readFile(SD_MMC, "/hwtest.txt");
		Serial.println();
	}
#endif

#ifdef ENABLE_E22
	// RadioLib switches DIO2 with TX by default, and that is what drives TXEN here. Only RXEN needs a pin.
	e22.setRfSwitchPins(E22_RXEN, RADIOLIB_NC);
	radio_begin(e22, "E22", E22_FREQ);
#endif

#ifdef ENABLE_LR2021
	lr2021.irqDioNum = 9; // the interrupt comes out on DIO9, as CAM-Software does it
	radio_begin(lr2021, "LR2021", LR2021_FREQ);
#endif
}

void loop()
{

#ifdef MCU_TEST
	Serial.println("hello world");
#endif

#ifdef I2C_SCAN
	i2c_scan(I2C_SDA, I2C_SCL);
#endif

#ifdef ENABLE_ADS
	light_state = !light_state;

	adcDigitalWrite(ADCAddress{LED_RED}, light_state ? HIGH : LOW);
	adcDigitalWrite(ADCAddress{LED_ORANGE}, light_state ? HIGH : LOW);
	adcDigitalWrite(ADCAddress{LED_GREEN}, light_state ? HIGH : LOW);
	adcDigitalWrite(ADCAddress{LED_BLUE}, light_state ? HIGH : LOW);

	Serial.print("GPIO_0: ");
	Serial.print((adcAnalogRead(ADCAddress{GPIO_0}).value) / 4096.0 * 3.3);
	Serial.print(" V GPIO_1: ");
	Serial.print((adcAnalogRead(ADCAddress{GPIO_1}).value) / 4096.0 * 3.3);
	Serial.print(" V MAX_ALERT: ");
	Serial.println(adcDigitalRead(ADCAddress{MAX_ALERT}).value);
#endif

#ifdef ENABLE_FUEL_GAUGE
	// MAX17048 at 0x36. Registers are two bytes, high byte first.
	uint8_t fg[2];
	if (!i2c_read(0x36, 0x08, fg, 2)) // VERSION, reads 0x001x
	{
		Serial.println("fuel gauge FAILED (is a battery plugged in?)");
	}
	else
	{
		Serial.printf("fuel gauge version: 0x%04X", fg[0] << 8 | fg[1]);
		i2c_read(0x36, 0x02, fg, 2); // VCELL, 78.125 uV per bit
		Serial.printf(" VCELL: %.3f V", (fg[0] << 8 | fg[1]) * 78.125e-6);
		i2c_read(0x36, 0x04, fg, 2); // SOC, 1/256 % per bit
		Serial.printf(" SOC: %.1f %%\n", (fg[0] << 8 | fg[1]) / 256.0);
	}
#endif

#ifdef ENABLE_INA
	Serial.printf("INA745 voltage: %.3f V current: %.1f mA power: %.1f mW\n", INA.read_voltage() / 1000, INA.read_current(), INA.read_power() / 1000);
#endif

#ifdef ENABLE_BUTTONS
	Serial.printf("buttons (0 = pressed) UP: %d DOWN: %d LEFT: %d RIGHT: %d CENTER: %d\n",
				  digitalRead(BUTTON_UP), digitalRead(BUTTON_DOWN), digitalRead(BUTTON_LEFT), digitalRead(BUTTON_RIGHT), digitalRead(BUTTON_CENTER));
#endif

#ifdef ENABLE_LCD
	static const uint16_t colors[] = {ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE};
	static uint8_t color = 0;

	LCD.fillScreen(colors[color++ % 3]);
	LCD.setCursor(0, 0);
	LCD.println("Feather Pro");
#endif

#ifdef ENABLE_BUZZER
	tone(BUZZER, 2700, 200);
#endif

#ifdef ENABLE_E22
	radio_ping(e22, "E22");
#endif

#ifdef ENABLE_LR2021
	radio_ping(lr2021, "LR2021");
#endif

	delay(1000);
}
