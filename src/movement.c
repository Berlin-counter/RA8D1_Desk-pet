/*********************************************************************************************************************
* 文件名称: movement.c
* 功能说明: 运动控制模块实现
********************************************************************************************************************/

#include "movement.h"
#include "wifi_control.h"  // 用于在延时期间处理WiFi数据

// ========== 全局变量 ==========
static uint16_t move_delay = MOVE_DELAY_DEFAULT;  // 动作间隔时间

// ========== 内部辅助函数 ==========

/**
 * @brief  非阻塞延时（在延时期间处理WiFi数据）
 * @param  delay_ms: 延时时间(ms)
 * @note   每10ms处理一次WiFi数据，避免缓冲区溢出
 *         如果WiFi未初始化，则使用普通延时
 */
static void move_delay_with_wifi(uint16_t delay_ms)
{
    // 检查WiFi是否已连接（通过外部函数）
    extern uint8_t WiFi_IsConnected(void);
    
    if(WiFi_IsConnected()) {
        // WiFi已连接，使用非阻塞延时
        uint16_t elapsed = 0;
        while(elapsed < delay_ms) {
            uint16_t step = (delay_ms - elapsed) > 10 ? 10 : (delay_ms - elapsed);
            system_delay_ms(step);
            WiFi_ProcessData();   // 处理WiFi接收数据
            elapsed += step;
        }
    } else {
        // WiFi未连接，使用普通延时
        system_delay_ms(delay_ms);
    }
}

/**
 * @brief  设置舵机角度（根据平滑开关选择模式�?
 */
static inline void Move_SetAngle1(float angle)
{
#if MOVE_SMOOTH_ENABLE
    Servo_SetAngle_Smooth(SERVO_1, angle, MOVE_SMOOTH_STEP, MOVE_SMOOTH_DELAY);
#else
    Servo_SetAngle1(angle);
#endif
}

static inline void Move_SetAngle2(float angle)
{
#if MOVE_SMOOTH_ENABLE
    Servo_SetAngle_Smooth(SERVO_2, angle, MOVE_SMOOTH_STEP, MOVE_SMOOTH_DELAY);
#else
    Servo_SetAngle2(angle);
#endif
}

static inline void Move_SetAngle3(float angle)
{
#if MOVE_SMOOTH_ENABLE
    Servo_SetAngle_Smooth(SERVO_3, angle, MOVE_SMOOTH_STEP, MOVE_SMOOTH_DELAY);
#else
    Servo_SetAngle3(angle);
#endif
}

static inline void Move_SetAngle4(float angle)
{
#if MOVE_SMOOTH_ENABLE
    Servo_SetAngle_Smooth(SERVO_4, angle, MOVE_SMOOTH_STEP, MOVE_SMOOTH_DELAY);
#else
    Servo_SetAngle4(angle);
#endif
}

/**
 * @brief  批量设置舵机角度（根据平滑开关选择模式�?
 */
static inline void Move_SetAllAngles(float a1, float a2, float a3, float a4)
{
#if MOVE_SMOOTH_ENABLE
    Servo_SetAllAngles_Smooth(a1, a2, a3, a4, MOVE_SMOOTH_STEP, MOVE_SMOOTH_DELAY);
#else
    Servo_SetAllAngles(a1, a2, a3, a4);
#endif
}

// ========== 辅助函数 ==========

/**
 * @brief  设置动作速度
 */
void move_set_speed(uint16_t delay_ms)
{
    move_delay = delay_ms;
}

/**
 * @brief  获取当前动作速度
 */
uint16_t move_get_speed(void)
{
    return move_delay;
}

// ========== 基本动作实现 ==========

/**
 * @brief  站立姿�?
 * @note   所有舵机回�?0°中位
 */
void move_stand(void)
{
    Move_SetAllAngles(90, 90, 90, 90);
    move_delay_with_wifi(500);
}

