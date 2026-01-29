#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */
#define VECT_TAB_BASE_ADDRESS	FLASH_BASE
#define	VECT_TAB_OFFSET			0x4000

//0x08004000
int main(){
	fpu_enable();
	debug_uart_init();
	timebase_init();
	button_init();
	led_init();
	while(1){
		printf("Default App Running\r\n");
		delay(1000);
		if(get_btn_state() == 1) led_on();
		else led_off();
	}
}

void SystemInit(void){
	SCB->VTOR = VECT_TAB_BASE_ADDRESS | VECT_TAB_OFFSET;
}
