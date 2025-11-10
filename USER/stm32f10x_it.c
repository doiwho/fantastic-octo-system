/**
  ******************************************************************************
  * @file    GPIO/IOToggle/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and peripherals
  *          interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/

#include "stm32f10x_it.h" 
#include "motor.h"

extern u16 Read_Encoder(u8 num);
u16 Kp=300,Ki=0;
long inteln=0;
short PID(short dn)
{
short out=0;
inteln=inteln+dn;
if(inteln>1000000)inteln=1000000;
else if(inteln<-1000000)inteln=-1000000;
out=((Kp*dn)+((Ki*inteln)));
if(out>3600)out=3600;
else if(out<-3600)out=-3600;
if(out>0){motor1_L=1;motor1_R=0;}
else{motor1_L=0;motor1_R=1;}
if(out<0)out=0-out;
return out;
}

long THEta=0,preTHEta=0,posREC=0,rnum=0;
u32 actualTHE=0;
short Targetn=12;//给定转速0-100
short actualn=0;//实际转速
short en=0;
void TIM3_IRQHandler(void)//500US
{
	if ( TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET ) //确保产生了TIM3中断
	{	
		
		TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update); //清除中断标志位	
		
		//PI校正代码
		actualTHE=TIM2 -> CNT;//Read_Encoder(2);
		THEta=rnum*2000+actualTHE;
		posREC=THEta-preTHEta;
		if(posREC<-1000){rnum++;actualn=posREC+2000;}
		else if(posREC>1000){rnum--;actualn=posREC-2000;}
		else actualn=posREC;
		preTHEta=THEta;
		
		en=Targetn-actualn;
		if(actualn>0){motor1_L=1;motor1_R=0;motor2_L=0;motor2_R=1;}
		else{motor1_L=0;motor1_R=1;motor2_L=1;motor2_R=0;}
		TIM3->CCR2=PID(en);
	}
}

 
void NMI_Handler(void)
{
}
 
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}
 
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}
 
void SVC_Handler(void)
{
}
 
void DebugMon_Handler(void)
{
}
 
void PendSV_Handler(void)
{
}
 
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/
