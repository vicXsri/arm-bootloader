#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */
unsigned char __attribute__((section(".custom_ram_block"))) custom_ram[20]; //10 bytes
unsigned char __attribute__((section(".custom_flash_block"))) custom_flash[20]; //10 bytes
unsigned char __attribute__((section(".custom_flash_block"))) custom_flash1[20]; //10 bytes

int main(){
	fpu_enable();
	debug_uart_init();
	timebase_init();
	button_init();
	led_init();
	while(1){
//		printf("hello\r\n");
//		delay(1);
		if(get_btn_state() == 1) led_on();
		else led_off();
	}
}
