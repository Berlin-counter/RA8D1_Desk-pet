/*********************************************************************************************************************
* 文件名称: servo_control.h
* 功能说明: 舵机控制模块头文件
* 
* 硬件配置:
* - 舵机1 (左前): PB06 -> GPT9_GTIOC9A
* - 舵机2 (左后): PB07 -> GPT9_GTIOC9B
* - 舵机3 (右前): PA11 -> GPT6_GTIOC6A
* - 舵机4 (右后): PA12 -> GPT6_GTIOC6B
* 
* PWM参数:
* - 频率: 50Hz (周期20ms)
* - 占空比范围: 2.5%-12.5% (对应0°-180°)
* - 占空比单位: 1-10000 (逐飞库格式)
********************************************************************************************************************/

#ifndef __SERVO_CONTROL_H
#define __SERVO_CONTROL_H

#include "zf_common_headfile.h"

// ========== 舵机编号定义 ==========
typedef enum
{
    SERVO_1 = 1,    // 左前脚
    SERVO_2 = 2,    // 左后脚
    SERVO_3 = 3,    // 右前脚
    SERVO_4 = 4,    // 右后脚
} servo_id_enum;

// ========== 舵机参数配置 ==========
#define SERVO_FREQ              50      // PWM频率50Hz
#define SERVO_PULSE_MIN         250     // 最小脉宽 0.5ms = 2.5%
#define SERVO_PULSE_MAX         1250    // 最大脉宽 2.5ms = 12.5%
#define SERVO_ANGLE_MIN         0.0f    // 最小角度
#define SERVO_ANGLE_MAX         180.0f  // 最大角度

// ========== 角度转换宏 ==========
// 将角度(0-180°)转换为占空比(250-1250)
#define SERVO_ANGLE_TO_DUTY(angle)  ((uint32_t)(SERVO_PULSE_MIN + \
    ((SERVO_PULSE_MAX - SERVO_PULSE_MIN) * ((float)(angle) / SERVO_ANGLE_MAX))))

// 将占空比(250-1250)转换为角度(0-180°)
#define SERVO_DUTY_TO_ANGLE(duty)   ((float)((duty) - SERVO_PULSE_MIN) * SERVO_ANGLE_MAX / \
    (SERVO_PULSE_MAX - SERVO_PULSE_MIN))

// ========== 函数声明 ==========

/**
 * @brief  舵机初始化
 * @param  无
 * @return 无
 * @note   初始化4个舵机的PWM，设置初始角度为90°
 */
void Servo_Init(void);

/**
 * @brief  设置单个舵机角度
 * @param  servo_id: 舵机编号 (SERVO_1~SERVO_4)
 * @param  angle: 目标角度 (0.0~180.0)
 * @return 无
 * @note   角度会自动限幅到0-180°范围
 */
void Servo_SetAngle(servo_id_enum servo_id, float angle);

/**
 * @brief  批量设置舵机角度
 * @param  angle1: 舵机1角度 (0.0~180.0)
 * @param  angle2: 舵机2角度 (0.0~180.0)
 * @param  angle3: 舵机3角度 (0.0~180.0)
 * @param  angle4: 舵机4角度 (0.0~180.0)
 * @return 无
 * @note   同时设置4个舵机，提高效率
 */
void Servo_SetAllAngles(float angle1, float angle2, float angle3, float angle4);

/**
 * @brief  读取单个舵机当前角度
 * @param  servo_id: 舵机编号 (SERVO_1~SERVO_4)
 * @return 当前角度 (0.0~180.0)
 */
float Servo_GetAngle(servo_id_enum servo_id);

/**
 * @brief  舵机角度限幅
 * @param  angle: 输入角度
 * @return 限幅后的角度 (0.0~180.0)
 * @note   内部函数，确保角度在有效范围内
 */
float Servo_LimitAngle(float angle);

// ========== 兼容性接口（与STM32版本保持一致） ==========
// 这些函数保持与原机器狗代码相同的接口，方便移植

void Servo_SetAngle1(float angle);  // 设置舵机1角度
void Servo_SetAngle2(float angle);  // 设置舵机2角度
void Servo_SetAngle3(float angle);  // 设置舵机3角度
void Servo_SetAngle4(float angle);  // 设置舵机4角度

uint8_t Servo_GetAngle1(void);      // 读取舵机1角度
uint8_t Servo_GetAngle2(void);      // 读取舵机2角度
uint8_t Servo_GetAngle3(void);      // 读取舵机3角度
uint8_t Servo_GetAngle4(void);      // 读取舵机4角度

// ========== 平滑控制接口 ==========

/**
 * @brief  平滑设置单个舵机角度
 * @param  servo_id: 舵机编号 (SERVO_1~SERVO_4)
 * @param  target_angle: 目标角度 (0.0~180.0)
 * @param  step: 每步角度增量 (建议2-5°)
 * @param  delay_ms: 每步延时 (建议5-15ms)
 * @return 无
 * @note   舵机会从当前角度平滑过渡到目标角度
 */
void Servo_SetAngle_Smooth(servo_id_enum servo_id, float target_angle, float step, uint16_t delay_ms);

/**
 * @brief  平滑设置所有舵机角度（同步插值）
 * @param  angle1~4: 目标角度 (0.0~180.0)
 * @param  step: 每步角度增量 (建议2-5°)
 * @param  delay_ms: 每步延时 (建议5-15ms)
 * @return 无
 * @note   4个舵机同步平滑过渡，保持协调性
 */
void Servo_SetAllAngles_Smooth(float angle1, float angle2, float angle3, float angle4, 
                                float step, uint16_t delay_ms);

#endif // __SERVO_CONTROL_H
