/*********************************************************************************************************************
* 桌面猫车 - WiFi通信控制模块
*********************************************************************************************************************/

#include "wifi_control.h"
#include "zf_device_wifi_uart.h"
#include "movement.h"
#include "display.h"
#include "tts_functions.h"  // 硬件TTS

//=============================== 内部变量 ===============================
static uint8_t g_wifi_enabled = 0;
static uint8_t g_tcp_connected = 0;
static uint8_t g_tcp_connection_active = 0;
static uint8_t g_heartbeat_miss_count = 0;  // 心跳失败计数器

static char g_bafa_send_buffer[256];
static uint8_t g_wifi_recv_buffer[1024];  // 增大到1024字节，支持多条消息
static uint16_t g_recv_data_length;

// 运动状态机（前进/后退/左转/右转）
static MoveState_t g_move_state = MOVE_STATE_IDLE;

// 消息去重：记录上次执行时间（单位：毫秒）
static uint32_t g_last_exec_time_dance = 0;
static uint32_t g_last_exec_time_shake = 0;
static uint32_t g_last_exec_time_hello = 0;
static uint32_t g_last_exec_time_stand = 0;

#define DEDUP_INTERVAL_MS  3000  // 去重时间间隔：3秒

extern uint8_t g_auto_mode;

//=============================== 内部函数声明 ===============================
static void ProcessBafaMessage(const char* message);
static void ExecuteCommand(const char* topic, const char* msg);

//=============================== 公共函数实现 ===============================

/**
 * @brief WiFi模块初始化
 */
uint8_t WiFi_Init(void)
{
    uint8_t result = wifi_uart_init(WIFI_SSID, WIFI_PASSWORD, WIFI_UART_STATION);
    
    if(result == 0) {
        g_wifi_enabled = 1;
        printf("[WiFi] 已连接 | IP:%s\r\n", wifi_uart_information.wifi_uart_local_ip);
        return 0;
    } else {
        g_wifi_enabled = 0;
        printf("[WiFi] 连接失败 (错误码:%d)\r\n", result);
        return result;
    }
}

/**
 * @brief TCP连接到巴法云服务器
 */
uint8_t WiFi_ConnectTCP(void)
{
    if(!g_wifi_enabled) {
        return 1;
    }
    
    uint8_t retry_count = 0;
    while(wifi_uart_connect_tcp_servers(BAFA_SERVER_IP, BAFA_SERVER_PORT, WIFI_UART_COMMAND))
    {
        retry_count++;
        if(retry_count >= 5) {
            printf("[云端] 连接失败\r\n");
            g_tcp_connected = 0;
            return 1;
        }
        system_delay_ms(500);
    }
    
    printf("[云端] 已连接\r\n");
    g_tcp_connected = 1;
    g_tcp_connection_active = 1;
    
    return 0;
}

/**
 * @brief 订阅巴法云主题（批量订阅）
 */
void WiFi_SubscribeTopics(void)
{
    if(!g_tcp_connected) {
        return;
    }
    
    // 第1次：8个控制类主题
    sprintf(g_bafa_send_buffer, "cmd=1&uid=%s&topic=dogforward001,dogback001,dogleft001,dogright001,dogstand001,dogdance001,dogshake001,doghello001\r\n", 
            BAFA_CLIENT_ID);
    wifi_uart_send_buffer((uint8_t*)g_bafa_send_buffer, strlen(g_bafa_send_buffer));
    system_delay_ms(200);
    
    // 第2次：5个其他主题（包括TTS）
    sprintf(g_bafa_send_buffer, "cmd=1&uid=%s&topic=dogmode006,dogstop001,dogdistance004,doginfrared004,dogvoice005\r\n", 
            BAFA_CLIENT_ID);
    wifi_uart_send_buffer((uint8_t*)g_bafa_send_buffer, strlen(g_bafa_send_buffer));
    system_delay_ms(200);
    
    printf("[云端] 主题订阅完成 (13个)\r\n");
}

/**
 * @brief 获取运动状态
 */
