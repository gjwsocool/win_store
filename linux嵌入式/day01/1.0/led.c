#include "led.h" //包含对应的头文件
/*定义初始化函数*/
void led_init(void) {
    //1.四选一,选择GPIO功能
    GPIOCALTFN0 &= ~(3 << 24);
    GPIOCALTFN0 |= (1 << 24);
    //2.二选一
    GPIOCOUTENB |= (1 << 12);
    //3.默认关灯(省电)
    GPIOCOUT |= (1 << 12);
}
/*定义开灯函数*/
void led_on(void) {
    GPIOCOUT &= ~(1 << 12);
}
/*定义关灯函数*/
void led_off(void) {
    GPIOCOUT |= (1 << 12);
}
/*定义延时函数*/
void delay(int n) {
    int i = n;
    for(; i != 0; i--);
}
