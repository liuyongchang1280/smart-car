#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void Motor_Init(void)//直流电机初始化
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//开启GPIOA时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//开启GPIOB时钟
	
	GPIO_InitTypeDef GPIO_InitStructure;//结构体变量
	GPIO_InitStructure.GPIO_Mode= GPIO_Mode_Out_PP;//推挽输出
	GPIO_InitStructure.GPIO_Pin= GPIO_Pin_8| GPIO_Pin_5|GPIO_Pin_11|GPIO_Pin_12;//设置端口
	GPIO_InitStructure.GPIO_Speed= GPIO_Speed_50MHz;//输出速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//方向控制的初始化
	
	GPIO_InitStructure.GPIO_Pin= GPIO_Pin_12| GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;//设置端口
	GPIO_Init(GPIOB,&GPIO_InitStructure);//方向控制的初始化
	
	PWM_Init();
}


void Motor_SetLeftAPWM(int8_t Speed)//速度值：-100~100
{
	if(Speed>0)//相对正转
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_8);//高电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOA,GPIO_Pin_5);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare1(Speed);//单独更改TIM3通道1的CCR值（PA6）
	}
	else if (Speed==0)
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_8);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOA,GPIO_Pin_5);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare1(0);//单独更改TIM3通道1的CCR值（PA6）
	}
	else//相对反转
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_8);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_SetBits(GPIOA,GPIO_Pin_5);//高电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare1(-Speed);//单独更改TIM3通道1的CCR值（PA6）
	}
}


void Motor_SetLeftBPWM(int8_t Speed)//速度值：-100~100
{
	if(Speed>0)//相对正转
	{
		GPIO_SetBits(GPIOA,GPIO_Pin_11);//高电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOA,GPIO_Pin_12);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare1(Speed);//单独更改TIM3通道2的CCR值（PA7）
	}
	else if (Speed==0)
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_11);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOA,GPIO_Pin_12);//低电平(哪个引脚为高，哪个引脚为低随意)	
		PWM_SetCompare1(0);//单独更改TIM3通道2的CCR值（PA7）
		/* code */
	}
	
	else//相对反转
	{
		GPIO_ResetBits(GPIOA,GPIO_Pin_11);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_SetBits(GPIOA,GPIO_Pin_12);//高电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare1(-Speed);//单独更改TIM3通道2的CCR值（PA7）
	}
}


void Motor_SetRightCPWM(int8_t Speed)//速度值：-100~100
{
	if(Speed>0)//相对正转
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_14);//高电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOB,GPIO_Pin_15);//低电平(哪个引脚为高，哪个引脚为低随意)
			
		PWM_SetCompare2(Speed);//单独更改TIM3通道3的CCR值（PB0）		
	}
	else if (Speed==0)
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOB,GPIO_Pin_15);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare2(0);//单独更改TIM3通道3的CCR值（PB0）
		/* code */
	}
	else//相对反转
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_SetBits(GPIOB,GPIO_Pin_15);//高电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare2(-Speed);//单独更改TIM3通道3的CCR值（PB0）
	}
}


void Motor_SetRightDPWM(int8_t Speed)//速度值：-100~100
{
	if(Speed>0)//相对正转
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_12);//高电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare2(Speed);//单独更改TIM3通道4的CCR值（PB1）
	}
	else if (Speed==0)
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);//低电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare2(0);//单独更改TIM3通道4的CCR值（PB1）
		/* code */
	}
	else//相对反转
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);//低电平(哪个引脚为高，哪个引脚为低随意)
		GPIO_SetBits(GPIOB,GPIO_Pin_13);//高电平(哪个引脚为高，哪个引脚为低随意)
		
		PWM_SetCompare2(-Speed);//单独更改TIM3通道4的CCR值（PB1）
	}
}