MoveState_t WiFi_GetMoveState(void)
{
    return g_move_state;
}

/**
 * @brief 处理WiFi接收数据
 */
void WiFi_ProcessData(void)
{
    if(!g_wifi_enabled) {
        return;
    }
    
    g_recv_data_length = wifi_uart_read_buffer(g_wifi_recv_buffer, sizeof(g_wifi_recv_buffer));
    
    if(g_recv_data_length) {
        g_wifi_recv_buffer[g_recv_data_length < sizeof(g_wifi_recv_buffer) ? 
                          g_recv_data_length : sizeof(g_wifi_recv_buffer) - 1] = '\0';
        
        // 检测心跳确认（静默处理）
        if(strstr((char *)g_wifi_recv_buffer, "cmd=0&res=1") != NULL) {
            g_tcp_connection_active = 1;
            g_tcp_connected = 1;
            g_heartbeat_miss_count = 0;
        }
        
        // 检测订阅确认（静默处理）
        if(strstr((char *)g_wifi_recv_buffer, "cmd=1&res=1") != NULL) {
            g_tcp_connection_active = 1;
            g_tcp_connected = 1;
        }
        
        // 检测发布确认（静默处理）
        if(strstr((char *)g_wifi_recv_buffer, "cmd=2&res=1") != NULL) {
            g_tcp_connection_active = 1;
            g_tcp_connected = 1;
        }
        
        // 如果数据太短，不处理业务消息
        if(g_recv_data_length < 20) {
            return;
        }
        
        // 处理可能包含多条消息的数据
        char* buffer_ptr = (char*)g_wifi_recv_buffer;
        char* ipd_start = NULL;
        
        // 循环处理所有+IPD消息
        while((ipd_start = strstr(buffer_ptr, "+IPD")) != NULL) {
            char* data_start = strchr(ipd_start, ':');
            if(data_start) {
                data_start++;  // 跳过':'
                
                // 查找下一个+IPD或字符串结束
                char* next_ipd = strstr(data_start, "+IPD");
                char saved_char = '\0';
                
                if(next_ipd) {
                    // 临时截断字符串
                    saved_char = *next_ipd;
                    *next_ipd = '\0';
                }
                
                // 处理这条消息
                if(data_start && data_start[0] != '\0' && strlen(data_start) >= 2) {
                    if(strstr(data_start, "cmd=") || strstr(data_start, "topic=")) {
                        ProcessBafaMessage(data_start);
                    }
                }
                
                // 恢复字符串
                if(next_ipd) {
                    *next_ipd = saved_char;
                    buffer_ptr = next_ipd;  // 移动到下一条消息
                } else {
                    break;  // 没有更多消息了
                }
            } else {
                break;  // 格式错误，退出
            }
        }
    }
}

/**
 * @brief 发送心跳包
 */
void WiFi_SendHeartbeat(void)
{
    if(!g_tcp_connected) {
        return;  // 静默：TCP未连接
    }
    
    // 巴法云心跳格式：ping\r\n（官方文档推荐）
    sprintf(g_bafa_send_buffer, "ping\r\n");
    wifi_uart_send_buffer((uint8_t*)g_bafa_send_buffer, strlen(g_bafa_send_buffer));
    // 静默：不打印心跳发送信息
}

/**
 * @brief 检查TCP连接状态并重连
 * @return 1=刚重连成功, 0=正常检查或重连失败
 * @note 连续5次（50秒）无响应才判定为真正断连
 */
