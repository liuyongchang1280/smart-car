#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void PWM_SetCompare1(uint16_t Compare);//单独更改TIM3通道1的CCR值（PA6）
void PWM_SetCompare2(uint16_t Compare);//单独更改TIM3通道2的CCR值（PA7）
void PWM_SetCompare3(uint16_t Compare);//单独更改TIM3通道3的CCR值（PB0）
void PWM_SetCompare4(uint16_t Compare);//单独更改TIM3通道4的CCR值（PB1）


#endif
