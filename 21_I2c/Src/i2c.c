#include<stm32f4xx.h>


#define GPIOBEN		 (1U<<1)
#define I2C1EN		 (1U<<21)

#define I2C_100KHZ				80
#define SD_MODE_MAX_RISE_TIME	17
#define CR1_PE		(1U<<0)

#define SR2_BUSY 	(1U<<1)
#define CR1_START	(1U<<8)
#define SR1_SB		(1U<<0)
#define SR1_ADDR	(1U<<1)
#define SR1_TXE		(1U<<7)
#define CR1_ACK		(1U<<10)
#define CR1_STOP	(1U<<9)
#define SR1_RXNE	(1U<<6)
#define SR1_BTF		(1U<<2)

/*PB8-----SCl
  PB9-----SDA
 */

void I2C1_init(void){
	/*Enable Clock access for GPIOB*/
	RCC->AHB1ENR |=GPIOBEN;

	/*set PB8 & PB9 mode to alternate fun*/
	GPIOB->MODER &=~(1U<<16);
	GPIOB->MODER |= (1U<<17);

	GPIOB->MODER &=~(1U<<18);
	GPIOB->MODER |= (1U<<19);

	/*Set PB8 & PB9 alternate function type to i2c (AF4)*/
	GPIOB->AFR[1] &=~(1U<<0);
	GPIOB->AFR[1] &=~(1U<<1);
	GPIOB->AFR[1] |= (1U<<2);
	GPIOB->AFR[1] &=~(1U<<3);

	GPIOB->AFR[1] &=~(1U<<4);
	GPIOB->AFR[1] &=~(1U<<5);
	GPIOB->AFR[1] |= (1U<<6);
	GPIOB->AFR[1] &=~(1U<<7);

	/*set PB8 & PB9 output type to open drain*/
	GPIOB->OTYPER |=(1U<<8);
	GPIOB->OTYPER |=(1U<<9);

	/*Enable Pullup for PB8 & PB9*/
	GPIOB->PUPDR |= (1U<<16);
	GPIOB->PUPDR &=~(1U<<17);

	GPIOB->PUPDR |= (1U<<18);
	GPIOB->PUPDR &=~(1U<<19);

	/*Enable Clock access to I2C1*/
	RCC->APB1ENR|=I2C1EN;

	/*Enter reset mode*/
	I2C1->CR1 |= (1U<<15);

	/*Enter out of reset mode*/
	I2C1->CR1 &=~(1U<<15);

	/*Enable peripheral clock frequency*/
	I2C1->CR2 |=(1U<<4); //16Mhz

	/*Enable Time mode*/
	I2C1->TRISE=SD_MODE_MAX_RISE_TIME;

	/*Enable I2C Module*/
	I2C1->CR1 |=CR1_PE;

}

void I2C1_byteRead(char saddr, char maddr, char *data){

	volatile int tmp;

	/*wait until bus is not busy*/
	while(I2C1->SR2 & (SR2_BUSY)){}

	/*generate start cond*/
	I2C1->CR1 |=CR1_START;

	/*wait start flag*/
	while(!(I2C1->SR1 & (SR1_SB))){}

	/*Transmit Slave add + write*/
	I2C1->DR = saddr << 1;

	/*wait until add is set*/
	while(!(I2C1->SR1 & (SR1_ADDR))){}

	/*clear add flag*/
	tmp=I2C1->SR2;

	/*send memory add*/
	I2C1->DR = maddr;

	/*wait until transmitter empty*/
	while(!(I2C1->SR1 & (SR1_TXE))){}

	/*generate restart*/
	I2C1->CR1 |=CR1_START;

	/*wait until start flag is set*/
	while(!(I2C1->SR1 & (SR1_SB))){}

	/*Transmit slave addr + read*/
	I2C1->DR =saddr<<1|1;

	/*wait until addr flag is set*/
	while(!(I2C1->SR1 & (SR1_ADDR))){}

	/*Disable ACK */
	I2C1->CR1 &= ~CR1_ACK;

	/*Clear add flag*/
	tmp= I2C1->SR2;

	/*Generate stop after data receive*/
	I2C1->CR1 |=CR1_STOP;

	/*wait until RXNE flag is set*/
	while(!(I2C1->SR1 & (SR1_RXNE))){}

	/*read data from DR*/
	*data++ =I2C1->DR;

}

void I2c1_burstRead(char saddr, char maddr, int n, char *data){

	volatile int tmp;

	/*wait until bus is not busy*/
	while(I2C1->SR2 & (SR2_BUSY)){}

	/*generate start cond*/
	I2C1->CR1 |=CR1_START;

	/*wait start flag*/
	while(!(I2C1->SR1 & (SR1_SB))){}

	/*Transmit Slave add + write*/
	I2C1->DR = saddr << 1;

	/*wait until add is set*/
	while(!(I2C1->SR1 & (SR1_ADDR))){}

	/*clear add flag*/
	tmp=I2C1->SR2;

	/*wait until transmitter empty*/
	while(!(I2C1->SR1 & (SR1_TXE))){}

	/*send memory add*/
	I2C1->DR = maddr;

	/*wait until transmitter empty*/
	while(!(I2C1->SR1 & (SR1_TXE))){}

	/*generate restart*/
	I2C1->CR1 |=CR1_START;

	/*wait until start flag is set*/
	while(!(I2C1->SR1 & (SR1_SB))){}

	/*Transmit slave addr + read*/
	I2C1->DR =saddr<<1|1;

	/*wait until addr flag is set*/
	while(!(I2C1->SR1 & (SR1_ADDR))){}

	/*Clear add flag*/
	tmp= I2C1->SR2;

	/*Enable ACK */
	I2C1->CR1 = CR1_ACK;

	while(n>0U){

		/*if one byte*/
		if(n==1U){
			/*Disable ACK */
			I2C1->CR1 &= ~CR1_ACK;

			/*Generate stop*/
			I2C1->CR1 |=CR1_STOP;

			/*wait for RXNE flag is set*/
			while(!(I2C1->SR1 & (SR1_RXNE))){}

			/*read data from DR*/
			*data++ =I2C1->DR;
			break;
		}
		else{
			/*wait for RXNE flag is set*/
			while(!(I2C1->SR1 & (SR1_RXNE))){}

			/*read data from DR*/
			(*data++) =I2C1->DR;

			n--;

		}
	}
}

void I2C1_burstWrite(char saddr, char maddr, int n, char *data){

	volatile int tmp;

	/*wait until bus is not busy*/
	while(I2C1->SR2 & (SR2_BUSY)){}

	/*generate start cond*/
	I2C1->CR1 |=CR1_START;

	/*wait until start flag is set*/
	while(!(I2C1->SR1 & (SR1_SB))){}

	/*Transmit Slave add + write*/
	I2C1->DR = saddr << 1;

	/*wait until addr flag is set*/
	while(!(I2C1->SR1 & (SR1_ADDR))){}

	/*Clear add flag*/
	tmp= I2C1->SR2;

	/*wait until transmitter empty*/
	while(!(I2C1->SR1 & (SR1_TXE))){}

	/*send memory add*/
	I2C1->DR = maddr;

	for(int i=0;i<n;i++){
		/*wait until data register is empty*/
		while(!(I2C1->SR1 & (SR1_TXE))){}

		/*transmit memory add*/
		I2C1->DR= *data++;

		/*Transmit memory add*/
		I2C1->DR = *data++;
	}

	/*wait until transmitter finished*/
	while(!(I2C1->SR1 & (SR1_BTF))){}

	/*generate stop*/
	I2C1->CR1 |= CR1_STOP;

}

