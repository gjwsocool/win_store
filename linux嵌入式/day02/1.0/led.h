#ifndef __LED_H //头文件卫士
#define __LED_H

/*定义寄存器地址信息*/
//输出寄存器
#define GPIOCOUT    (*(unsigned long *)0xC001C000) 
//输出使能寄存器
#define GPIOCOUTENB (*(unsigned long *)0xC001C004) 
//复用功能选择寄存器0
#define GPIOCALTFN0 (*(unsigned long *)0xC001C020) 

/*声明操作函数*/
extern void led_init(void); //初始化函数
extern void led_on(void); //开灯函数
extern void led_off(void); //关灯函数
extern void delay(int n); //延时函数
#endif
