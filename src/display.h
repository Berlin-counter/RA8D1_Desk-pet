/*********************************************************************************************************************
* 桌面猫车 - 屏幕显示模块
* 
* 功能说明：
* 1. 封装IPS200PRO屏幕显示功能
* 2. 显示表情图片（12种RGB565彩色表情）
* 3. 显示传感器数据（超声波+红外）
* 
* 硬件配置：
* - 屏幕型号：2.0寸IPS200PRO彩色屏幕
* - 接口：SPI2 (30MHz)
* - 分辨率：320×240（横屏模式，全屏显示）
* - 方向：横屏180°旋转（IPS200PRO_CROSSWISE_180）
* - 布局：上方表情图片（320×180）+ 下方传感器状态（320×60）
* - 引脚：PA02(DC), PA03(MOSI), PA04(SCK), PA05(CS), PA06(RST)
*********************************************************************************************************************/

#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "zf_common_headfile.h"

// ========== 颜色定义 ==========
// RGB888转RGB565宏（逐飞库提供）
#define COLOR_WHITE     IPS200PRO_RGB888_TO_RGB565(255, 255, 255)  // 白色
#define COLOR_BLACK     IPS200PRO_RGB888_TO_RGB565(0, 0, 0)        // 黑色
#define COLOR_RED       IPS200PRO_RGB888_TO_RGB565(255, 0, 0)      // 红色
#define COLOR_GREEN     IPS200PRO_RGB888_TO_RGB565(0, 255, 0)      // 绿色
#define COLOR_BLUE      IPS200PRO_RGB888_TO_RGB565(0, 0, 255)      // 蓝色
#define COLOR_YELLOW    IPS200PRO_RGB888_TO_RGB565(255, 255, 0)    // 黄色
#define COLOR_ORANGE    IPS200PRO_RGB888_TO_RGB565(255, 128, 0)    // 橙色
#define COLOR_CYAN      IPS200PRO_RGB888_TO_RGB565(0, 255, 255)    // 青色
#define COLOR_MAGENTA   IPS200PRO_RGB888_TO_RGB565(255, 0, 255)    // 洋红
#define COLOR_GRAY      IPS200PRO_RGB888_TO_RGB565(128, 128, 128)  // 灰色

// ========== 表情类型定义 ==========
typedef enum {
    EMOTION_STAND = 0,      // 站立表情（默认）
    EMOTION_FORWARD,        // 前进表情
    EMOTION_LEFT,           // 左转表情
    EMOTION_RIGHT,          // 右转表情
    EMOTION_DANCE,          // 跳舞/开心表情
    EMOTION_SLEEP1,         // 普通睡觉表情
    EMOTION_LOVE,           // 爱心表情
    EMOTION_SLEEP2,         // 睡觉表情2
    EMOTION_LAZY,           // 懒腰表情
    EMOTION_NAUGHTY,        // 调皮表情
    EMOTION_SHY,            // 害羞表情
    EMOTION_CAT,            // 猫猫表情
    EMOTION_COUNT           // 表情总数（12种）
} emotion_type_t;

// ========== 显示区域ID ==========
// 用于快速更新特定区域
extern uint16 g_page_main;          // 主页面ID
extern uint16 g_image_emotion;      // 表情图片控件ID
extern uint16 g_label_sensor;       // 传感器数据ID

// 以下变量已废弃（保留用于兼容性）
extern uint16 g_label_happiness;    // 快乐值标签ID（已废弃）
extern uint16 g_label_stamina;      // 体力值标签ID（已废弃）

// ========== 函数声明 ==========

/**
 * @brief 初始化屏幕显示模块
 * @return 无
 * @note 必须在系统初始化后调用
 */
void Display_Init(void);

/**
 * @brief 显示快乐值（已废弃）
 * @param happiness 快乐值（0-100）
 * @return 无
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowHappiness(uint8_t happiness);

/**
 * @brief 显示体力值（已废弃）
 * @param stamina 体力值（0-100）
 * @return 无
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowStamina(uint8_t stamina);

/**
 * @brief 同时显示快乐值和体力值（已废弃）
 * @param happiness 快乐值（0-100）
 * @param stamina 体力值（0-100）
 * @return 无
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowStatus(uint8_t happiness, uint8_t stamina);

/**
 * @brief 显示表情（使用RGB565彩色图片）
 * @param emotion 表情类型（见emotion_type_t枚举）
 * @return 无
 * @note 显示320×180的RGB565格式彩色表情图片
 */
void Display_ShowEmotion(emotion_type_t emotion);

/**
 * @brief 显示传感器数据
 * @param distance 超声波距离（cm）
 * @param ir_front 前方红外（0=正常/1=边缘）
 * @param ir_back 后方红外（0=正常/1=边缘）
 * @param ir_left 左侧红外（0=正常/1=边缘）
 * @param ir_right 右侧红外（0=正常/1=边缘）
 * @return 无
 * @note 显示在屏幕下方320×60区域，危险时文字变红色
 */
void Display_ShowSensor(uint16_t distance, uint8_t ir_front, uint8_t ir_back, 
                        uint8_t ir_left, uint8_t ir_right);

/**
 * @brief 清空屏幕
 * @return 无
 */
void Display_Clear(void);

/**
 * @brief 显示欢迎界面
 * @return 无
 */
void Display_ShowWelcome(void);

/**
 * @brief 获取快乐值对应的颜色（已废弃 - 保留用于兼容性）
 * @param happiness 快乐值（0-100）
 * @return RGB565颜色值
 * @deprecated 此功能已不再使用
 */
uint16_t Display_GetHappinessColor(uint8_t happiness);

/**
 * @brief 获取体力值对应的颜色（已废弃 - 保留用于兼容性）
 * @param stamina 体力值（0-100）
 * @return RGB565颜色值
 * @deprecated 此功能已不再使用
 */
uint16_t Display_GetStaminaColor(uint8_t stamina);

#endif  // __DISPLAY_H


