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

// # define DEBUG
#define WHOAMI 0x55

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
	uint16_t ac1;
	uint16_t ac2;
	uint16_t ac3;
	uint16_t ac4;
	uint16_t ac5;
	uint16_t ac6;
	uint16_t b1;
	uint16_t b2;
	uint16_t b3;
	uint16_t b4;
	uint16_t b5;
	uint16_t b6;
	uint16_t b7;
	uint16_t x1;
	uint16_t x2;
	uint16_t x3;
	uint16_t mb;
	uint16_t mc;
	uint16_t md;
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

		
		// configure oversampling ratio of the pressure measurement
		bool configure(uint8_t oss);
		bool isBusy();			// check if the sensor is performing a conversion
		bool isConnected();		// check if the sensor is well wired

	private:
		uint8_t _buffer;		// the definition of this reserve some space in memory for the bufferi
		float _temp;			// temperature
		float _pressure;		// pressure
		float _ref_pressure;	// reference pressure
		uint8_t _oss;			// pressure oversampling parameter
		PARAMETERS _param;		// calibration paramters of the sensor

		/* private methods */
		uint8_t _read(uint8_t addr);					// read a byte from the sensor
		void _readBytes(uint8_t addr, uint8_t *buffer, uint8_t size);
		void _write(uint8_t addr, uint8_t data);		// write a byte on the sensor

		void _readParameters();	// read calibration's parameters from the sensor's eeprom
		
};

#endif
