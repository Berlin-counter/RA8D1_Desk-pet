/*********************************************************************************************************************
* 文件名称: sensor_infrared.c
* 功能说明: 红外避障传感器模块实现
********************************************************************************************************************/

#include "sensor_infrared.h"

// ========== 全局变量 ==========
// 无需全局变量，直接读取GPIO状态

// ========== 公共函数实现 ==========

/**
 * @brief  红外传感器初始化
 */
void Infrared_Init(void)
{
    // GPIO已在FSP中配置为输入模式，下拉
    // IR_FRONT, IR_BACK, IR_LEFT, IR_RIGHT
    // 无需额外初始化
    
    printf("[红外] 初始化完成\r\n");
    printf("[红外] 逻辑：MH-B模块（GPIO 1=正常，0=边缘）\r\n");
    
    // 打印当前状态用于调试
    printf("[红外] 当前GPIO - 前:%d 后:%d 左:%d 右:%d\r\n",
           gpio_get_level(IR_FRONT),
           gpio_get_level(IR_BACK),
           gpio_get_level(IR_LEFT),
           gpio_get_level(IR_RIGHT));
    printf("[红外] 边缘检测 - 前:%d 后:%d 左:%d 右:%d\r\n",
           Infrared_GetFront(),
           Infrared_GetBack(),
           Infrared_GetLeft(),
           Infrared_GetRight());
}

/**
 * @brief  实时打印红外传感器状态（调试用）
 */
void Infrared_DebugPrint(void)
{
    printf("[红外调试] GPIO原始值 - 前:%d 后:%d 左:%d 右:%d | 边缘检测 - 前:%d 后:%d 左:%d 右:%d\r\n",
           gpio_get_level(IR_FRONT),
           gpio_get_level(IR_BACK),
           gpio_get_level(IR_LEFT),
           gpio_get_level(IR_RIGHT),
           Infrared_GetFront(),
           Infrared_GetBack(),
           Infrared_GetLeft(),
           Infrared_GetRight());
}

/**
 * @brief  读取单个红外传感器状态
 */
uint8_t Infrared_GetStatus(ir_direction_enum direction)
{
    uint8_t level = 0;
    
    switch(direction)
    {
        case IR_DIR_FRONT:
            level = gpio_get_level(IR_FRONT);
            break;
            
        case IR_DIR_BACK:
            level = gpio_get_level(IR_BACK);
            break;
            
        case IR_DIR_LEFT:
            level = gpio_get_level(IR_LEFT);
            break;
            
        case IR_DIR_RIGHT:
            level = gpio_get_level(IR_RIGHT);
            break;
            
        default:
            return 0;
    }
    
    // MH-B模块逻辑：GPIO=1正常，GPIO=0边缘
    // 返回：1=边缘，0=正常
    return (level == 0) ? 1 : 0;
}

/**
 * @brief  读取前方红外传感器
 */
uint8_t Infrared_GetFront(void)
{
    uint8_t level = gpio_get_level(IR_FRONT);
    // MH-B模块逻辑：GPIO=1正常，GPIO=0边缘
    // 返回：1=边缘，0=正常
    return (level == 0) ? 1 : 0;
}

/**
 * @brief  读取后方红外传感器（暂时禁用）
 */
uint8_t Infrared_GetBack(void)
{
    // 后方红外硬件异常，暂时禁用，始终返回0（正常）
    return 0;
    
    /* 原始代码（暂时禁用）
    uint8_t level = gpio_get_level(IR_BACK);
    return (level == 0) ? 1 : 0;
    */
}

/**
 * @brief  读取左侧红外传感器
 */
uint8_t Infrared_GetLeft(void)
{
    uint8_t level = gpio_get_level(IR_LEFT);
    // MH-B模块逻辑：GPIO=1正常，GPIO=0边缘
    return (level == 0) ? 1 : 0;
}

/**
 * @brief  读取右侧红外传感器
 */
uint8_t Infrared_GetRight(void)
{
    uint8_t level = gpio_get_level(IR_RIGHT);
    // MH-B模块逻辑：GPIO=1正常，GPIO=0边缘
    return (level == 0) ? 1 : 0;
}

/**
 * @brief  读取所有红外传感器状态
 */
void Infrared_GetAll(uint8_t *front, uint8_t *back, uint8_t *left, uint8_t *right)
{
    // MH-B模块逻辑：GPIO=1正常，GPIO=0边缘
    // 返回：1=边缘，0=正常
    if(front) *front = Infrared_GetFront();
    if(back)  *back  = Infrared_GetBack();   // 使用带滤波的版本
    if(left)  *left  = Infrared_GetLeft();
    if(right) *right = Infrared_GetRight();
}

/**
 * @brief  检测是否有任何边缘
 */
uint8_t Infrared_HasEdge(void)
{
    // 使用各自的读取函数（包含逻辑反转和滤波）
    return (Infrared_GetFront() || 
            Infrared_GetBack()  || 
            Infrared_GetLeft()  || 
            Infrared_GetRight());
}

/**
 * @brief  获取边缘检测位掩码
 */
uint8_t Infrared_GetEdgeMask(void)
{
    uint8_t mask = 0;
    
    // 使用各自的读取函数（包含逻辑反转和滤波）
    if(Infrared_GetFront()) mask |= (1 << 0);  // bit0 = 前方
    if(Infrared_GetBack())  mask |= (1 << 1);  // bit1 = 后方
    if(Infrared_GetLeft())  mask |= (1 << 2);  // bit2 = 左侧
    if(Infrared_GetRight()) mask |= (1 << 3);  // bit3 = 右侧
    
    return mask;
}

// ========== 兼容性接口实现 ==========

/**
 * @brief  红外传感器初始化（兼容接口）
 */
void hongwai_init(void)
{
    Infrared_Init();
}

/**
 * @brief  读取前方传感器（兼容接口）
 */
uint8_t hongwai_get_1(void)
{
    return Infrared_GetFront();
}

/**
 * @brief  读取后方传感器（兼容接口）
 */
uint8_t hongwai_get_2(void)
{
    return Infrared_GetBack();
}

/**
 * @brief  读取左侧传感器（兼容接口）
 */
uint8_t hongwai_get_3(void)
{
    return Infrared_GetLeft();
}

/**
 * @brief  读取右侧传感器（兼容接口）
 */
uint8_t hongwai_get_4(void)
{
    return Infrared_GetRight();
}
