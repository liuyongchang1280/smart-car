#include "stm32f10x.h"                  // Device header

uint16_t Encoder_Count1 = 0;
uint16_t Encoder_Count2 = 0;
uint16_t Encoder_Count3 = 0;
uint16_t Encoder_Count4 = 0;

void Encoder1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能 GPIOA 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    
    // 配置 GPIOA 的引脚3和4为上拉输入模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 配置外部中断线
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource2);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource3);
    
    // 配置 EXTI
    EXTI_InitStructure.EXTI_Line = EXTI_Line2 | EXTI_Line3;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  // 使用上升沿触发
    EXTI_Init(&EXTI_InitStructure);
    
    // 配置 NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    // 配置 EXTI2 中断
    NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_Init(&NVIC_InitStructure);
    
    // 配置 EXTI3 中断
    NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_Init(&NVIC_InitStructure);
}

void Encoder2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能 GPIOA 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    
    // 配置 GPIOA 的引脚5和6为上拉输入模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 配置外部中断线
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource4);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5);
    
    // 配置 EXTI
    EXTI_InitStructure.EXTI_Line = EXTI_Line4 | EXTI_Line5;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  // 使用上升沿触发
    EXTI_Init(&EXTI_InitStructure);
    
    // 配置 NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    // 配置 EXTI9_5 中断（用于 EXTI_Line4 和 EXTI_Line5）
    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 5;
    NVIC_Init(&NVIC_InitStructure);
		
	NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 4;
    NVIC_Init(&NVIC_InitStructure);
}

void Encoder3_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能 GPIOA 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    
    // 配置 GPIOA 的引脚7和8为上拉输入模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 配置外部中断线
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource8);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource9);
    
    // 配置 EXTI
    EXTI_InitStructure.EXTI_Line = EXTI_Line8 | EXTI_Line9;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  // 使用上升沿触发
    EXTI_Init(&EXTI_InitStructure);
    
    // 配置 NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    // 配置 EXTI9_5 中断（用于 EXTI_Line7 和 EXTI_Line8）
    NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 6;
    NVIC_Init(&NVIC_InitStructure);
}

void Encoder4_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    // 使能 GPIOB 和 AFIO 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    
    // 配置 GPIOB 的引脚0和1为上拉输入模式
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 配置外部中断线
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);
    
    // 配置 EXTI
    EXTI_InitStructure.EXTI_Line = EXTI_Line0 | EXTI_Line1;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  // 使用上升沿触发
    EXTI_Init(&EXTI_InitStructure);
    
    // 配置 NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    
    // 配置 EXTI0 中断（用于 EXTI_Line0）
    NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 7;
    NVIC_Init(&NVIC_InitStructure);
    
    // 配置 EXTI1 中断（用于 EXTI_Line1）
    NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 7;
    NVIC_Init(&NVIC_InitStructure);
}

int16_t Encoder_Get1(void)
{
    int16_t Temp;
    Temp = Encoder_Count1;
    Encoder_Count1 = 0;  // 重置计数
    return Temp;
}

int16_t Encoder_Get2(void)
{
    int16_t Temp;
    Temp = Encoder_Count2;
    Encoder_Count2 = 0;  // 重置计数
    return Temp;
}

int16_t Encoder_Get3(void)
{
    int16_t Temp;
    Temp = Encoder_Count3;
    Encoder_Count3 = 0;  // 重置计数
    return Temp;
}

int16_t Encoder_Get4(void)
{
    int16_t Temp;
    Temp = Encoder_Count4;
    Encoder_Count4 = 0;  // 重置计数
    return Temp;
}
void EXTI2_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line2) != RESET)
    {
        // 检查 GPIOA 的引脚3 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 0)
        {
            Encoder_Count1--;  // 逆时针旋转
        }
        else
        {
            Encoder_Count1++;  // 顺时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line2);  // 清除中断标志位
    }
}

void EXTI3_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line3) != RESET)
    {
        // 检查 GPIOA 的引脚2 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 0)
        {
            Encoder_Count1++;  // 顺时针旋转
        }
        else
        {
            Encoder_Count1--;  // 逆时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line3);  // 清除中断标志位
    }
}
void EXTI9_5_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line4) != RESET)
    {
        // 检查 GPIOA 的引脚5 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_5) == 0)
        {
            Encoder_Count2--;  // 逆时针旋转
        }
        else
        {
            Encoder_Count2++;  // 顺时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line4);  // 清除中断标志位
    }

    if (EXTI_GetITStatus(EXTI_Line5) != RESET)
    {
        // 检查 GPIOA 的引脚4 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) == 0)
        {
            Encoder_Count2++;  // 顺时针旋转
        }
        else
        {
            Encoder_Count2--;  // 逆时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line5);  // 清除中断标志位
    }

    if (EXTI_GetITStatus(EXTI_Line8) != RESET)
    {
        // 检查 GPIOA 的引脚9 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_9) == 0)
        {
            Encoder_Count3--;  // 逆时针旋转
        }
        else
        {
            Encoder_Count3++;  // 顺时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line8);  // 清除中断标志位
    }

    if (EXTI_GetITStatus(EXTI_Line9) != RESET)
    {
        // 检查 GPIOA 的引脚8 的电平
        if (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8) == 0)
        {
            Encoder_Count3++;  // 顺时针旋转
        }
        else
        {
            Encoder_Count3--;  // 逆时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line9);  // 清除中断标志位
    }
}
void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) != RESET)
    {
        // 检查 GPIOB 的引脚1 的电平
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
        {
            Encoder_Count4--;  // 逆时针旋转
        }
        else
        {
            Encoder_Count4++;  // 顺时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line0);  // 清除中断标志位
    }
}

void EXTI1_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line1) != RESET)
    {
        // 检查 GPIOB 的引脚0 的电平
        if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0)
        {
            Encoder_Count4++;  // 顺时针旋转
        }
        else
        {
            Encoder_Count4--;  // 逆时针旋转
        }
        EXTI_ClearITPendingBit(EXTI_Line1);  // 清除中断标志位
    }
}

