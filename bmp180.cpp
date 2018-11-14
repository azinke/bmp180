/**
 *	@author: AMOUSSOU Z. Kenneth
 *	@date: 12-11-2018
 *	@version: 1.0
 *
 *	@external-library:
 *		Wire: I2C communication library
 * */
#include "bmp180.h"

/**
 *	@constructor: BMP180
 */
BMP180::BMP180(){
	// TODO: Check out what could be done during instantiation
	Wire.begin();
}

/**	
 *	@function: _read
 *	@summary: read a single byte from Two Wire Interface (TWI)
 *	@parameters:
 *		addr: sensor's I2C address
 *	@return:
 *		uint8_t: byte read from the sensor
 */
uint8_t BMP180::_read(uint8_t addr){
	Wire.beginTransmission(ADDR);		// use the 7-bits address
	Wire.write(addr);
	Wire.endTransmission(false);
	Wire.requestFrom(ADDR, 1, true);
	return Wire.read();
}

/**	
 *	@function: _write
 *	@summary: write a single byte on the Two Wire Interface (TWI)
 *	@parameters:
 *		addr: sensor's I2C address
 *		data: data (byte) to write
 *	@return: none
 */
void BMP180::_write(uint8_t addr, uint8_t data){
	Wire.beginTransmission(ADDR);
	Wire.write(addr);
	Wire.write(data);
	Wire.endTransmission(true);
}

/**
 *	@function: begin
 *	@summary: initialization of the sensor
 *	@parameters: none
 *	@return: none
 */
void BMP180::begin(){
	_readParameters();		// read calibration data
}

/**
 *	@function: _readParameters
 *	@summary: read calibration data from the sensor's eeprom
 *	@parameters: none
 *	@return: none
 */
void BMP180::_readParameters(){
	_param.ac1 = _read(AC1) << 8 + _read(AC1 + 1);
	_param.ac2 = _read(AC2) << 8 + _read(AC2 + 1);
	_param.ac3 = _read(AC3) << 8 + _read(AC3 + 1);
	_param.ac4 = _read(AC4) << 8 + _read(AC4 + 1);
	_param.ac5 = _read(AC5) << 8 + _read(AC5 + 1);
	_param.ac6 = _read(AC6) << 8 + _read(AC6 + 1);
	_param.b1 = _read(B1) << 8 + _read(B1 + 1);
	_param.b2 = _read(B2) << 8 + _read(B2 + 1);
	_param.mb = _read(MB) << 8 + _read(MB + 1);
	_param.mc = _read(MC) << 8 + _read(MC + 1);
	_param.md = _read(MD) << 8 + _read(MD + 1);
	return;
}

/**
 *	@function: isConnected
 *	@summary: check the wiring error of the sensor
 *	@parameters: none
 *	@return:
 *		bool: true when well wired
 */
bool BMP180::isConnected(){
	if(_read(ID) == WHOAMI) return true;
	else return false;
}


/**
 *	@function: reset
 *	@summary: software reset of the sensor
 *	@parameters: none
 *	@return:
 *		bool: true when reset performed with success
 */
bool BMP180::reset(){
	_write(SOFT_RESET, 0xB6);
	return true;
}


/**
 *	@function: getParameters
 *	@summary: get out the calibration
 *	@parameters: none
 *	@return:
 *		PARAMETERS: calibration data
 */
PARAMETERS BMP180::getParameters(){
	return _param;
}


/**
 *	@function: getTemp
 *	@summary: read and compute the temperature data
 *	@parameters: none
 *	@return:
 *		float: computed temperature
 */
float BMP180::getTemp(){
	// TODO: write the core of the temperature computation
	return 0;
}

/**
 *	@function: getPressure
 *	@summary: read and compute the pressure
 *	@parameters: none
 *	@return:
 *		float: computed pressure
 */
float BMP180::getPressure(){
	// TODO: write the core of the pressure computation
	return 0;
}


/**
 *	@function: getAltitude
 *	@summary: read and compute the altitude out of the pressure
 *	@parameters: none
 *	@return:
 *		float: computed temperature
 */
float BMP180::getAltitude(){
	// TODO: write the core to compute the altitude out of the 
	// pressure
	return 0;
}


/**
 *	@function: configure
 *	@summary: sensor configuration
 *			- set sensor's pressure oversampling config
 *	@parameters:
 *		oss: oversamping parameter (for pressure)
 *	@return:
 *		bool: true when configuration done with success
 */
bool BMP180::configure(uint8_t oss){
	// TODO: write the core of the configuration method
}
