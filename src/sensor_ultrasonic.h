/*********************************************************************************************************************
* 文件名称: sensor_ultrasonic.h
* 功能说明: 超声波测距模块头文件
* 
* 硬件配置:
* - TRIG: P400 (输出，触发脉冲)
* - ECHO: P401 (输入，回波检测)
* 
* 工作原理:
* 1. TRIG发送10us高电平触发超声波
* 2. 等待ECHO变为高电平
* 3. 测量ECHO高电平持续时间
* 4. 距离(cm) = 时间(us) × 0.017
********************************************************************************************************************/

#ifndef __SENSOR_ULTRASONIC_H
#define __SENSOR_ULTRASONIC_H

#include "zf_common_headfile.h"

// ========== 引脚定义 ==========
// 超声波传感器引脚已在FSP中定义（bsp_pin_cfg.h）：
// ULTRASONIC_TRIG = BSP_IO_PORT_04_PIN_00 (P400)
// ULTRASONIC_ECHO = BSP_IO_PORT_04_PIN_01 (P401)
// 直接使用FSP定义的宏，不要重复定义！

// ========== 超声波参数配置 ==========
#define ULTRASONIC_TIMEOUT_US       30000   // 超时时间30ms（对应最大距离约5m）
#define ULTRASONIC_MAX_DISTANCE     400     // 最大测距距离(cm)
#define ULTRASONIC_MIN_DISTANCE     2       // 最小测距距离(cm)
#define ULTRASONIC_SPEED_CM_US      0.017f  // 声速：340m/s = 0.034cm/us，往返除以2 = 0.017

// 滤波参数
#define ULTRASONIC_FILTER_SIZE      5       // 滤波窗口大小
#define ULTRASONIC_MAX_DIFF         50      // 最大允许差值(cm)，超过视为异常

// ========== 函数声明 ==========

/**
 * @brief  超声波模块初始化
 * @param  无
 * @return 无
 * @note   初始化TRIG和ECHO引脚
 */
void Ultrasonic_Init(void);

/**
 * @brief  触发超声波测距
 * @param  无
 * @return 无
 * @note   发送10us高电平触发脉冲
 */
void Ultrasonic_Trigger(void);

/**
 * @brief  测量距离（单次）
 * @param  无
 * @return 距离(cm)，0表示测量失败
 * @note   包含触发、等待、测量完整流程
 */
uint16_t Ultrasonic_GetDistance_Raw(void);

/**
 * @brief  测量距离（带滤波）
 * @param  无
 * @return 距离(cm)，0表示测量失败
 * @note   使用中值滤波，提高稳定性
 */
uint16_t Ultrasonic_GetDistance(void);

/**
 * @brief  检测前方是否有障碍物
 * @param  threshold: 障碍物距离阈值(cm)
 * @return 1=有障碍物，0=无障碍物
 */
uint8_t Ultrasonic_DetectObstacle(uint16_t threshold);

/**
 * @brief  获取最后一次测量的原始时间
 * @param  无
 * @return 回波时间(us)
 * @note   用于调试
 */
uint32_t Ultrasonic_GetLastTime(void);

// ========== 兼容性接口（与STM32版本保持一致） ==========

/**
 * @brief  超声波初始化（兼容接口）
 */
void UltrasonicWave_Init(void);

/**
 * @brief  触发测距（兼容接口）
 */
void UltrasonicWave_Start(void);

/**
 * @brief  获取距离（兼容接口）
 * @return 距离(cm)
 */
uint16_t UltrasonicWave_Getvalue(void);

#endif // __SENSOR_ULTRASONIC_H
