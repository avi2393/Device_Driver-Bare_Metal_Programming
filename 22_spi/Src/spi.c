
#include"spi.h"

#define SPI1EN  (1U<<12)
#define GPIOAEN	(1U<<0)

//PA5 CLK
//PA6 MISO
//PA7 MOSI
//PA9 Slave select

void spi_gpio_init(void){

	RCC->AHB1ENR |= GPIOAEN;

	/*Set PA5,PA6,PA7 mode to alternate function*/

	/*PA5*/
	GPIOA->MODER &=~(1U<<10);
	GPIOA->MODER |= (1U<<11);

	/*PA6*/
	GPIOA->MODER &=~(1U<<12);
	GPIOA->MODER |= (1U<<13);

	/*PA7*/
	GPIOA->MODER &=~(1U<<14);
	GPIOA->MODER |= (1U<<15);

	/*PA9*/
	GPIOA->MODER |= (1U<<18);
	GPIOA->MODER &=~(1U<<19);

	/*Set PA5,PA6,PA7 alternate function type to SPI*/

	/*PA5*/
	GPIOA->AFR[0] |= (1U<<20);
	GPIOA->AFR[0] &=~(1U<<21);
	GPIOA->AFR[0] |= (1U<<22);
	GPIOA->AFR[0] &=~(1U<<23);

	/*PA6*/
	GPIOA->AFR[0] |= (1U<<24);
	GPIOA->AFR[0] &=~(1U<<25);
	GPIOA->AFR[0] |= (1U<<26);
	GPIOA->AFR[0] &=~(1U<<27);

	/*PA7*/
	GPIOA->AFR[0] |= (1U<<28);
	GPIOA->AFR[0] &=~(1U<<29);
	GPIOA->AFR[0] |= (1U<<30);
	GPIOA->AFR[0] &=~(1U<<31);

}

void SPI1_Config(void){

	/*Enable Clock Access to spi module */
	RCC->APB2ENR |= SPI1EN;

	/*Set clock to fpclk/4*/
	SPI1->CR1|= (1U<<3);
	SPI1->CR1&=~(1U<<4);
	SPI1->CR1&=~(1U<<5);

	/*Set CPOL to 1 & CPHA to 1*/
	SPI1->CR1|= (1U<<0);
	SPI1->CR1|= (1U<<1);

	/*Enable Full Duplex mode*/
	SPI1->CR1&=~(1U<<10);


}

