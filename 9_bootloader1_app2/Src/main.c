#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */
#define VECTOR_TAB_BASE_ADDRESS		FLASH_BASE
#define VECTOR_TAB_OFFSET			0x8000

struct blt_common_apis{
	void (*led_init)(void);
	void (*led_toggle)(uint32_t delays);
	void (*led_on)(void);
	void (*led_off)(void);
	void (*button_init)(void);
	bool (*get_btn_state)(void);
	void (*debug_uart_init)(void);
	void (*fpu_enable)(void);
	void (*timebase_init)(void);
};

int main(){

	struct blt_common_apis *common_apis = (struct blt_common_apis*)0x0800C000;

	common_apis->fpu_enable();
	common_apis->debug_uart_init();
	common_apis->timebase_init();
	common_apis->button_init();
	common_apis->led_init();

	while(1){
		if(common_apis->get_btn_state() == 1) common_apis->led_on();
		else common_apis->led_off();
		printf("application version 3 is running\r\n");
	}
}




void SystemInit(void){
	SCB->VTOR = VECTOR_TAB_BASE_ADDRESS | VECTOR_TAB_OFFSET;
}
