/* basic testing script for experiment flight board bringup */

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <FS.h>
#include <SD_MMC.h>

#include "pins.h"
#include "common/emmc_functions.h"
#include "common/i2c_util.h"
#include "common/radio_ping.h"
#include "ads7138-q1.h"

#include <MS5611.h>
#include <SparkFun_MMC5983MA_Arduino_Library.h>
#include <Adafruit_MAX31856.h>

#include <lsm6dsv320x.h> //should we use _reg file instead?
// SPISettings MMCSPISETTINGS = SPISettings(2000000, MSBFIRST, SPI_MODE0);

#define WAIT_FOR_SERIAL

#define MCU_TEST
//  #define I2C_SCAN
#define ENABLE_BAROMETER
// #define ENABLE_IMU
// #define ENABLE_MAGNETOMETER
//  #define ENABLE_ADS
//   #define ENABLE_ENCODER
//   #define ENABLE_THERMOCOUPLES
//   #define ENABLE_GPS
//  #define ENABLE_FLASH

// Attach an antenna first
// #define ENABLE_LR2021

// a new SD NAND is blank and will not mount; true formats it, which erases the chip
#define FLASH_FORMAT false

// LR2021 and both thermocouple chips. The sensors stay on SPI, because the MS5611 and MMC5983MA libraries use it.
SPIClass spi2(HSPI);

#ifdef ENABLE_IMU
// INT1 and INT2 are not connected on this board
LSM6DSV320XClass LSM6DSV(SPI, LSM_CS, -1);
#endif

#ifdef ENABLE_BAROMETER
MS5611 MS(MS5611_CS);
#endif

#ifdef ENABLE_MAGNETOMETER
SFE_MMC5983MA MMC5983;
#endif

#ifdef ENABLE_THERMOCOUPLES
Adafruit_MAX31856 tc1(MAX31856_CS_1, &spi2);
Adafruit_MAX31856 tc2(MAX31856_CS_2, &spi2);
#endif

#ifdef ENABLE_LR2021
#define LR2021_FREQ 915.0 // MHz, the module is the 915 MHz variant
LR2021 lr2021 = new Module(LR2021_CS, LR2021_GPIO9, LR2021_nRST, LR2021_BUSY, spi2);
#endif

#ifdef MCU_TEST
bool light_state = false;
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
	// Serial.setDebugOutput(true);
#endif

	delay(1000);

	SPI.begin(SPI1_SCK, SPI1_MISO, SPI1_MOSI);
	spi2.begin(SPI2_SCK, SPI2_MISO, SPI2_MOSI);

	Wire.begin(I2C_SDA, I2C_SCL);
	Serial.println("Initialized SPI");

	pinMode(LSM_CS, OUTPUT);
	pinMode(MAG_CS, OUTPUT);
	pinMode(MS5611_CS, OUTPUT);
	pinMode(LR2021_CS, OUTPUT);
	pinMode(MAX31856_CS_1, OUTPUT);
	pinMode(MAX31856_CS_2, OUTPUT);
	pinMode(LED_RED, OUTPUT);
	pinMode(LED_ORANGE, OUTPUT);
	pinMode(LED_BLUE, OUTPUT);

	digitalWrite(MS5611_CS, HIGH);
	digitalWrite(LSM_CS, HIGH);
	digitalWrite(MAG_CS, HIGH);
	digitalWrite(LR2021_CS, HIGH);
	digitalWrite(MAX31856_CS_1, HIGH);
	digitalWrite(MAX31856_CS_2, HIGH);

#ifdef ENABLE_FLASH
	SD_MMC.setPins(FLASH_CLK, FLASH_CMD, FLASH_DAT0, FLASH_DAT1, FLASH_DAT2, FLASH_DAT3);
	if (!SD_MMC.begin("/sd", false, FLASH_FORMAT))
	{
		Serial.println("Flash mount FAILED. A blank chip will not mount, see FLASH_FORMAT.");
	}
	else
	{
		Serial.printf("Flash mounted, %llu MB\n", SD_MMC.cardSize() / (1024 * 1024));
		writeFile(SD_MMC, "/hwtest.txt", "hello");
		readFile(SD_MMC, "/hwtest.txt");
		Serial.println();
	}
#endif

#ifdef ENABLE_LR2021
	lr2021.irqDioNum = 9; // the interrupt comes out on DIO9, as CAM-Software does it
	radio_begin(lr2021, "LR2021", LR2021_FREQ);