/**
 * @brief  前进一�?
 * @note   对角线步态：8步序�?
 *         步骤1-2: 左前+右后抬起
 *         步骤3-4: 回到中位
 *         步骤5-6: 右前+左后抬起
 *         步骤7-8: 回到中位
 *         【已反转角度以适配新结构】
 */
void move_forward(void)
{
    // 步骤1: 左前腿向前，右后腿向�?
    Move_SetAngle1(45);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 右前腿向前，左后腿向�?
    Move_SetAngle2(135);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 左前腿回中位，右后腿回中�?
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤4: 右前腿回中位，左后腿回中�?
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤5: 右前腿向前，左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤6: 左前腿向前，右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤7: 右前腿回中位，左后腿回中�?
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤8: 左前腿回中位，右后腿回中�?
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  后退一�?
 * @note   前进的反向动�?
 *         【已反转角度以适配新结构】
 */
void move_behind(void)
{
    // 步骤1: 左前腿向后，右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 右前腿向后，左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 左前腿回中位，右后腿回中�?
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤4: 右前腿回中位，左后腿回中�?
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤5: 右前腿向后，左后腿向�?
    Move_SetAngle2(135);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤6: 左前腿向后，右后腿向�?
    Move_SetAngle1(45);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤7: 右前腿回中位，左后腿回中�?
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤8: 左前腿回中位，右后腿回中�?
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  右转一�?
 * @note   右侧腿向前，左侧腿向�?
 *         【已反转角度以适配新结构】
 */
void move_right(void)
{
    // 步骤1: 右前腿和左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 左前腿和右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 右前腿和左后腿回中位
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤4: 左前腿和右后腿回中位
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  右转一步（红外专用�?
 * @note   与move_right()相比，步�?少一个延时，动作更快
 *         【已反转角度以适配新结构】
 */
void move_right_hw(void)
{
    // 步骤1: 右前腿和左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 左前腿和右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 右前腿和左后腿回中位（无延时�?
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    // 注意：这里没有延时！
    
    // 步骤4: 左前腿和右后腿回中位
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  左转一�?
 * @note   左侧腿向前，右侧腿向�?
 *         【已反转角度以适配新结构】
 */
void move_left(void)
{
    // 步骤1: 左前腿和右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 右前腿和左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 左前腿和右后腿回中位
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    
    // 步骤4: 右前腿和左后腿回中位
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  左转一步（红外专用�?
 * @note   与move_left()相比，步�?少一个延时，动作更快
 *         【已反转角度以适配新结构】
 */
void move_left_hw(void)
{
    // 步骤1: 左前腿和右后腿向�?
    Move_SetAngle1(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    
    // 步骤2: 右前腿和左后腿向�?
    Move_SetAngle2(45);
    Move_SetAngle3(45);
    move_delay_with_wifi(move_delay);
    
    // 步骤3: 左前腿和右后腿回中位（无延时�?
    Move_SetAngle1(90);
    Move_SetAngle4(90);
    // 注意：这里没有延时！
    
    // 步骤4: 右前腿和左后腿回中位
    Move_SetAngle2(90);
    Move_SetAngle3(90);
    move_delay_with_wifi(move_delay);
}

// ========== 高级动作实现 ==========

/**
 * @brief  前后摇摆
 * @note   【已反转角度以适配新结构】
 */
void move_shake_qianhou(void)
{
    // 向前�?
    Move_SetAllAngles(45, 45, 135, 135);
    move_delay_with_wifi(150);
    
    // 回中�?
    Move_SetAllAngles(90, 90, 90, 90);
    move_delay_with_wifi(150);
    
    // 向后�?
    Move_SetAllAngles(135, 135, 45, 45);
    move_delay_with_wifi(150);
    
    // 回中�?
    Move_SetAllAngles(90, 90, 90, 90);
    move_delay_with_wifi(150);
}

/**
 * @brief  左右摇摆
 * @note   【已反转角度以适配新结构】
 */
void move_shake_zuoyou(void)
{
    // 向左�?
    Move_SetAngle1(45);
    Move_SetAngle2(45);
    move_delay_with_wifi(move_delay);
    Move_SetAngle3(45);
    Move_SetAngle4(45);
    move_delay_with_wifi(move_delay);
    
    // 回中�?
    Move_SetAngle1(90);
    Move_SetAngle2(90);
    move_delay_with_wifi(move_delay);
    Move_SetAngle3(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    
    // 向右�?
    Move_SetAngle3(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    Move_SetAngle1(135);
    Move_SetAngle2(135);
    move_delay_with_wifi(move_delay);
    
    // 回中�?
    Move_SetAngle3(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    Move_SetAngle1(90);
    Move_SetAngle2(90);
    move_delay_with_wifi(move_delay);
}

/**
 * @brief  跳舞
 * @note   组合动作：左右摇�?前后摇摆
 *         【已反转角度以适配新结构】
 */
void move_dance(void)
{
    // 左右摇摆部分
    Move_SetAngle1(45);
    Move_SetAngle2(45);
    move_delay_with_wifi(move_delay);
    Move_SetAngle3(45);
    Move_SetAngle4(45);
    move_delay_with_wifi(move_delay);
    Move_SetAngle1(90);
    Move_SetAngle2(90);
    move_delay_with_wifi(move_delay);
    Move_SetAngle3(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    
    // 前后摇摆部分
    Move_SetAllAngles(45, 45, 135, 135);
    move_delay_with_wifi(150);
    Move_SetAllAngles(90, 90, 90, 90);
    move_delay_with_wifi(150);
    
    // 继续左右摇摆
    Move_SetAngle3(135);
    Move_SetAngle4(135);
    move_delay_with_wifi(move_delay);
    Move_SetAngle1(135);
    Move_SetAngle2(135);
    move_delay_with_wifi(move_delay);
    Move_SetAngle3(90);
    Move_SetAngle4(90);
    move_delay_with_wifi(move_delay);
    Move_SetAngle1(90);
    Move_SetAngle2(90);
    move_delay_with_wifi(move_delay);
    
    // 前后摇摆部分
    Move_SetAllAngles(135, 135, 45, 45);
    move_delay_with_wifi(150);
    Move_SetAllAngles(90, 90, 90, 90);
    move_delay_with_wifi(150);
}

/**
 * @brief  打招�?
 * @note   抬起右前腿摇�?
 *         【已反转角度以适配新结构】
 */
void move_hello(void)
{
    int i;
    
    // 准备姿态：身体向左倾，右前腿准备抬�?
    for(i = 0; i < 20; i++)
    {
        Move_SetAngle1(90 + i);  // 反转：原来是减，现在是加
        Move_SetAngle2(90 - i);  // 反转：原来是加，现在是减
        Move_SetAngle4(90 + i);  // 反转：原来是减，现在是加
        move_delay_with_wifi(4);
    }
    
    // 身体进一步向左�?
    for(i = 0; i < 60; i++)
    {
        Move_SetAngle2(70 - i);  // 反转：原来是110+i，现在是70-i
        Move_SetAngle4(110 + i); // 反转：原来是70-i，现在是110+i
        move_delay_with_wifi(4);
    }
    
    // 抬起右前�?
    for(i = 0; i < 60; i++)
    {
        Move_SetAngle1(110 - i); // 反转：原来是70+i，现在是110-i
        move_delay_with_wifi(4);
    }
    
    move_delay_with_wifi(50);
    
    // 摇动右前腿两�?
    Move_SetAngle1(0);   // 反转：原来是180
    move_delay_with_wifi(500);
    Move_SetAngle1(50);  // 反转：原来是130
    move_delay_with_wifi(500);
    Move_SetAngle1(0);   // 反转：原来是180
    move_delay_with_wifi(500);
    Move_SetAngle1(50);  // 反转：原来是130
    move_delay_with_wifi(500);
    Move_SetAngle1(110); // 反转：原来是70
    move_delay_with_wifi(500);
}
