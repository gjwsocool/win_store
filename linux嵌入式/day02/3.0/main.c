#include "led.h" //包含对应的头文件
int main(void) {
		//初始化LED
		led_init();
		
		//循环开关灯
		while(1) {
			led_on();
			delay(0x1000000);
			led_off();
			delay(0x1000000);
		}
		return 0;
}
