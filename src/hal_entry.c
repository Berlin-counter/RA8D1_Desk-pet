/*********************************************************************************************************************
* 桌面猫车 - 主程序
* 
* 功能说明：
* 1. 舵机控制 - 4个舵机驱动运动
* 2. 运动控制 - 站立、前进、后退、左转、右转、跳舞等动作
* 3. 超声波传感器 - 前方障碍物检测（阈值12cm）
* 4. 红外传感器 - 四方向边缘检测（防跌落）
* 5. 屏幕显示 - 表情图片 + 传感器状态
* 6. WiFi通信 - 远程控制 + 状态上报
* 
* 运行模式：
* - 自动模式：自动避障巡逻
* - 手动模式（默认）：接收WiFi远程控制指令
* 
* 避障逻辑（自动模式）：
* - 优先级1：红外传感器（防跌落，最高优先级）
* - 优先级2：超声波传感器（避障）
* - 优先级3：正常前进
*********************************************************************************************************************/

#include "zf_common_headfile.h"
#include "servo_control.h"
#include "movement.h"
#include "sensor_ultrasonic.h"
#include "sensor_infrared.h"
#include "display.h"
#include "wifi_control.h"  // WiFi通信模块
#include "tts_functions.h"  // TTS语音合成模块（硬件UART3）

// ========== 全局变量 ==========
static uint32_t loop_count = 0;         // 主循环计数器
static uint16_t last_distance = 0;      // 上次超声波距离
static uint8_t last_ir_status = 0;      // 上次红外状态
uint8_t g_auto_mode = 0;                // 运行模式（1=自动，0=手动）- 供WiFi模块访问 - 默认手动模式待机

// 导出loop_count供WiFi模块使用（用于去重时间计算）
uint32_t Get_System_Loop_Count(void)
{
    return loop_count;
}

// 导出loop_count的指针，供WiFi模块直接访问
uint32_t* Get_System_Loop_Count_Ptr(void)
{
    return &loop_count;
}

// ========== 函数声明 ==========
static void ProcessAutoMode(void);      // 自动模式处理
static void ProcessManualMode(void);    // 手动模式处理

void hal_entry(void)
{
    // ========== 系统初始化（必须按此顺序） ==========
    init_sdram();               // 1. 初始化SDRAM
    debug_init();               // 2. 初始化调试串口
    system_delay_ms(300);       // 3. 等待外设稳定
    
    printf("\r\n========================================\r\n");
    printf("   桌面猫车 - RA8D1版本\r\n");
    printf("========================================\r\n");
    
    // ========== 模块初始化 ==========
    Servo_Init();
    move_stand();
    Ultrasonic_Init();
    Infrared_Init();
    Display_Init();
    printf("[初始化] 硬件模块加载完成\r\n");
    
    // ========== WiFi初始化 ==========
    uint8_t wifi_result = WiFi_Init();
    uint8_t tcp_result = 1;
    
    if(wifi_result == 0) {
        system_delay_ms(500);
        tcp_result = WiFi_ConnectTCP();
        if(tcp_result == 0) {
            system_delay_ms(500);
            WiFi_SubscribeTopics();
        }
    }
    
    // ========== TTS初始化 ==========
    if(wifi_result == 0) {
        dac_init();
        uart3_init();
        tts_init();
        printf("[初始化] TTS模块就绪\r\n");
    }
    
    // ========== 启动定时器 ==========
    if(tcp_result == 0) {
        R_GPT_Open(&g_timer_heartbeat_ctrl, &g_timer_heartbeat_cfg);
        R_GPT_Start(&g_timer_heartbeat_ctrl);
        printf("[初始化] 心跳定时器启动\r\n");
    }
    
    printf("========================================\r\n");
    printf("系统就绪 | 模式:%s | WiFi:%s | 云端:%s\r\n", 
           g_auto_mode ? "自动" : "手动",
           WiFi_IsConnected() ? "在线" : "离线",
           WiFi_IsTcpConnected() ? "已连接" : "离线");
    printf("========================================\r\n\r\n");
    
    // ========== 主循环 ==========
    while(1)
    {
        loop_count++;
        
        // ========== 1. 处理WiFi数据 ==========
        WiFi_ProcessData();
        
        // ========== 2. 处理TTS队列和响应 ==========
        process_tts_queue();      // 处理TTS消息队列
        process_tts_response();   // 处理TTS模块响应
        
        // ========== 3. 根据模式执行不同逻辑 ==========
        if(g_auto_mode) {
            ProcessAutoMode();  // 自动避障模式
        } else {
            ProcessManualMode();  // 手动控制模式
        }
        
        // 主循环延时
        system_delay_ms(10);
    }
}

