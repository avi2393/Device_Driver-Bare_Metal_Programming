#include <stdio.h>
#include <stdint.h>

#define RCC_BaseAdd 			0x40023800UL

#define RCC_AHB1ENR     		(*(volatile uint32_t*)(RCC_BaseAdd + 0x30))
#define RCC_APB1ENR   			(*(volatile uint32_t*)(RCC_BaseAdd + 0x40))

#define GPIOA_BaseAdd			0x40020000UL
#define GPIOD_BaseAdd			0x40020C00UL

#define GPIOA_MODER				(*(volatile uint32_t*)(GPIOA_BaseAdd + 0x00))
#define GPIOA_IDR				(*(volatile uint32_t*)(GPIOA_BaseAdd + 0x10))

#define GPIOD_MODER				(*(volatile uint32_t*)(GPIOD_BaseAdd + 0x00))
#define GPIOD_ODR				(*(volatile uint32_t*)(GPIOD_BaseAdd + 0x14))

#define TIM2_Base				0x40000000UL

#define TIM2_CR1      			(*(volatile uint32_t *)(TIM2_Base + 0x00))
#define TIM2_SR         		(*(volatile uint32_t *)(TIM2_Base + 0x10))
#define TIM2_CNT        		(*(volatile uint32_t *)(TIM2_Base + 0x24))
#define TIM2_PSC        		(*(volatile uint32_t *)(TIM2_Base + 0x28))
#define TIM2_ARR        		(*(volatile uint32_t *)(TIM2_Base + 0x2C))
#define TIM2_EGR 				(*(volatile uint32_t *)(TIM2_Base + 0x14))

#define GPIOAEN					(1<<0)
#define GPIODEN					(1<<3)

#define PIN_D_12				(1<<12)
#define LED_PIN					PIN_D_12

#define PIN_A_0					(1<<0)
#define USER_BUTTON				PIN_A_0



void TIM2_Init(void);
void delay(uint32_t ms);

int main(void){

	RCC_AHB1ENR |=GPIOAEN | GPIODEN;

	GPIOA_MODER &=~(3<<0);
//	GPIOA_MODER |=(1<<0);

	GPIOD_MODER &=~(3<<24);
	GPIOD_MODER |=(1<<24);

	TIM2_Init();

	while(1){
		if (GPIOA_IDR & USER_BUTTON){
			GPIOD_ODR ^= LED_PIN;
			delay(1000);
		}

	}

}

void TIM2_Init(void){

	RCC_APB1ENR |=(1<<0);

	TIM2_CR1 = 0;
	TIM2_PSC = 16000-1;
	TIM2_EGR = 1;
	TIM2_CNT = 0;
}

void delay(uint32_t ms){
	TIM2_ARR = ms-1;
	TIM2_CNT = 0;
	TIM2_SR &= ~(1<<0);
	TIM2_CR1 |= (1<<0);

	while(!(TIM2_SR & (1<<0)));

    TIM2_CR1 &= ~(1<<0);
    TIM2_SR &= ~(1<<0);

}


