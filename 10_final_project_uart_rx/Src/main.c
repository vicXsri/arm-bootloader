#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */

#define APPLICATION_ADDRESS		0X08008000
#define MSP_VERIFY_MASK			0x2FFE0000
#define EMPTY_MEMORY			0xFFFFFFFF

#define MEM_CHECK_V1
typedef void(*func_ptr)(void);

void jump_to_default(void){
	uint32_t app_start_address;
	func_ptr jump_to_app;

	printf("Bootloader started\r\n");
	delay(300);
	/*Version 1*/
#ifdef MEM_CHECK_V1
	if(((*(uint32_t*)APPLICATION_ADDRESS) & MSP_VERIFY_MASK) == 0X20020000)
#endif
		/*Version 2*/
#ifdef MEM_CHECK_V2
		if((*(uint32_t*)APPLICATION_ADDRESS) != EMPTY_MEMORY)
#endif
		{
			printf("starting application \r\n");
			app_start_address = *(uint32_t *)(APPLICATION_ADDRESS + 4);
			jump_to_app = (func_ptr)app_start_address;

			/*Intialize main stack pointer*/
			__set_MSP(*(uint32_t*)APPLICATION_ADDRESS);

			/*jump*/
			jump_to_app();
		}else{
			printf("no application found at this location\r\n");
		}

}

int main(){
	fpu_enable();
	system_uart_init();
	timebase_init();
	button_init();
	led_init();
	jump_to_default();
	while(1){
//		printf("hello\r\n");
//		delay(1000);
//		if(get_btn_state() == 1) led_on();
//		else led_off();
	}
}

volatile char g_key;
static void uart_callback(void){
	g_key = USART2->DR;
	if(g_key == '1')	printf("key pressed : 1\r\n");
	else	printf("key pressed : 2\r\n");

}

void USART2_IRQHandler(){
	/*Check if RXNE is set*/
	if(USART2->SR & (1U << 5))	uart_callback();
	else	printf("RXNE not set\r\n");
}
