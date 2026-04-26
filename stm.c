////Blinking led
////#include<stdint.h>
////
////#define RCC_BASE  0x40021000
////#define GPIOC_BASE 0x40011000
////
////#define RCC_APB2ENR   (*(volatile uint32_t *)(RCC_BASE + 0x18))
////#define GPIOC_CRH     (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
////#define GPIOC_BSRR    (*(volatile uint32_t *)(GPIOC_BASE + 0x10))
////#define GPIOC_BRR     (*(volatile uint32_t *)(GPIOC_BASE + 0x14))
////#define GPIOC_ODR     (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
////
////void delay(void){
////	for(volatile int i=0; i<300000; i++);
////}
////
////int main(void){
////
////	RCC_APB2ENR |=(1<<4);
////
////	GPIOC_CRH &= ~(0xF << 20);
////	GPIOC_CRH |= (0x2 <<20);
////
////	while(1){
////		GPIOC_BRR = (1<<13);
////		delay();
////		GPIOC_BSRR=(1<<13);
////		delay();
////	}
////}
//
//
////Arithmetic operation
//
//#include<stdint.h>
//
//#define RCC_BASE   0x40021000
//#define GPIOC_BASE 0x40011000
//
//#define RCC_APB2ENR  (*(volatile uint32_t *)(RCC_BASE + 0x18))
//#define GPIOC_CRH    (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
//#define GPIOC_BSRR    (*(volatile uint32_t *)(GPIOC_BASE + 0x10))
//#define GPIOC_BRR     (*(volatile uint32_t *)(GPIOC_BASE + 0x14))
//#define GPIOC_ODR    (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
//
//
//void delay(void){
//	for(volatile int i=0; i<300000; i++);
//}
//
//void blink(int times){
//	for(int i=0; i<times; i++){
//		GPIOC_BRR = (1<<13);
//		delay();
//		GPIOC_BSRR=(1<<13);
//		delay();
//	}
//}
//
//int main(void){
//	RCC_APB2ENR |=(1<<4);
//
//	GPIOC_CRH &= ~(0xF << 20);
//	GPIOC_CRH |=(0x2 <<20);
//
//	GPIOC_ODR |=(1<<13);
//
//	volatile uint32_t psr;
//	int result;
//
//	while(1){
//
//		int a =0xFFFFFFFF,b=1;
//		__asm volatile("MSR APSR_nzcvq,%0" :: "r"(0) : "cc");
//
//		__asm volatile(
//			"ADDS %0,%1,%2"
//			 : "=r"(result)
//			 : "r"(a),"r"(b)
//			 : "cc"
//		);
//
//		__asm volatile("MRS %0,xPSR" : "=r"(psr));
//        //overflow
//		if(psr & (1<<28)){
//			blink(1);
//		}
//		delay();
//		delay();
//		//carry
//		if(psr & (1<<29)){
//			blink(2);
//		}
//		delay();
//		delay();
//		//zero
//		if(psr & (1<<30)){
//			blink(3);
//		}
//		delay();
//		delay();
//		//negative
//		if(psr & (1<<31)){
//			blink(4);
//		}
//		delay();
//		delay();
//
//	}
//}


//Comparison operation

#include<stdint.h>

#define RCC_BASE    0x40021000
#define GPIOC_BASE  0x40011000

#define RCC_APB2ENR   (*(volatile uint32_t *)(RCC_BASE + 0x18))
#define GPIOC_CRH     (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
#define GPIOC_BSRR     (*(volatile uint32_t *)(GPIOC_BASE + 0x10))
#define GPIOC_BRR      (*(volatile uint32_t *)(GPIOC_BASE + 0x14))
#define GPIOC_ODR     (*(volatile uint32_t*)(GPIOC_BASE + 0x0C))

void delay(void){
	for(volatile int i=0; i<300000; i++);
}

void blink(int times){
	for(int i=0; i<times; i++){
		GPIOC_BRR =(1<<13);
		delay();
		GPIOC_BSRR=(1<<13);
		delay();
	}
}

int main(void){
	RCC_APB2ENR |= (1<<4);

	GPIOC_CRH &= ~(0xF << 20);
	GPIOC_CRH |=(0x2 << 20);

	GPIOC_ODR |=(1<<13);

	volatile uint32_t psr;
	while(1){

		int a=20,b=10,c=42;
		int max=a;
		__asm volatile(
				"CMP %0,%1"
				:
				:"r"(a),"r"(b)
				:"cc"
		);

		__asm volatile("MRS %0,xPSR" : "=r"(psr));

		if(psr & (1<<31)){
			max=b;
		}

		__asm volatile(
				"CMP %0,%1"
				:
				:"r"(max),"r"(c)
				:"cc"
		);
		__asm volatile("MRS %0,xPSR" : "=r"(psr));
		if(psr & (1<<31)){
			max=c;
		}
		if(max==a){
			blink(1);
		}
		else if(max==b){
			blink(2);
		}
		else{
			blink(3);
		}

		delay();
		delay();
		delay();
	}
}
