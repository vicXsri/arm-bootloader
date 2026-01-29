#include "main.h"


/*Module:
 * FPU
 * UART
 * GPIO (BSP)
 * TIMEBASE
 */
#define SECTOR0_BASE_ADDRESS	0x08000000 /*Bootloader Sector*/
#define SECTOR1_BASE_ADDRESS	0x08004000 /*Default App*/
#define SECTOR2_BASE_ADDRESS	0x08008000 /*APP1*/
#define SECTOR3_BASE_ADDRESS	0x0800C000 /*Factory App */

#define DEFAULT_APP_ADDRESS		SECTOR1_BASE_ADDRESS
#define APP1_ADDRESS			SECTOR2_BASE_ADDRESS
#define FACTORY_APP_ADDRESS		SECTOR3_BASE_ADDRESS

#define APPLICATION_ADDRESS		0X08004000
#define MSP_VERIFY_MASK			0x2FFE0000
#define EMPTY_MEMORY			0xFFFFFFFF

#define MEM_CHECK_V2

typedef void(*func_ptr)(void);
typedef enum{
	APP1 = 1,
	FACTORY_APP,
}SYS_APPS;

volatile char g_ch_key;
volatile uint8_t g_un_key;

static void process_btldr_cmds(SYS_APPS curr_app);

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

static void jump_to_app(uint32_t address_val){
	uint32_t app_start_address;
	func_ptr jump_to_app;

	/*Version 1*/
#ifdef MEM_CHECK_V1
	if(((*(uint32_t*)address_val) & MSP_VERIFY_MASK) == 0X20020000)
#endif
	/*Version 2*/
#ifdef MEM_CHECK_V2
		if((*(uint32_t*)address_val) != EMPTY_MEMORY)
#endif
		{
			printf("starting application \r\n");
			app_start_address = *(uint32_t *)(address_val + 4);
			jump_to_app = (func_ptr)app_start_address;

			/*Intialize main stack pointer*/
			__set_MSP(*(uint32_t*)address_val);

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
	if(get_btn_state()){
		/*Button pressed*/
		printf("DBG: Button Pressed \r\n");

		/*Button pressed*/
		printf("==========================================\r\n");
		printf("==========================================\r\n");
		printf("==========================================\r\n");
		printf("==========================================\r\n");

		printf("==========================================\r\n");
		printf("\n");
		printf("Bootloader Menu\n");
		printf("\n");
		printf("==========================================\r\n");
		printf("==========================================\r\n");
		printf("==========================================\r\n");

		printf("Available Commands:\r\n");
		printf("1       ==> Run App 1\r\n");
		printf("F       ==> Factory App 2\r\n");
		printf("Any key ==> Run Default App\r\n");
		while(1){
			/*Process bootloader commmands*/
			process_btldr_cmds(g_un_key);
		}
	}
	else{
		/*Button not Pressed*/
		jump_to_app(DEFAULT_APP_ADDRESS);

	}
	while(1){
//		printf("hello\r\n");
//		delay(1000);
	}
}
static void process_btldr_cmds(SYS_APPS curr_app){
	switch(curr_app){
	case APP1:
		printf("APP1 Selected\r\n");
		jump_to_app(APP1_ADDRESS);
		break;
	case FACTORY_APP:
		printf("Factory APP Selected\r\n");
		jump_to_app(FACTORY_APP_ADDRESS);
		jump_to_app(FACTORY_APP_ADDRESS);
		break;
	default:
		break;
	}
}

static void uart_callback(void){
	g_ch_key = USART2->DR;
	if(g_ch_key == '1'){
//		printf("key pressed : 1\r\n");
		g_un_key = 1;
	}else if(g_ch_key == 'f' || g_ch_key == 'F'){
//		printf("key pressed : %c\r\n",g_ch_key);
		g_un_key = 2;
	}
	else{
//		printf("key pressed : Other\r\n");
	}
}

void USART2_IRQHandler(){
	/*Check if RXNE is set*/
	if(USART2->SR & (1U << 5))	uart_callback();
	else	printf("RXNE not set\r\n");
}
