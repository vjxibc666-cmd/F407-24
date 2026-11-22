#ifndef __MOTOR_H
#define __MOTOR_H

#include "main.h"

/* 电机最大速度，必须与 TIM2 的 ARR（Period）保持一致：ARR=999 → 0~1000 级调速 */
#define MOTOR_MAX_SPEED 1000

void Motor_Init(void);
void Motor_SetSpeed(int leftSpeed, int rightSpeed);
void Motor_Stop(void);

#endif /* __MOTOR_H */
