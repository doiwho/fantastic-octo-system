#include "encoder.h"

// 编码器信息结构体
ENCODER_INFO encoder_info;

// TIM2编码器初始化函数
void TIM2_EncoderInit(void)
{
	// 定义GPIO、定时器和输入捕获配置结构体
	GPIO_InitTypeDef GPIO_Initstructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstructure;
	TIM_ICInitTypeDef TIM_ICInitstructure;
	
	// 使能GPIOA外设时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	// 使能定时器TIM2时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	// 配置GPIO引脚为浮空输入模式
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	// 配置PA0和PA1引脚
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
	// 配置GPIO速率为50MHz
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	// 初始化GPIO
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
	// 配置定时器时基单元
	TIM_TimeBaseInitstructure.TIM_ClockDivision=0;    // 时钟分频
	TIM_TimeBaseInitstructure.TIM_CounterMode=TIM_CounterMode_Up;  // 向上计数模式
	TIM_TimeBaseInitstructure.TIM_Period=2000;    // 计数周期
	TIM_TimeBaseInitstructure.TIM_Prescaler=0;    // 预分频值
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitstructure);
	
	// 配置输入捕获单元
	TIM_ICInitstructure.TIM_Channel=TIM_Channel_1|TIM_Channel_2;  // 使用通道1和通道2
	TIM_ICInitstructure.TIM_ICFilter=10;    // 输入捕获滤波器值
	TIM_ICInitstructure.TIM_ICPolarity=0;   // 输入极性
	TIM_ICInitstructure.TIM_ICPrescaler=0;  // 输入预分频
	TIM_ICInitstructure.TIM_ICSelection=TIM_ICSelection_DirectTI;  // 直接输入
	TIM_ICInit(TIM2,&TIM_ICInitstructure);
	
	// 配置编码器接口：使用TIM2的通道1和通道2，上升沿有效
	TIM_EncoderInterfaceConfig(TIM2,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	// 使能定时器
	TIM_Cmd(TIM2,ENABLE);
}

// TIM4编码器初始化函数
void TIM4_EncoderInit(void)
{
	// 定义GPIO、定时器和输入捕获配置结构体
	GPIO_InitTypeDef GPIO_Initstructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstructure;
	TIM_ICInitTypeDef TIM_ICInitstructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_Initstructure);
	
	TIM_TimeBaseInitstructure.TIM_ClockDivision=0;
	TIM_TimeBaseInitstructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitstructure.TIM_Period=65535;
	TIM_TimeBaseInitstructure.TIM_Prescaler=0;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitstructure);
	
	TIM_ICInitstructure.TIM_Channel=TIM_Channel_1|TIM_Channel_2;
	TIM_ICInitstructure.TIM_ICFilter=10;
	TIM_ICInitstructure.TIM_ICPolarity=0;
	TIM_ICInitstructure.TIM_ICPrescaler=0;
	TIM_ICInitstructure.TIM_ICSelection=TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM4,&TIM_ICInitstructure);
	
	TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM4,ENABLE);
}
// 读取编码器计数值函数
// 参数 num：定时器编号(2/3/4)
// 返回值：对应定时器的编码器计数值
u16 Read_Encoder(u8 num)
{
	u16 Encoder_TIM;
	switch(num)
	 {
	   case 2:  Encoder_TIM= TIM2 -> CNT;  TIM2 -> CNT=0;break;  // 读取并清零TIM2计数值
		 case 3:  Encoder_TIM= TIM3 -> CNT;  TIM3 -> CNT=0;break;  // 读取并清零TIM3计数值
		 case 4:  Encoder_TIM= TIM4 -> CNT;  TIM4 -> CNT=0;break;	// 读取并清零TIM4计数值
		 default:  Encoder_TIM=0;  // 默认返回0
	 }
		return Encoder_TIM;  // 返回编码器计数值
}

