#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "motor.h"
 #include "tmr.h"
#include "encoder.h"

 int main(void)
 {	
	delay_init();	    //延时函数初始化	  
	LED_Init();		  	//初始化与LED连接的硬件接口
  Motor_Init();//方向信号的IO管脚初始化
  TIM2_EncoderInit(); // TIM2和TIM4可选一路作为编码器接口
 // TIM4_EncoderInit();
  TIMER3_Init(3599,0);//PWM周期==速度环控制周期500us
  PWM_L=1800;//电枢电压为0
  PWM_R=1600;
	while(1)
	{
		LED0=!LED0;//表示板子正常
    delay_ms(1000);//每1秒闪1次
	}
 }

