#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */
#define VECTOR_TAB_BASE_ADDRESS		FLASH_BASE
#define VECTOR_TAB_OFFSET			0x8000
int main(){
	fpu_enable();
	debug_uart_init();
	timebase_init();
	button_init();
	led_init();
	while(1){
		if(get_btn_state() == 1) led_on();
		else led_off();
		printf("application 1 is running\r\n");
	}
}




void SystemInit(void){
	SCB->VTOR = VECTOR_TAB_BASE_ADDRESS | VECTOR_TAB_OFFSET;
}
