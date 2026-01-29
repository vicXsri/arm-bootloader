#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */

#define		CUSTOM_FUNC	__attribute__((section(".custom_section")))
#define		RAM_FUNC	__attribute__((section(".RamFunc")))

unsigned char __attribute__((section(".custom_ram_block"))) custom_ram[20]; //20 bytes
unsigned char __attribute__((section(".custom_flash_block"))) custom_flash[20]; //20 bytes
unsigned char __attribute__((section(".custom_flash_block"))) custom_flash1[20]; //20 bytes

void RAM_FUNC _led_toggle(uint32_t delay_ms){
	GPIOA->ODR ^= (1U << 5);
	delay(delay_ms);
}

int main(){
	fpu_enable();
	debug_uart_init();
	timebase_init();
	button_init();
	led_init();
	while(1){
//		printf("hello\r\n");
//		delay(1000);
//		if(get_btn_state() == 1) led_on();
//		else led_off();
		_led_toggle(1000);
	}
}
