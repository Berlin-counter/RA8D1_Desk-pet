/*********************************************************************************************************************
* 桌面猫车 - 屏幕显示模块实现
*********************************************************************************************************************/

#include "display.h"

// 包含表情图片数据
#include "emotion_images/emotion_stand.h"
#include "emotion_images/emotion_forward.h"
#include "emotion_images/emotion_left.h"
#include "emotion_images/emotion_right.h"
#include "emotion_images/emotion_dance.h"
#include "emotion_images/emotion_sleep1.h"
#include "emotion_images/emotion_love.h"
#include "emotion_images/emotion_sleep2.h"
#include "emotion_images/emotion_lazy.h"
#include "emotion_images/emotion_naughty.h"
#include "emotion_images/emotion_shy.h"
#include "emotion_images/emotion_cat.h"

// ========== 全局变量 ==========
uint16 g_page_main = 0;             // 主页面ID
uint16 g_image_emotion = 0;         // 表情图片控件ID
uint16 g_label_sensor = 0;          // 传感器数据ID

// 以下变量已废弃（保留用于兼容性）
uint16 g_label_happiness = 0;       // 快乐值标签ID（已废弃）
uint16 g_label_stamina = 0;         // 体力值标签ID（已废弃）

// 表情名称（用于调试）
static const char* emotion_names[EMOTION_COUNT] = {
    "站立", "前进", "左转", "右转", "跳舞",
    "睡觉1", "爱心", "睡觉2", "懒腰", "调皮",
    "害羞", "猫猫"
};

// 表情图片数据指针数组（RGB565格式，320×180）
static const uint16_t* emotion_images[EMOTION_COUNT] = {
    emotion_stand,      // 站立
    emotion_forward,    // 前进
    emotion_left,       // 左转
    emotion_right,      // 右转
    emotion_dance,      // 跳舞
    emotion_sleep1,     // 睡觉1
    emotion_love,       // 爱心
    emotion_sleep2,     // 睡觉2
    emotion_lazy,       // 懒腰
    emotion_naughty,    // 调皮
    emotion_shy,        // 害羞
    emotion_cat         // 猫猫
};

/**
 * @brief 初始化屏幕显示模块
 */
void Display_Init(void)
{
    printf("[Display] 开始初始化屏幕...\r\n");
    
    // 1. 初始化IPS200PRO屏幕
    // 参数：NULL（无标题栏）, IPS200PRO_TITLE_BOTTOM（标题在底部）, 0（标题栏高度为0，即无标题栏）
    ips200pro_init(NULL, IPS200PRO_TITLE_BOTTOM, 0);
    
    // 2. 设置横屏模式（180度旋转，适配主板安装方向）
    ips200pro_set_direction(IPS200PRO_CROSSWISE_180);
    printf("[Display] 屏幕方向：横屏180°（320×240全屏）\r\n");
    
    // 3. 设置背光最亮
    ips200pro_set_backlight(255);
    
    // 4. 创建主页面（无标题栏，充分利用空间）
    g_page_main = ips200pro_page_create("");  // 空标题
    printf("[Display] 主页面ID：%d\r\n", g_page_main);
    
    // 5. 创建显示控件
    // 布局设计（横屏320×240，简洁版）：
    // +----------------------------------+
    // |                                  |
    // |        表情显示区域               |
    // |        (320×180)                 |
    // |                                  |
    // +----------------------------------+
    // |   传感器状态区域 (320×60)         |
    // +----------------------------------+
    
    // 表情图片控件（上方，320×180，全宽）
    g_image_emotion = ips200pro_image_create(0, 0, 320, 180);
    
    // 传感器数据标签（下方，320×60，全宽）
    g_label_sensor = ips200pro_label_create(0, 180, 320, 60);
    
    // 快乐值和体力值标签已废弃（不再使用）
    g_label_happiness = 0;
    g_label_stamina = 0;
    
    printf("[Display] 控件创建完成\r\n");
    printf("[Display]   - 表情图片ID：%d\r\n", g_image_emotion);
    printf("[Display]   - 传感器ID：%d\r\n", g_label_sensor);
    
    // 6. 显示欢迎界面
    Display_ShowWelcome();
    
    printf("[Display] 屏幕初始化完成！\r\n");
}

/**
 * @brief 显示快乐值（已废弃 - 保留用于兼容性）
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowHappiness(uint8_t happiness)
{
    // 功能已废弃，不执行任何操作
    (void)happiness;  // 避免未使用参数警告
}

/**
 * @brief 显示体力值（已废弃 - 保留用于兼容性）
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowStamina(uint8_t stamina)
{
    // 功能已废弃，不执行任何操作
    (void)stamina;  // 避免未使用参数警告
}

/**
 * @brief 同时显示快乐值和体力值（已废弃 - 保留用于兼容性）
 * @deprecated 此功能已不再使用，调用无效
 */