uint8_t WiFi_CheckConnection(void)
{
    if(!g_wifi_enabled) {
        return 0;
    }
    
    // 检查TCP连接状态
    if(!g_tcp_connection_active) {
        // 无响应，计数+1
        g_heartbeat_miss_count++;
        
        // 连续5次（50秒）无响应才判定断连
        if(g_heartbeat_miss_count >= 5) {
            printf("[云端] 连续%d次无响应，开始重连...\r\n", g_heartbeat_miss_count);
            
            wifi_uart_disconnect_link();
            system_delay_ms(100);
            
            if(!wifi_uart_connect_tcp_servers(BAFA_SERVER_IP, BAFA_SERVER_PORT, WIFI_UART_COMMAND)) {
                g_tcp_connected = 1;
                g_tcp_connection_active = 1;
                g_heartbeat_miss_count = 0;  // 重连成功，清零计数
                printf("[云端] 重连成功\r\n");
                
                system_delay_ms(1000);  // 等待1秒让服务器准备好
                WiFi_SubscribeTopics();
                
                return 1;
            } else {
                g_tcp_connected = 0;
                g_tcp_connection_active = 0;
                // 重连失败，不清零计数，下次继续尝试
                printf("[云端] 重连失败\r\n");
                return 0;
            }
        }
    } else {
        // 有响应，清零计数
        g_heartbeat_miss_count = 0;
        g_tcp_connection_active = 0;  // 清零标志等待下次确认
    }
    
    return 0;
}

/**
 * @brief 获取WiFi连接状态
 */
uint8_t WiFi_IsConnected(void)
{
    return g_wifi_enabled;
}

/**
 * @brief 获取TCP连接状态
 */
uint8_t WiFi_IsTcpConnected(void)
{
    return g_tcp_connected;
}

/**
 * @brief 上报传感器状态
 */
void WiFi_ReportSensorStatus(uint16_t distance, uint8_t ir_status)
{
    if(!g_tcp_connected) {
        return;
    }
    
    // 上报超声波距离
    sprintf(g_bafa_send_buffer, "cmd=2&uid=%s&topic=dogdistance004/up&msg=%d\r\n", 
            BAFA_CLIENT_ID, distance);
    wifi_uart_send_buffer((uint8_t*)g_bafa_send_buffer, strlen(g_bafa_send_buffer));
    
    // 上报红外状态
    uint8_t ir_front = (ir_status >> 0) & 0x01;
    uint8_t ir_back = (ir_status >> 1) & 0x01;
    uint8_t ir_left = (ir_status >> 2) & 0x01;
    uint8_t ir_right = (ir_status >> 3) & 0x01;
    
    sprintf(g_bafa_send_buffer, "cmd=2&uid=%s&topic=doginfrared004/up&msg={\"f\":%d,\"b\":%d,\"l\":%d,\"r\":%d}\r\n", 
            BAFA_CLIENT_ID, ir_front, ir_back, ir_left, ir_right);
    wifi_uart_send_buffer((uint8_t*)g_bafa_send_buffer, strlen(g_bafa_send_buffer));
}

//=============================== 内部函数实现 ===============================

/**
 * @brief 处理巴法云消息
 */
static void ProcessBafaMessage(const char* message)
{
    if (!message || message[0] == '\0' || strlen(message) < 2) {
        return;
    }
    
    if (strstr(message, "cmd=0") || strstr(message, "cmd=2&res=")) {
        g_tcp_connection_active = 1;
        g_tcp_connected = 1;
        return;
    }
    
    if (strstr(message, "cmd=2&uid=") && strstr(message, BAFA_CLIENT_ID)) {
        char* msg_part = strstr(message, "&msg=");
        if (msg_part) {
            char msg_value[128] = {0};
            sscanf(msg_part + 5, "%127[^&\r\n]", msg_value);
            
            char* topic_part = strstr(message, "&topic=");
            if (topic_part) {
                char topic_name[32] = {0};
                sscanf(topic_part + 7, "%31[^&]", topic_name);
                
                ExecuteCommand(topic_name, msg_value);
            }
        }
    }
}

/**
 * @brief 执行指令
 * @note 前进/后退/左转/右转：状态机模式（on持续，off停止）
 *       其他动作：单次执行模式（on执行一次，带去重）
 */
