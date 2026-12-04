#include "adxl345.h"


char data;
uint8_t data_rec[6];

void adxl_read_address(uint8_t reg){

	I2C1_byteRead( DEVICE_ADDR, reg, &data);

}

void adxl_write(uint8_t reg, char value){

	char data[1];
	data[0]= value;

	I2C1_burstWrite(DEVICE_ADDR, reg,1, data);

}

void adxl_read_values(uint8_t reg){

	I2C1_burstWrite(DEVICE_ADDR, reg,6, (char*)data_rec);

}

void adxl_init(void){
	/*read device id this is return 0xe5*/
	adxl_read_address(DEVICE_ADDR);

	/*set data format range +-4g*/
	adxl_write(DATA_FORMAT_R,FOUR_G);

	/*reset all bit*/
	adxl_write(POWER_CTL_R,RESET);

    /*set power ctl measure bit*/
	adxl_write(POWER_CTL_R, SET_MEASURE_R);


}