void Display_ShowStatus(uint8_t happiness, uint8_t stamina)
{
    // 功能已废弃，不执行任何操作
    (void)happiness;
    (void)stamina;
}

/**
 * @brief 显示表情（使用真实图片）
 */
void Display_ShowEmotion(emotion_type_t emotion)
{
    // 检查范围
    if(emotion >= EMOTION_COUNT) {
        emotion = EMOTION_STAND;  // 默认站立
    }
    
    // 显示RGB565图片（320×180）
    // 使用逐飞库的ips200pro_image_display()函数
    // 参数：image_id, image_data, width, height, image_type, threshold
    ips200pro_image_display(g_image_emotion, 
                           emotion_images[emotion], 
                           320, 180, 
                           IMAGE_RGB565, 
                           0);
    
    printf("[Display] 显示表情: %s\r\n", emotion_names[emotion]);
}

/**
 * @brief 显示传感器数据
 */
void Display_ShowSensor(uint16_t distance, uint8_t ir_front, uint8_t ir_back, 
                        uint8_t ir_left, uint8_t ir_right)
{
    // 显示传感器数据（简洁格式）
    ips200pro_label_printf(g_label_sensor, 
        "超声:%dcm  红外:%d%d%d%d\n"
        "状态:",
        distance,
        ir_front, ir_back, ir_left, ir_right
    );
    
    // 检测危险状态
    uint8_t has_danger = 0;
    if(ir_front || ir_back || ir_left || ir_right) {
        has_danger = 1;
        ips200pro_label_printf(g_label_sensor, 
            "超声:%dcm  红外:%d%d%d%d\n"
            "状态:边缘检测!",
            distance,
            ir_front, ir_back, ir_left, ir_right
        );
    } else if(distance > 0 && distance < 15) {
        has_danger = 1;
        ips200pro_label_printf(g_label_sensor, 
            "超声:%dcm  红外:%d%d%d%d\n"
            "状态:障碍物!",
            distance,
            ir_front, ir_back, ir_left, ir_right
        );
    } else {
        ips200pro_label_printf(g_label_sensor, 
            "超声:%dcm  红外:%d%d%d%d\n"
            "状态:正常",
            distance,
            ir_front, ir_back, ir_left, ir_right
        );
    }
    
    // 根据危险状态设置颜色
    if(has_danger) {
        ips200pro_set_color(g_label_sensor, COLOR_FOREGROUND, COLOR_RED);
    } else {
        ips200pro_set_color(g_label_sensor, COLOR_FOREGROUND, COLOR_GREEN);
    }
}

/**
 * @brief 清空屏幕
 */
void Display_Clear(void)
{
    // 清空图片（显示空图片）
    ips200pro_image_display(g_image_emotion, NULL, 0, 0, IMAGE_NULL, 0);
    
    // 清空传感器标签
    ips200pro_label_printf(g_label_sensor, "");
}

/**
 * @brief 显示欢迎界面
 */
void Display_ShowWelcome(void)
{
    // 显示站立表情
    Display_ShowEmotion(EMOTION_STAND);
    
    // 传感器区域 - 黑色背景（下方，320×60）
    ips200pro_set_color(g_label_sensor, COLOR_BACKGROUND, COLOR_BLACK);
    ips200pro_label_printf(g_label_sensor, 
        "超声:-- 红外:----  状态:等待"
    );
    ips200pro_set_color(g_label_sensor, COLOR_FOREGROUND, COLOR_GREEN);
}

/**
 * @brief 获取快乐值对应的颜色
 */
uint16_t Display_GetHappinessColor(uint8_t happiness)
{
    // 根据快乐值返回不同颜色
    if(happiness >= 80) {
        return COLOR_GREEN;     // 80-100：绿色（很开心）
    } else if(happiness >= 60) {
        return COLOR_YELLOW;    // 60-79：黄色（开心）
    } else if(happiness >= 40) {
        return COLOR_ORANGE;    // 40-59：橙色（一般）
    } else if(happiness >= 20) {
        return COLOR_RED;       // 20-39：红色（不开心）
    } else {
        return COLOR_MAGENTA;   // 0-19：洋红（很不开心）
    }
}

/**
 * @brief 获取体力值对应的颜色
 */
uint16_t Display_GetStaminaColor(uint8_t stamina)
{
    // 根据体力值返回不同颜色
    if(stamina >= 80) {
        return COLOR_GREEN;     // 80-100：绿色（精力充沛）
    } else if(stamina >= 60) {
        return COLOR_CYAN;      // 60-79：青色（良好）
    } else if(stamina >= 40) {
        return COLOR_YELLOW;    // 40-59：黄色（一般）
    } else if(stamina >= 20) {
        return COLOR_ORANGE;    // 20-39：橙色（疲劳）
    } else {
        return COLOR_RED;       // 0-19：红色（非常疲劳）
    }
}


