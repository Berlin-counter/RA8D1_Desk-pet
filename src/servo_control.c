/*********************************************************************************************************************
* 文件名称: servo_control.c
* 功能说明: 舵机控制模块实现
* 
* 硬件配置:
* - 舵机1 (左前): PB06 -> GPT9_GTIOC9A
* - 舵机2 (左后): PB07 -> GPT9_GTIOC9B
* - 舵机3 (右前): PA11 -> GPT6_GTIOC6A
* - 舵机4 (右后): PA12 -> GPT6_GTIOC6B
********************************************************************************************************************/

#include "servo_control.h"
#include <math.h>       // fabs()函数需要

// ========== 全局变量 ==========
// 记录当前舵机角度（用于读取）
static float servo_angles[4] = {90.0f, 90.0f, 90.0f, 90.0f};  // 初始角度90°

// ========== 内部函数 ==========

/**
 * @brief  舵机角度限幅
 * @param  angle: 输入角度
 * @return 限幅后的角度 (0.0~180.0)
 */
float Servo_LimitAngle(float angle)
{
    if (angle < SERVO_ANGLE_MIN)
    {
        return SERVO_ANGLE_MIN;
    }
    else if (angle > SERVO_ANGLE_MAX)
    {
        return SERVO_ANGLE_MAX;
    }
    return angle;
}

// ========== 公共函数 ==========

/**
 * @brief  舵机初始化
 * @param  无
 * @return 无
 * @note   初始化GPT6和GPT9，设置初始角度为90°
 */
void Servo_Init(void)
{
    // 初始化GPT9（舵机1和舵机2）
    // 注意：必须先调用pwm_init()启动GPT，才能使用pwm_set_duty()
    pwm_init(&servo_timer9);
    
    // 初始化GPT6（舵机3和舵机4）
    pwm_init(&servo_timer6);
    
    // 设置所有舵机初始角度为90°
    Servo_SetAllAngles(90.0f, 90.0f, 90.0f, 90.0f);
    
    printf("[Servo] 舵机初始化完成，初始角度: 90°\r\n");
}

/**
 * @brief  设置单个舵机角度
 * @param  servo_id: 舵机编号 (SERVO_1~SERVO_4)
 * @param  angle: 目标角度 (0.0~180.0)
 * @return 无
 */
void Servo_SetAngle(servo_id_enum servo_id, float angle)
{
    // 角度限幅
    angle = Servo_LimitAngle(angle);
    
    // 计算占空比
    uint32_t duty = SERVO_ANGLE_TO_DUTY(angle);
    
    // 根据舵机编号设置PWM
    switch (servo_id)
    {
        case SERVO_1:  // 左前脚 - GPT9_GTIOC9A
            pwm_set_duty(&servo_timer9, GPT_IO_PIN_GTIOCA, duty);
            servo_angles[0] = angle;
            break;
            
        case SERVO_2:  // 左后脚 - GPT9_GTIOC9B
            pwm_set_duty(&servo_timer9, GPT_IO_PIN_GTIOCB, duty);
            servo_angles[1] = angle;
            break;
            
        case SERVO_3:  // 右前脚 - GPT6_GTIOC6A
            pwm_set_duty(&servo_timer6, GPT_IO_PIN_GTIOCA, duty);
            servo_angles[2] = angle;
            break;
            
        case SERVO_4:  // 右后脚 - GPT6_GTIOC6B
            pwm_set_duty(&servo_timer6, GPT_IO_PIN_GTIOCB, duty);
            servo_angles[3] = angle;
            break;
            
        default:
            printf("[Servo] 错误：无效的舵机编号 %d\r\n", servo_id);
            break;
    }
}

/**
 * @brief  批量设置舵机角度
 * @param  angle1: 舵机1角度 (0.0~180.0)
 * @param  angle2: 舵机2角度 (0.0~180.0)
 * @param  angle3: 舵机3角度 (0.0~180.0)
 * @param  angle4: 舵机4角度 (0.0~180.0)
 * @return 无
 */
void Servo_SetAllAngles(float angle1, float angle2, float angle3, float angle4)
{
    // 角度限幅
    angle1 = Servo_LimitAngle(angle1);
    angle2 = Servo_LimitAngle(angle2);
    angle3 = Servo_LimitAngle(angle3);
    angle4 = Servo_LimitAngle(angle4);
    
    // 计算占空比
    uint32_t duty1 = SERVO_ANGLE_TO_DUTY(angle1);
    uint32_t duty2 = SERVO_ANGLE_TO_DUTY(angle2);
    uint32_t duty3 = SERVO_ANGLE_TO_DUTY(angle3);
    uint32_t duty4 = SERVO_ANGLE_TO_DUTY(angle4);
    
    // 批量设置PWM
    pwm_set_duty(&servo_timer9, GPT_IO_PIN_GTIOCA, duty1);  // 舵机1
    pwm_set_duty(&servo_timer9, GPT_IO_PIN_GTIOCB, duty2);  // 舵机2
    pwm_set_duty(&servo_timer6, GPT_IO_PIN_GTIOCA, duty3);  // 舵机3
    pwm_set_duty(&servo_timer6, GPT_IO_PIN_GTIOCB, duty4);  // 舵机4
    
    // 更新角度记录
    servo_angles[0] = angle1;
    servo_angles[1] = angle2;
    servo_angles[2] = angle3;
    servo_angles[3] = angle4;
}

