/*********************************************************************************************************************
* 文件名称: movement.h
* 功能说明: 运动控制模块头文件
* 
* 功能说明:
* 本模块实现各种运动步态和动作
* 包括：站立、前进、后退、左转、右转等基本动作
* 以及摇摆、跳舞、打招呼等高级动作
********************************************************************************************************************/

#ifndef __MOVEMENT_H
#define __MOVEMENT_H

#include "zf_common_headfile.h"
#include "servo_control.h"

// ========== 运动参数配置 ==========
#define MOVE_DELAY_DEFAULT      20      // 默认动作间隔(ms) - 减少阻塞时间，保证心跳正常
#define MOVE_DELAY_FAST         10      // 快速动作间隔(ms)
#define MOVE_DELAY_SLOW         50      // 慢速动作间隔(ms)

// 平滑控制参数
#define MOVE_SMOOTH_ENABLE      1       // 平滑模式开关：1=启用，0=禁用
#define MOVE_SMOOTH_STEP        3.0f    // 平滑步进角度(°)
#define MOVE_SMOOTH_DELAY       8       // 平滑步进延时(ms)

// ========== 基本动作函数 ==========

/**
 * @brief  站立姿态
 * @param  无
 * @return 无
 * @note   所有舵机回到90°中位
 */
void move_stand(void);

/**
 * @brief  前进一步
 * @param  无
 * @return 无
 * @note   对角线步态：左前+右后，右前+左后交替
 */
void move_forward(void);

/**
 * @brief  后退一步
 * @param  无
 * @return 无
 * @note   前进的反向动作
 */
void move_behind(void);

/**
 * @brief  左转一步
 * @param  无
 * @return 无
 * @note   左侧腿向前，右侧腿向后
 */
void move_left(void);

/**
 * @brief  左转一步（红外专用）
 * @param  无
 * @return 无
 * @note   与move_left()相比，步骤3少一个延时，动作更快
 */
void move_left_hw(void);

/**
 * @brief  右转一步
 * @param  无
 * @return 无
 * @note   右侧腿向前，左侧腿向后
 */
void move_right(void);

/**
 * @brief  右转一步（红外专用）
 * @param  无
 * @return 无
 * @note   与move_right()相比，步骤3少一个延时，动作更快
 */
void move_right_hw(void);

// ========== 高级动作函数 ==========

/**
 * @brief  前后摇摆
 * @param  无
 * @return 无
 * @note   身体前后摇摆一次
 */
void move_shake_qianhou(void);

/**
 * @brief  左右摇摆
 * @param  无
 * @return 无
 * @note   身体左右摇摆一次
 */
void move_shake_zuoyou(void);

/**
 * @brief  跳舞
 * @param  无
 * @return 无
 * @note   组合动作：左右摇摆+前后摇摆
 */
void move_dance(void);

/**
 * @brief  打招呼
 * @param  无
 * @return 无
 * @note   抬起右前腿摇动
 */
void move_hello(void);

// ========== 辅助函数 ==========

/**
 * @brief  设置动作速度
 * @param  delay_ms: 动作间隔时间(ms)
 * @return 无
 * @note   调整全局动作速度
 */
void move_set_speed(uint16_t delay_ms);

/**
 * @brief  获取当前动作速度
 * @param  无
 * @return 当前动作间隔时间(ms)
 */
uint16_t move_get_speed(void);

#endif // __MOVEMENT_H
