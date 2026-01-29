#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */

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
