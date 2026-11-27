#ifndef __MOTOR_H
#define __MOTOR_H

void Motor_Init(void);

void Motor_SetLeftAPWM(int8_t PWM);
void Motor_SetLeftBPWM(int8_t PWM);
void Motor_SetRightCPWM(int8_t PWM);
void Motor_SetRightDPWM(int8_t PWM);

#endif