#endif

#ifdef ENABLE_BAROMETER
	MS.init();
	Serial.println("barometer init successfully");
#endif

#ifdef ENABLE_IMU

	uint8_t whoami;
	LSM6DSV.device_id_get(&whoami);
	if (whoami != LSM6DSV320X_ID)
	{
		Serial.println("IMU Error. Cannot get the ID.");
	}

	else
	{
		Serial.println("IMU ID get.");
	}

	LSM6DSV.sw_por();

	// the second parameter used to be normal instead of high-performance
	LSM6DSV.xl_setup(LSM6DSV320X_ODR_AT_7Hz5, LSM6DSV320X_XL_HIGH_PERFORMANCE_MD);
	LSM6DSV.gy_setup(LSM6DSV320X_ODR_AT_15Hz, LSM6DSV320X_GY_HIGH_PERFORMANCE_MD);
	LSM6DSV.hg_xl_data_rate_set(LSM6DSV320X_HG_XL_ODR_AT_960Hz, 1); // xl_setup only handles lowg, this should also set the enable register

	LSM6DSV.hg_xl_full_scale_set(LSM6DSV320X_64g); // highg scale set
	LSM6DSV.xl_full_scale_set(LSM6DSV320X_8g);	   // lowg scale set
	LSM6DSV.gy_full_scale_set(LSM6DSV320X_2000dps);

	LSM6DSV.sflp_enable_set(1);

	// Filter initialization (I really have no idea)
	LSM6DSV.filt_settling_mask_set(false, false, false);

	// Low-pass filters:
	LSM6DSV.filt_gy_lp1_set(PROPERTY_DISABLE);
	// lsm6dsv320x_filt_gy_lp1_bandwidth_set(&dev_ctx, lsm6dsv320x_GY_ULTRA_LIGHT);
	LSM6DSV.filt_xl_lp2_set(PROPERTY_DISABLE);
	// lsm6dsv320x_filt_xl_lp2_bandwidth_set(&dev_ctx, lsm6dsv320x_XL_STRONG);

#endif

#ifdef ENABLE_MAGNETOMETER
	// // if (!LIS3MDL.begin_SPI(LIS3MDL_CS)){
	// // 	Serial.println("could not init magnetometer");
	// // 	while(1);
	// // }
	// // LIS3MDL.setOperationMode(LIS3MDL_CONTINUOUSMODE);
	// // LIS3MDL.setDataRate(LIS3MDL_DATARATE_5_HZ);
	// // LIS3MDL.setRange(LIS3MDL_RANGE_4_GAUSS);
	// // Serial.println("magnetometer init successfully");

	while (MMC5983.begin(MAG_CS) == false)
	{
		Serial.println("Mag init failed");
		delay(200);
		MMC5983.softReset();
		delay(200);
	}
	// uint8_t rd = 0;
	// while (true) {

	// 	SPI.beginTransaction(MMCSPISETTINGS);
	// 	digitalWrite(MAG_CS, LOW);
	// 	SPI.transfer((0x80 | PROD_ID_REG)); // set msb for rd
	// 	rd = SPI.transfer(0);
	// 	digitalWrite(MAG_CS, HIGH);
	// 	SPI.endTransaction();

	// 	if(rd == 48) {
	// 		return;
	// 	}
	// 	delay(100);
	// }

	// }

	// sanity check
	int t = MMC5983.getTemperature();
	Serial.print("Reported die temp: ");
	Serial.print(t);
	Serial.println("C");

	// MMC5983.performSetOperation();
	// MMC5983.enableXChannel();
	// // MMC5983.enableYZChannels();
	// MMC5983.disableInterrupt();
	// MMC5983.disableContinuousMode();

#endif

#ifdef ENABLE_ADS
	if (!ADS7138Init())
	{
		Serial.println("could not init ads");
	}
	else
	{
		Serial.println("ads init successfully");
	}
#endif

#ifdef ENABLE_THERMOCOUPLES
	// begin() returns true even with no chip there, so the type is written and read back to see that the chip answers
	tc1.begin();
	tc1.setThermocoupleType(MAX31856_TCTYPE_K);
	Serial.printf("Thermocouple 1: %s\n", tc1.getThermocoupleType() == MAX31856_TCTYPE_K ? "ok" : "FAILED");
	tc2.begin();
	tc2.setThermocoupleType(MAX31856_TCTYPE_K);
	Serial.printf("Thermocouple 2: %s\n", tc2.getThermocoupleType() == MAX31856_TCTYPE_K ? "ok" : "FAILED");
