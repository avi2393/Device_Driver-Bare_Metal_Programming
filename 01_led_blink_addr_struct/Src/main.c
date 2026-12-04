#include <stdio.h>
#include <stdint.h>

#define RCC_BaseAdd 			0x40023800UL

#define RCC_AHB1ENR     		(*(volatile uint32_t*)(RCC_BaseAdd + 0x30))

#define GPIOD_BaseAdd			0x40020C00UL

#define GPIODEN					(1<<3)

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12



#define __IO	volatile


typedef struct {
	volatile uint32_t DUMMY[12];
	volatile uint32_t AHB1ENR;
}RCC_TypeDef;



typedef struct {
	volatile uint32_t MODER;
	volatile uint32_t DUMMY[4];
	volatile uint32_t ODR;
}GPIO_TypeDef;


#define RCC				((RCC_TypeDef*)RCC_BaseAdd)
#define GPIOD			((GPIO_TypeDef*)GPIOD_BaseAdd)



int main(void){

//	RCC_AHB1ENR |=GPIOAEN | GPIODEN;
	RCC->AHB1ENR|=GPIODEN;


//	GPIOA_MODER &=~(3<<0);
	GPIOD->MODER&=~(3<<24);
	GPIOD->MODER|= (1<<24);



	while(1){
		GPIOD->ODR^= LED_PIN;
//		GPIOD_ODR ^= LED_PIN;
		for(int i=0;i<1000000;i++);
	}

}



