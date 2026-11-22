#include "motor.h"

/*
 * 双电机驱动（TB6612）
 *   左轮：AIN1=PD0  AIN2=PD1  PWM=TIM2_CH1(PA0)
 *   右轮：BIN1=PD2  BIN2=PD3  PWM=TIM2_CH2(PA1)
 *
 * 与原 MSPM0 版本相比只把 DL_GPIO_xxx / DL_Timer_setCaptureCompareValue
 * 换成 HAL_GPIO_WritePin / __HAL_TIM_SET_COMPARE，函数签名与语义完全不变。
 */

extern TIM_HandleTypeDef htim2;

/**
 * @brief  电机底层初始化
 */
void Motor_Init(void)
{
    /* 启动 TIM2 两路 PWM 输出（CubeMX 只做 Init，不 Start，必须自己开） */
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

    /* 待机：方向脚全 0 + PWM 0。不要用 Motor_Stop()（IN 全 1 + 满 PWM 短接刹车，上电会乱动） */
    Motor_SetSpeed(0, 0);
}

/**
 * @brief  设置小车左右轮速度
 * @param  leftSpeed:  左轮速度，范围 -1000 到 1000 (正数前进，负数后退)
 * @param  rightSpeed: 右轮速度，范围 -1000 到 1000 (正数前进，负数后退)
 */
void Motor_SetSpeed(int leftSpeed, int rightSpeed)
{
    /* ================= 控制左电机 (Motor A -> PWMA, AIN1, AIN2) ================= */
    if (leftSpeed > 0)
    {
        /* 限幅保护，防止传入数值超过定时器周期导致溢出 */
        if (leftSpeed > MOTOR_MAX_SPEED) leftSpeed = MOTOR_MAX_SPEED;

        /* 正转：AIN1 高，AIN2 低 */
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (uint32_t)leftSpeed);
    }
    else if (leftSpeed < 0)
    {
        if (leftSpeed < -MOTOR_MAX_SPEED) leftSpeed = -MOTOR_MAX_SPEED;

        /* 反转：AIN1 低，AIN2 高 */
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
        /* 传入绝对值作为占空比 */
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (uint32_t)(-leftSpeed));
    }
    else
    {
        /* 停止：待命模式 */
        HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_RESET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0U);
    }

    /* ================= 控制右电机 (Motor B -> PWMB, BIN1, BIN2) ================= */
    if (rightSpeed > 0)
    {
        if (rightSpeed > MOTOR_MAX_SPEED) rightSpeed = MOTOR_MAX_SPEED;

        /* 正转：BIN1 高，BIN2 低 */
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, (uint32_t)rightSpeed);
    }
    else if (rightSpeed < 0)
    {
        if (rightSpeed < -MOTOR_MAX_SPEED) rightSpeed = -MOTOR_MAX_SPEED;

        /* 反转：BIN1 低，BIN2 高 */
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, (uint32_t)(-rightSpeed));
    }
    else
    {
        /* 停止：待命模式 */
        HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_RESET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0U);
    }
}

/**
 * @brief  紧急刹车（双轮停止）
 */
void Motor_Stop(void)
{
    /* TB6612 短接电机两端实现电磁刹车 (IN1=1, IN2=1) */
    HAL_GPIO_WritePin(AIN1_GPIO_Port, AIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AIN2_GPIO_Port, AIN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN1_GPIO_Port, BIN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BIN2_GPIO_Port, BIN2_Pin, GPIO_PIN_SET);

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, MOTOR_MAX_SPEED);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, MOTOR_MAX_SPEED);
}
