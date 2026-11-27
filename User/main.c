#include "stm32f10x.h"
#include "Motor.h"
#include "Serial.h"
#include "Timer.h"
#include "misc.h"
#include "math.h"  // 新增：解决fabs函数隐式声明警告

/*----------- 系统基础配置 -------------*/
volatile uint32_t sysTick_ms = 0;  // 系统毫秒级滴答计数
#define HAL_GetTick() sysTick_ms
#define LIMIT(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

/*----------- 视觉跟踪核心配置 -------------*/
#define TRACK_TIMEOUT_MS 500                  // 视觉跟踪超时时间(ms)
static volatile uint8_t track_en = 0;         // 1=视觉跟踪使能
static volatile int8_t rx_x_cm = 0;           // 树莓派发送的x偏移(cm*10，有符号)
static volatile uint32_t last_track_tick = 0; // 最后一次收到视觉帧的时间戳
static float motor_pwm[4] = {0};              // 4个电机的PWM值

/*----------- 函数声明 -------------*/
void SysTick_Init(void);
void Serial_ClearRxFlag(void);  // 串口清除接收标志

/************************ 串口清除标志函数实现（新增：解决未定义错误） ************************/
void Serial_ClearRxFlag(void)
{
    // 适配你的串口硬件（以USART1为例，根据实际修改）
    USART_ClearITPendingBit(USART1, USART_IT_RXNE); // 清除串口接收中断标志
    // 若有自定义接收标志位，补充清除：如 rx_flag = 0;
}

/************************ 主函数 ************************/
int main(void)
{
    // 仅初始化核心外设
    SysTick_Init();          // 初始化SysTick(1ms中断)
    Motor_Init();            // 电机初始化
    Serial_Init();           // 串口初始化
    Timer_Init();            // 定时器初始化(TIM1)

    // 电机初始状态：全停
    Motor_SetLeftAPWM(0);
    Motor_SetLeftBPWM(0);
    Motor_SetRightCPWM(0);
    Motor_SetRightDPWM(0);

    while (1)
    {
        /********** 仅解析视觉跟踪帧 (0x55 + x + y) **********/
        if (Serial_GetRxFlag() == 1)
        {
            static uint8_t step = 0; // 串口帧解析状态机
            uint8_t dat = Serial_GetRxData();
            
            switch (step)
            {
                case 0: // 等待帧头0x55
                    if (dat == 0x55) step = 1;
                    break;
                case 1: // 接收x偏移量（核心）
                    rx_x_cm = (int8_t)dat;
                    step = 2;
                    break;
                case 2: // 接收y偏移量（备用）
                    track_en = 1;                    // 使能视觉跟踪
                    last_track_tick = HAL_GetTick(); // 更新超时时间戳
                    step = 0;                        // 复位状态机
                    break;
                default: // 异常状态复位
                    step = 0;
                    break;
            }
            Serial_ClearRxFlag(); // 清除串口接收标志
        }

        /********** 电机PWM赋值（仅视觉平移） **********/
        Motor_SetLeftAPWM((uint16_t)LIMIT(fabs(motor_pwm[0]), 0, 100));
        Motor_SetLeftBPWM((uint16_t)LIMIT(fabs(motor_pwm[1]), 0, 100));
        Motor_SetRightCPWM((uint16_t)LIMIT(fabs(motor_pwm[2]), 0, 100));
        Motor_SetRightDPWM((uint16_t)LIMIT(fabs(motor_pwm[3]), 0, 100));
        
        // 电机方向控制（根据PWM正负设置GPIO，需适配你的硬件）
        // Motor_SetLeftADir(motor_pwm[0] >= 0 ? 1 : 0);
        // Motor_SetLeftBDir(motor_pwm[1] >= 0 ? 1 : 0);
        // Motor_SetRightCDir(motor_pwm[2] >= 0 ? 1 : 0);
        // Motor_SetRightDDir(motor_pwm[3] >= 0 ? 1 : 0);
    }
}

/************************ TIM1中断服务函数（平移速度计算） ************************/
void TIM1_UP_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        /********** 视觉跟踪核心逻辑 **********/
        if (track_en)
        {
            // 超时检测：500ms未收到视觉帧则停止平移
            if ((HAL_GetTick() - last_track_tick) > TRACK_TIMEOUT_MS)
            {
                track_en = 0;
                rx_x_cm = 0;
                motor_pwm[0] = motor_pwm[1] = motor_pwm[2] = motor_pwm[3] = 0;
            }
            else
            {
                // 还原实际x偏移（cm）：rx_x_cm是放大10倍的有符号值
                float x_cm = (float)rx_x_cm / 10.0f;
                float move_spd = 0.0f;

                // 死区：±2cm内不移动
                if (x_cm > 2.0f)
                    move_spd = (x_cm - 2.0f) * 8.0f; // 右偏移→右移
                else if (x_cm < -2.0f)
                    move_spd = (x_cm + 2.0f) * 8.0f; // 左偏移→左移

                // 平移速度限幅：±60% PWM
                move_spd = LIMIT(move_spd, -60.0f, 60.0f);

                // 左右平移电机逻辑：
                // 右移：左轮正转(+)，右轮反转(-)
                // 左移：左轮反转(-)，右轮正转(+)
                motor_pwm[0] = move_spd;  // 左前电机
                motor_pwm[1] = move_spd;  // 左后电机
                motor_pwm[2] = -move_spd; // 右前电机
                motor_pwm[3] = -move_spd; // 右后电机
            }
        }

        TIM_ClearITPendingBit(TIM1, TIM_IT_Update); // 清除中断标志
    }
}

/************************ SysTick初始化（1ms中断） ************************/
void SysTick_Init(void)
{
    if (SysTick_Config(SystemCoreClock / 1000)) // 72MHz主频→1ms中断
    {
        while (1); // 配置失败则死循环
    }
}