#endif

#ifdef ENABLE_GPS
	// the boot banner that follows a reset shows that the reset line works
	pinMode(N_GNSS_RESET, OUTPUT);
	digitalWrite(N_GNSS_RESET, LOW);
	delay(100);
	pinMode(N_GNSS_RESET, INPUT); // released rather than driven high, the line has its own pull-ups

	Serial1.setRxBufferSize(8192); // the loop is slow, the default buffer would drop sentences
	Serial1.begin(38400, SERIAL_8N1, B_UART_RX, B_UART_TX);
#endif
}

void loop()
{

#ifdef MCU_TEST
	Serial.println("hello world");

	light_state = !light_state;

	digitalWrite(LED_RED, light_state ? HIGH : LOW);
	digitalWrite(LED_ORANGE, light_state ? HIGH : LOW);
	digitalWrite(LED_BLUE, light_state ? HIGH : LOW);

#endif

#ifdef I2C_SCAN
	// expect 0x14 (ADS7138) and 0x36 (AS5600)
	i2c_scan(I2C_SDA, I2C_SCL);
#endif

#ifdef ENABLE_BAROMETER
	MS.read(12);
	float pressure = static_cast<float>(MS.getPressure() * 0.01 + 26.03);
	float temperature = static_cast<float>(MS.getTemperature() * 0.01);
	float altitude = static_cast<float>(-log(pressure * 0.000987) * (temperature + 273.15) * 29.254);
	Serial.print("Pressure: ");
	Serial.print(pressure);
	Serial.print(" Temp: ");
	Serial.print(temperature);
	Serial.print(" Altitude: ");
	Serial.println(altitude);
#endif

#ifdef ENABLE_IMU

	int16_t raw_accel[3];
	int16_t raw_accel_hg[3];
	int16_t raw_ar[3];

	lsm6dsv320x_status_reg_t status = LSM6DSV.get_status();

	uint16_t val[4]; // make this uint16 array

	if (status.gda)
	{
		LSM6DSV.acceleration_raw_get(raw_accel);
		Serial.printf("LowG Acceleration\nX: %f\nY: %F\nZ: %f\n", LSM6DSV.from_fs8_to_mg(raw_accel[0]) / 1000, LSM6DSV.from_fs8_to_mg(raw_accel[1]) / 1000, LSM6DSV.from_fs8_to_mg(raw_accel[2]) / 1000);
	}

	if (status.xlhgda)
	{
		LSM6DSV.hg_acceleration_raw_get(raw_accel_hg);
		Serial.printf("HighG Acceleration\nX: %f\nY: %F\nZ: %f\n", LSM6DSV.from_fs64_to_mg(raw_accel_hg[0]) / 1000, LSM6DSV.from_fs64_to_mg(raw_accel_hg[1]) / 1000, LSM6DSV.from_fs64_to_mg(raw_accel_hg[2]) / 1000);
	}

	if (status.gda)
	{
		LSM6DSV.angular_rate_raw_get(raw_ar);
		Serial.printf("Angular Rate\nX: %f\nY: %F\nZ: %f\n", LSM6DSV.from_fs2000_to_mdps(raw_ar[0]) / 1000, LSM6DSV.from_fs2000_to_mdps(raw_ar[1]) / 1000, LSM6DSV.from_fs2000_to_mdps(raw_ar[2]) / 1000);
	}

	uint16_t value[4];

	float quat[4];
	float gbias[3];
	float gravity[3];

	LSM6DSV.lsm6dsv320x_sflp_quaternion_raw_get(value); // 4 elements

	quat[0] = LSM6DSV.sflp_quaternion_raw_to_float(value[0]); // Will have to find a half to single precision conversion function somewhere
	quat[1] = LSM6DSV.sflp_quaternion_raw_to_float(value[1]);
	quat[2] = LSM6DSV.sflp_quaternion_raw_to_float(value[2]);
	quat[3] = LSM6DSV.sflp_quaternion_raw_to_float(value[3]);

	//(Feature) UPDATE TO USE FIFO -> If the readings are currently okay, this wont be a priority. Circular Buffer FIFO will be a feature
	LSM6DSV.sflp_gbias_raw_get((int16_t *)&value); // 3 elements

	gbias[0] = LSM6DSV.sflp_gbias_raw_to_mdps(value[0]) / 1000.0;
	gbias[1] = LSM6DSV.sflp_gbias_raw_to_mdps(value[1]) / 1000.0;
	gbias[2] = LSM6DSV.sflp_gbias_raw_to_mdps(value[2]) / 1000.0;

	// UPDATE TO USE FIFO -> If the readings are currently okay, Circular Buffer FIFO will be a feature
	LSM6DSV.sflp_gravity_raw_get((int16_t *)&value); // 3 elements

	gravity[0] = LSM6DSV.sflp_gravity_raw_to_mg(value[0]) / 1000.0;
	gravity[1] = LSM6DSV.sflp_gravity_raw_to_mg(value[1]) / 1000.0;
	gravity[2] = LSM6DSV.sflp_gravity_raw_to_mg(value[2]) / 1000.0;

	Serial.printf("\nSFLP Quaternion:\nx: %f\ny: %f\nz: %f\nfourth-axis: %f", quat[0], quat[1], quat[2], quat[3]);

	Serial.printf("\nSFLP Gravity vector:\nx: %f\ny: %f\nz: %f", gravity[0], gravity[1], gravity[2]);

	Serial.printf("\nSFLP Gyroscope Bias:\nx: %f\ny: %f\nz: %f\n ", gbias[0], gbias[1], gbias[2]);

	sleep(1);
#endif

#ifdef ENABLE_MAGNETOMETER
	uint32_t cx, cy, cz;
	double X, Y, Z;

	MMC5983.getMeasurementXYZ(&cx, &cy, &cz);

	Serial.print("Mag measurement: ");

	double sf = (double)(1 << 17);
	X = ((double)cx - sf) / sf;
	Y = ((double)cy - sf) / sf;
	Z = ((double)cz - sf) / sf;
	Serial.print(X);
	Serial.print(" ");
	Serial.print(Y);
	Serial.print(" ");
	Serial.println(Z);

#endif

#ifdef ENABLE_ADS
	Serial.print("VBAT: ");
	Serial.println((adcAnalogRead(ADCAddress{VBAT_SENSE}).value) / 4096.0 * 2.00 * 3.3);
	Serial.print("5V: ");
	Serial.println((adcAnalogRead(ADCAddress{SENSE_5V}).value) / 4096.0 * 2.00 * 3.3);
	Serial.print("3V3: ");
	Serial.println((adcAnalogRead(ADCAddress{SENSE_3V3}).value) / 4096.0 * 2.00 * 3.3);
	Serial.print("PRESSURE: ");
	Serial.println((adcAnalogRead(ADCAddress{PRESSURE_SENSE}).value) / 4096.0 * 1.47 * 3.3);
#endif

#ifdef ENABLE_ENCODER
	uint8_t as5600_status, as5600_angle[2], as5600_agc;
	if (i2c_read(0x36, 0x0B, &as5600_status, 1) && i2c_read(0x36, 0x0C, as5600_angle, 2) && i2c_read(0x36, 0x1A, &as5600_agc, 1))
	{
		Serial.printf("AS5600 angle: %.1f deg, magnet %s%s%s, AGC %d\n",
					  (((as5600_angle[0] & 0x0F) << 8) | as5600_angle[1]) * 360.0 / 4096,
					  as5600_status & 0x20 ? "detected" : "not detected",
					  as5600_status & 0x10 ? " (too weak)" : "",
					  as5600_status & 0x08 ? " (too strong)" : "",
					  as5600_agc);
	}
	else
	{
		Serial.println("AS5600 FAILED (no answer at 0x36)");
	}
#endif

#ifdef ENABLE_THERMOCOUPLES
	// fault 0x01 (open circuit) is normal with nothing wired to J10.
	// The thermocouple read runs a conversion, which also refreshes the cold junction and fault readings.
	float tc1_temp = tc1.readThermocoupleTemperature();
	Serial.printf("Thermocouple 1: %.2f C, cold junction %.2f C, fault 0x%02X\n", tc1_temp, tc1.readCJTemperature(), tc1.readFault());
	float tc2_temp = tc2.readThermocoupleTemperature();
	Serial.printf("Thermocouple 2: %.2f C, cold junction %.2f C, fault 0x%02X\n", tc2_temp, tc2.readCJTemperature(), tc2.readFault());
#endif

#ifdef ENABLE_GPS
	while (Serial1.available())
	{
		Serial.write(Serial1.read());
	}
#endif

#ifdef ENABLE_LR2021
	radio_ping(lr2021, "LR2021");
#endif

	delay(1000);
}
