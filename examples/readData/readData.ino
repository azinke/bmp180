#include <bmp180.h>

BMP180 bmp;

void setup(){
	Serial.begin(9600);
	Serial.println("BMP180 - Digital pressure sensor");
	bmp.begin();
	while(!bmp.isConnected()){
		Serial.println("sensor not found !");
	}
}

void loop(){

}
