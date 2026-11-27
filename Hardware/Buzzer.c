#include "stm32f10x.h"                  // Device header

/**
  * 函    数：蜂鸣器初始化
  * 参    数：无
  * 返 回 值：无
  * 注    意：PB4默认是JTAG的调试引脚（JTRST），需进行引脚重映射以解除JTAG功能占用[7](@ref)。
  */
void Buzzer_Init(void)
{
    /*开启GPIOB和AFIO的时钟（AFIO时钟为重映射所必需）*/
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    /*禁用JTAG功能（释放PB4、PA15等），但仍保留SWD调试功能*/
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE); 

    /*GPIO初始化*/
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);						//将PB4引脚初始化为推挽输出

    /*设置GPIO初始化后的默认电平*/
    GPIO_SetBits(GPIOB, GPIO_Pin_4);							//设置PB4引脚为高电平
}

/**
  * 函    数：蜂鸣器开启
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_ON(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_4);		//设置PB4引脚为低电平
}

/**
  * 函    数：蜂鸣器关闭
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_OFF(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_4);		//设置PB4引脚为高电平
}

/**
  * 函    数：蜂鸣器状态翻转
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_Turn(void)
{
    if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_4) == 0)		//获取输出寄存器的状态，如果当前引脚输出低电平
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_4);						//则设置PB4引脚为高电平
    }
    else														//否则，即当前引脚输出高电平
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_4);						//则设置PB4引脚为低电平
    }
}