static void ExecuteCommand(const char* topic, const char* msg)
{
    // 获取当前真实时间
    extern uint32_t* Get_System_Loop_Count_Ptr(void);
    static uint32_t* p_loop_count = NULL;
    if(p_loop_count == NULL) {
        p_loop_count = Get_System_Loop_Count_Ptr();
    }
    uint32_t current_time = (*p_loop_count) * 10;
    
    // ========== 前进（状态机模式） ==========
    if(strcmp(topic, "dogforward001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            g_move_state = MOVE_STATE_FORWARD;
            printf("[手动] 前进\r\n");
        } else if(strcmp(msg, "off") == 0) {
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[手动] 停止\r\n");
        }
    }
    // ========== 后退（状态机模式） ==========
    else if(strcmp(topic, "dogback001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            g_move_state = MOVE_STATE_BACKWARD;
            printf("[手动] 后退\r\n");
        } else if(strcmp(msg, "off") == 0) {
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[手动] 停止\r\n");
        }
    }
    // ========== 左转（状态机模式） ==========
    else if(strcmp(topic, "dogleft001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            g_move_state = MOVE_STATE_LEFT;
            printf("[手动] 左转\r\n");
        } else if(strcmp(msg, "off") == 0) {
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[手动] 停止\r\n");
        }
    }
    // ========== 右转（状态机模式） ==========
    else if(strcmp(topic, "dogright001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            g_move_state = MOVE_STATE_RIGHT;
            printf("[手动] 右转\r\n");
        } else if(strcmp(msg, "off") == 0) {
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[手动] 停止\r\n");
        }
    }
    // ========== 站立（单次执行，带去重） ==========
    else if(strcmp(topic, "dogstand001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            if(current_time - g_last_exec_time_stand < DEDUP_INTERVAL_MS) {
                return;
            }
            g_last_exec_time_stand = current_time;
            
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[手动] 站立\r\n");
        }
    }
    // ========== 跳舞（单次执行，带去重） ==========
    else if(strcmp(topic, "dogdance001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            if(current_time - g_last_exec_time_dance < DEDUP_INTERVAL_MS) {
                return;
            }
            g_last_exec_time_dance = current_time;
            
            g_move_state = MOVE_STATE_IDLE;
            move_dance();
            printf("[手动] 跳舞\r\n");
        }
    }
    // ========== 摇摆（单次执行，带去重） ==========
    else if(strcmp(topic, "dogshake001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            if(current_time - g_last_exec_time_shake < DEDUP_INTERVAL_MS) {
                return;
            }
            g_last_exec_time_shake = current_time;
            
            g_move_state = MOVE_STATE_IDLE;
            move_shake_zuoyou();
            printf("[手动] 摇摆\r\n");
        }
    }
    // ========== 打招呼（单次执行，带去重） ==========
    else if(strcmp(topic, "doghello001") == 0) {
        if(strcmp(msg, "on") == 0 && g_auto_mode == 0) {
            if(current_time - g_last_exec_time_hello < DEDUP_INTERVAL_MS) {
                return;
            }
            g_last_exec_time_hello = current_time;
            
            g_move_state = MOVE_STATE_IDLE;
            move_hello();
            printf("[手动] 打招呼\r\n");
        }
    }
    // ========== 模式切换（不去重） ==========
    else if(strcmp(topic, "dogmode006") == 0) {
        if(strcmp(msg, "on") == 0) {
            g_auto_mode = 0;
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            printf("[模式] 手动模式\r\n");
        } else if(strcmp(msg, "off") == 0) {
            g_auto_mode = 1;
            g_move_state = MOVE_STATE_IDLE;
            printf("[模式] 自动模式\r\n");
        }
    }
    // ========== 紧急停止（不去重） ==========
    else if(strcmp(topic, "dogstop001") == 0) {
        if(strcmp(msg, "on") == 0) {
            g_move_state = MOVE_STATE_IDLE;
            move_stand();
            g_auto_mode = 0;
            printf("[紧急] 停止\r\n");
        }
    }
    // ========== TTS语音播放（不去重） ==========
    else if(strcmp(topic, "dogvoice005") == 0) {
        printf("[TTS] %s\r\n", msg);
        send_utf8_text_to_tts((const uint8*)msg, strlen(msg));
    }
}