/**
 * @brief  读取单个舵机当前角度
 * @param  servo_id: 舵机编号 (SERVO_1~SERVO_4)
 * @return 当前角度 (0.0~180.0)
 */
float Servo_GetAngle(servo_id_enum servo_id)
{
    if (servo_id >= SERVO_1 && servo_id <= SERVO_4)
    {
        return servo_angles[servo_id - 1];
    }
    else
    {
        printf("[Servo] 错误：无效的舵机编号 %d\r\n", servo_id);
        return 0.0f;
    }
}

// ========== 兼容性接口实现 ==========
// 保持与STM32版本相同的接口，方便移植Movement.c

void Servo_SetAngle1(float angle)
{
    Servo_SetAngle(SERVO_1, angle);
}

void Servo_SetAngle2(float angle)
{
    Servo_SetAngle(SERVO_2, angle);
}

void Servo_SetAngle3(float angle)
{
    Servo_SetAngle(SERVO_3, angle);
}

void Servo_SetAngle4(float angle)
{
    Servo_SetAngle(SERVO_4, angle);
}

uint8_t Servo_GetAngle1(void)
{
    return (uint8_t)Servo_GetAngle(SERVO_1);
}

uint8_t Servo_GetAngle2(void)
{
    return (uint8_t)Servo_GetAngle(SERVO_2);
}

uint8_t Servo_GetAngle3(void)
{
    return (uint8_t)Servo_GetAngle(SERVO_3);
}

uint8_t Servo_GetAngle4(void)
{
    return (uint8_t)Servo_GetAngle(SERVO_4);
}

// ========== 平滑控制实现 ==========

/**
 * @brief  平滑设置单个舵机角度
 */
void Servo_SetAngle_Smooth(servo_id_enum servo_id, float target_angle, float step, uint16_t delay_ms)
{
    // 限幅目标角度
    target_angle = Servo_LimitAngle(target_angle);
    
    // 获取当前角度
    float current_angle = Servo_GetAngle(servo_id);
    
    // 计算角度差
    float angle_diff = target_angle - current_angle;
    
    // 如果角度差很小，直接设置
    if(fabs(angle_diff) < step) {
        Servo_SetAngle(servo_id, target_angle);
        return;
    }
    
    // 确定步进方向
    float angle_step = (angle_diff > 0) ? step : -step;
    
    // 逐步插值
    while(fabs(target_angle - current_angle) >= step)
    {
        current_angle += angle_step;
        Servo_SetAngle(servo_id, current_angle);
        system_delay_ms(delay_ms);
    }
    
    // 最后精确到目标角度
    Servo_SetAngle(servo_id, target_angle);
}

/**
 * @brief  平滑设置所有舵机角度（同步插值）
 */
void Servo_SetAllAngles_Smooth(float angle1, float angle2, float angle3, float angle4, 
                                float step, uint16_t delay_ms)
{
    // 限幅所有目标角度
    angle1 = Servo_LimitAngle(angle1);
    angle2 = Servo_LimitAngle(angle2);
    angle3 = Servo_LimitAngle(angle3);
    angle4 = Servo_LimitAngle(angle4);
    
    // 获取当前角度
    float current1 = Servo_GetAngle(SERVO_1);
    float current2 = Servo_GetAngle(SERVO_2);
    float current3 = Servo_GetAngle(SERVO_3);
    float current4 = Servo_GetAngle(SERVO_4);
    
    // 计算各舵机的角度差
    float diff1 = angle1 - current1;
    float diff2 = angle2 - current2;
    float diff3 = angle3 - current3;
    float diff4 = angle4 - current4;
    
    // 找出最大角度差，确定插值步数
    float max_diff = fabs(diff1);
    if(fabs(diff2) > max_diff) max_diff = fabs(diff2);
    if(fabs(diff3) > max_diff) max_diff = fabs(diff3);
    if(fabs(diff4) > max_diff) max_diff = fabs(diff4);
    
    // 如果最大角度差很小，直接设置
    if(max_diff < step) {
        Servo_SetAllAngles(angle1, angle2, angle3, angle4);
        return;
    }
    
    // 计算插值步数
    uint16_t steps = (uint16_t)(max_diff / step);
    
    // 计算每个舵机的步进增量
    float step1 = diff1 / steps;
    float step2 = diff2 / steps;
    float step3 = diff3 / steps;
    float step4 = diff4 / steps;
    
    // 同步插值
    for(uint16_t i = 0; i < steps; i++)
    {
        current1 += step1;
        current2 += step2;
        current3 += step3;
        current4 += step4;
        
        Servo_SetAllAngles(current1, current2, current3, current4);
        system_delay_ms(delay_ms);
    }
    
    // 最后精确到目标角度
    Servo_SetAllAngles(angle1, angle2, angle3, angle4);
}
