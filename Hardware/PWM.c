#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);//开启TIM2时钟
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//开启GPIOA时钟
	GPIO_InitTypeDef GPIO_InitStructure;//结构体变量
	GPIO_InitStructure.GPIO_Mode= GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStructure.GPIO_Pin= GPIO_Pin_0|GPIO_Pin_1;//设置端口PA0，PA1
	GPIO_InitStructure.GPIO_Speed= GPIO_Speed_50MHz;//输出速度
	GPIO_Init(GPIOA,&GPIO_InitStructure);//GPIOA初始化
	
	TIM_InternalClockConfig(TIM2);//内部时钟TIM2驱动
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;//结构体
	TIM_TimeBaseInitStructure.TIM_ClockDivision= TIM_CKD_DIV1;//1分频
	TIM_TimeBaseInitStructure.TIM_CounterMode= TIM_CounterMode_Up;//计数器模式 向上计数 
	TIM_TimeBaseInitStructure.TIM_Period= 100-1;//ARR 周期 （0~65535）10K频绿下计10000个数 1秒
	TIM_TimeBaseInitStructure.TIM_Prescaler= 36-1;//PSC 预分频器 （0~65535）72M进行7200分频（20KHz）
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter= 0;//重复计数器（高级计数器才有）
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;//结构体
	TIM_OCStructInit(&TIM_OCInitStructure);//结构体赋初始值(防止结构体不完整从而出现奇怪的问题)
	TIM_OCInitStructure.TIM_OCMode= TIM_OCMode_PWM1;//设置输出比较模式 PWM模式1
	TIM_OCInitStructure.TIM_OCPolarity= TIM_OCPolarity_High;//设置输出比较的极性 高极性
	TIM_OCInitStructure.TIM_OutputState= TIM_OutputState_Enable;//设置输出使能
	TIM_OCInitStructure.TIM_Pulse= 0;//初始化设置 CCR 寄存器值
	
	/*频绿为1KHZ,占空比为%50的PWM波形*/
	TIM_OC1Init(TIM2,&TIM_OCInitStructure);//TIM2通道1初始化完成
	TIM_OC2Init(TIM2,&TIM_OCInitStructure);//TIM2通道2初始化完成
	
	TIM_Cmd(TIM2,ENABLE);//定时器开始工作
}

void PWM_SetCompare1(uint16_t Compare)//单独更改TIM3通道1的CCR值（PA0）
{
	TIM_SetCompare1(TIM2,Compare);//CCR封装
}

void PWM_SetCompare2(uint16_t Compare)//单独更改TIM3通道2的CCR值（PA1）
{
	TIM_SetCompare2(TIM2,Compare);//CCR封装
}