// ========== 自动模式处理 ==========
/**
 * @brief 自动避障模式处理
 * @note 自动模式显示表情，展示机器狗状态
 */
static void ProcessAutoMode(void)
{
    // 读取传感器数据
    uint16_t distance = Ultrasonic_GetDistance();
    uint8_t ir_front = Infrared_GetFront();
    uint8_t ir_back = Infrared_GetBack();
    uint8_t ir_left = Infrared_GetLeft();
    uint8_t ir_right = Infrared_GetRight();
    
    // 避障决策（优先级：红外 > 超声波 > 正常前进）
    
    // 优先级1：红外传感器检测到边缘（防跌落）
    if(ir_front || ir_left || ir_right)
    {
        printf("[自动] 边缘检测 前:%d 左:%d 右:%d\r\n", ir_front, ir_left, ir_right);
        
        Display_ShowEmotion(EMOTION_SHY);
        move_behind();
        system_delay_ms(100);
        
        if(ir_front || ir_left) {
            Display_ShowEmotion(EMOTION_RIGHT);
            move_right_hw();
        } else {
            Display_ShowEmotion(EMOTION_LEFT);
            move_left_hw();
        }
    }
    // 优先级2：超声波检测到障碍物
    else if(distance > 0 && distance < 12)
    {
        printf("[自动] 障碍物 %dcm\r\n", distance);
        
        Display_ShowEmotion(EMOTION_NAUGHTY);
        move_behind();
        system_delay_ms(100);
        
        if(loop_count % 2 == 0) {
            Display_ShowEmotion(EMOTION_LEFT);
            move_left();
        } else {
            Display_ShowEmotion(EMOTION_RIGHT);
            move_right();
        }
    }
    // 优先级3：正常前进
    else
    {
        Display_ShowEmotion(EMOTION_FORWARD);
        move_forward();
    }
    
    // 更新屏幕显示（传感器状态）
    if(distance != last_distance || 
       (ir_front || ir_back || ir_left || ir_right) != last_ir_status)
    {
        Display_ShowSensor(distance, ir_front, ir_back, ir_left, ir_right);
        last_distance = distance;
        last_ir_status = (ir_front || ir_back || ir_left || ir_right);
    }
    
    // 特殊动作触发（每100步跳舞一次）
    if(loop_count % 100 == 0) {
        Display_ShowEmotion(EMOTION_DANCE);
        move_dance();
        system_delay_ms(500);
    }
    
    // 随机表情切换（每50步）
    if(loop_count % 50 == 0 && loop_count % 100 != 0) {
        uint8_t random_choice = (loop_count / 50) % 3;
        
        if(random_choice == 0) {
            Display_ShowEmotion((loop_count / 10) % 2 ? EMOTION_SLEEP1 : EMOTION_SLEEP2);
        }
        else if(random_choice == 1) {
            Display_ShowEmotion(EMOTION_CAT);
        }
        else {
            Display_ShowEmotion(EMOTION_LOVE);
        }
        system_delay_ms(300);
    }
}

// ========== 手动模式处理 ==========
/**
 * @brief 手动控制模式处理
 * @note 支持状态机：前进/后退/左转/右转持续执行，直到收到off指令
 *       手动模式不更新屏幕，保持最快响应速度
 */
static void ProcessManualMode(void)
{
    // 获取运动状态机当前状态
    MoveState_t move_state = WiFi_GetMoveState();
    
    // 根据状态机执行对应动作（不显示表情，不更新屏幕）
    switch(move_state) {
        case MOVE_STATE_FORWARD:
            move_forward();
            break;
        case MOVE_STATE_BACKWARD:
            move_behind();
            break;
        case MOVE_STATE_LEFT:
            move_left();
            break;
        case MOVE_STATE_RIGHT:
            move_right();
            break;
        case MOVE_STATE_IDLE:
        default:
            // 空闲状态，不执行动作
            break;
    }
    
    // 手动模式不更新屏幕，避免阻塞影响响应速度
}


