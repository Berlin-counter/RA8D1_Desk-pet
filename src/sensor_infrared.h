/*********************************************************************************************************************
* 文件名称: sensor_infrared.h
* 功能说明: 红外避障传感器模块头文件
* 
* 硬件配置:
* - 前方: P700 (IR_FRONT)
* - 后方: P701 (IR_BACK)
* - 左侧: P702 (IR_LEFT)
* - 右侧: P703 (IR_RIGHT)
* 
* 工作原理:
* - 红外对管检测地面反射
* - 有地面：反射强，输出0
* - 无地面（悬崖/边缘）：反射弱，输出1
********************************************************************************************************************/

#ifndef __SENSOR_INFRARED_H
#define __SENSOR_INFRARED_H

#include "zf_common_headfile.h"

// ========== 引脚定义 ==========
// 红外传感器引脚已在FSP中定义（bsp_pin_cfg.h）：
// IR_FRONT = BSP_IO_PORT_07_PIN_00 (P700)
// IR_BACK  = BSP_IO_PORT_07_PIN_01 (P701)
// IR_LEFT  = BSP_IO_PORT_07_PIN_02 (P702)
// IR_RIGHT = BSP_IO_PORT_07_PIN_03 (P703)
// 直接使用FSP定义的宏，不要重复定义！

// ========== 红外传感器逻辑配置 ==========
// 根据实际硬件测试结果：
// - 红外没亮（GPIO=0）= 正常（有地面）
// - 红外亮（GPIO=1）= 边缘（无地面/悬空）
// 所以：直接返回GPIO电平即可
#define IR_LOGIC_INVERTED       0       // 保留用于兼容性，实际不使用

// ========== 红外传感器方向定义 ==========
typedef enum
{
    IR_DIR_FRONT = 0,   // 前方
    IR_DIR_BACK  = 1,   // 后方
    IR_DIR_LEFT  = 2,   // 左侧
    IR_DIR_RIGHT = 3,   // 右侧
} ir_direction_enum;

// ========== 边缘检测状态 ==========
#define IR_EDGE_DETECTED    1   // 检测到边缘（危险）
#define IR_NORMAL           0   // 正常（有地面）

// ========== 函数声明 ==========

/**
 * @brief  红外传感器初始化
 * @param  无
 * @return 无
 * @note   GPIO已在FSP中配置，无需额外初始化
 */
void Infrared_Init(void);

/**
 * @brief  读取单个红外传感器状态
 * @param  direction: 传感器方向
 * @return 1=检测到边缘，0=正常
 */
uint8_t Infrared_GetStatus(ir_direction_enum direction);

/**
 * @brief  读取前方红外传感器
 * @return 1=检测到边缘，0=正常
 */
uint8_t Infrared_GetFront(void);

/**
 * @brief  读取后方红外传感器
 * @return 1=检测到边缘，0=正常
 */
uint8_t Infrared_GetBack(void);

/**
 * @brief  读取左侧红外传感器
 * @return 1=检测到边缘，0=正常
 */
uint8_t Infrared_GetLeft(void);

/**
 * @brief  读取右侧红外传感器
 * @return 1=检测到边缘，0=正常
 */
uint8_t Infrared_GetRight(void);

/**
 * @brief  读取所有红外传感器状态
 * @param  front: 前方状态指针
 * @param  back: 后方状态指针
 * @param  left: 左侧状态指针
 * @param  right: 右侧状态指针
 * @return 无
 */
void Infrared_GetAll(uint8_t *front, uint8_t *back, uint8_t *left, uint8_t *right);

/**
 * @brief  检测是否有任何边缘
 * @return 1=检测到边缘，0=全部正常
 */
uint8_t Infrared_HasEdge(void);

/**
 * @brief  获取边缘检测位掩码
 * @return 位掩码：bit0=前，bit1=后，bit2=左，bit3=右
 * @note   例如：0b0101 = 前方和左侧检测到边缘
 */
uint8_t Infrared_GetEdgeMask(void);

/**
 * @brief  实时打印红外传感器状态（调试用）
 */
void Infrared_DebugPrint(void);

// ========== 兼容性接口（与STM32版本保持一致） ==========

/**
 * @brief  红外传感器初始化（兼容接口）
 */
void hongwai_init(void);

/**
 * @brief  读取前方传感器（兼容接口）
 */
uint8_t hongwai_get_1(void);

/**
 * @brief  读取后方传感器（兼容接口）
 */
uint8_t hongwai_get_2(void);

/**
 * @brief  读取左侧传感器（兼容接口）
 */
uint8_t hongwai_get_3(void);

/**
 * @brief  读取右侧传感器（兼容接口）
 */
uint8_t hongwai_get_4(void);

#endif // __SENSOR_INFRARED_H
