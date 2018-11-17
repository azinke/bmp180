/**
 *	@author: AMOUSSOU Z. Kenneth
 *	@date: 12-11-2018
 *	@version: 1.0
 *
 *	@external-library:
 *		Wire: I2C communication library
 **/
#ifndef H_BMP180
#define H_BMP180

#include <Wire.h>

#if ARDUINO < 100
#include <WProgram.h>
#else
#include <Arduino.h>
#endif

# define DEBUG
#define WHOAMI 0x55

/* Multiple is faster than divide */
#define BMP180_1_16     ((float) 0.0625)
#define BMP180_1_256    ((float) 0.00390625)
#define BMP180_1_2048   ((float) 0.00048828125)
#define BMP180_1_4096   ((float) 0.000244140625)
#define BMP180_1_8192   ((float) 0.0001220703125)
#define BMP180_1_32768  ((float) 0.000030517578125)
#define BMP180_1_65536  ((float) 0.0000152587890625)
#define BMP180_1_101325 ((float) 0.00000986923266726)

// device 7-bit address
#define ADDR 0x77

// eeprom starting address
// only MSB address are defined
#define AC1 0xAA
#define AC2 0xAC
#define AC3 0xAE
#define AC4 0xB0
#define AC5 0xB2
#define AC6 0xB4
#define B1 0xB6
#define B2 0xB8
#define MB 0xBA
#define MC 0xBC
#define MD 0xBE

// Device registers address
#define ID 0xD0
#define CTRL_MEAS 0xF4
#define SOFT_RESET 0xE0
#define OUT_MSB 0xF6
#define OUT_LSB 0xF7
#define OUT_XLSB 0xF8

// Calibration parameters
typedef struct {
	short ac1;
	short ac2;
	short ac3;
	unsigned short ac4;
	unsigned short ac5;
	unsigned short ac6;
	short b1;
	short b2;
	long b3;
	unsigned long b4;
	long b5;
	long b6;
	unsigned long b7;
	long x1;
	long x2;
	long x3;
	short mb;
	short mc;
	short md;
} PARAMETERS;

class BMP180{
	public:
		BMP180();
		void begin();			// read calibration data out of the module's eeprom
		float getTemp();			// read temperature
		float getPressure();		// read pressure in hPa
		float getAltitude();	// get out altitude from the sensor
		PARAMETERS getParameters();
		bool reset();			// perform a software reset
		
		void setReferencePressure(float pressure);		// set pressure reference for altitude computation
		float getReferencePressure();		//get out the reference pressure
		float readTemp(uint8_t unit);		// read temperature from memory
		float readPressure(uint8_t uint);	// read pressure from memory

		uint16_t getRawTemp();		// get out raw temperature data
		uint32_t getRawPressure();	// get out raw pressure data

		
		// configure oversampling ratio of the pressure measurement
		bool configure(uint8_t oss);
		bool isBusy();			// check if the sensor is performing a conversion
		bool isConnected();		// check if the sensor is well wired

	private:
		uint8_t _buffer;		// the definition of this reserve some space in memory for the buffer
		long _temp;			// temperature
		long _pressure;		// pressure
		float _ref_pressure;	// reference pressure
		short _oss;			// pressure oversampling parameter
		PARAMETERS _param;		// calibration paramters of the sensor

		/* private methods */
		uint8_t _read(uint8_t addr);					// read a byte from the sensor
		void _readBytes(uint8_t addr, uint8_t *buffer, uint8_t size);
		void _write(uint8_t addr, uint8_t data);		// write a byte on the sensor

		void _readParameters();	// read calibration's parameters from the sensor's eeprom
		
};

#endif
