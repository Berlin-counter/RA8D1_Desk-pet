#ifndef _WIFI_CONTROL_H_
#define _WIFI_CONTROL_H_

#include "zf_common_headfile.h"

//=============================== 配置定义 ===============================
// WiFi配置
#define WIFI_SSID           "Xiaomao"
#define WIFI_PASSWORD       "aa112233"

// 巴法云配置
#define BAFA_SERVER_IP      "bemfa.com"
#define BAFA_SERVER_PORT    "8344"
#define BAFA_CLIENT_ID      "2392e0538380409ca28f82add67b0268"

//=============================== 类型定义 ===============================
// 运动状态机（用于持续运动控制）
typedef enum {
    MOVE_STATE_IDLE = 0,     // 空闲（站立）
    MOVE_STATE_FORWARD,      // 持续前进
    MOVE_STATE_BACKWARD,     // 持续后退
    MOVE_STATE_LEFT,         // 持续左转
    MOVE_STATE_RIGHT         // 持续右转
} MoveState_t;

//=============================== 函数声明 ===============================

/**
 * @brief WiFi模块初始化
 * @return 0-成功，非0-失败
 */
uint8_t WiFi_Init(void);

/**
 * @brief TCP连接到巴法云服务器
 * @return 0-成功，非0-失败
 */
uint8_t WiFi_ConnectTCP(void);

/**
 * @brief 订阅巴法云主题
 */
void WiFi_SubscribeTopics(void);

/**
 * @brief 处理WiFi接收数据（主循环中调用）
 */
void WiFi_ProcessData(void);

/**
 * @brief 发送心跳包（主循环中定期调用）
 */
void WiFi_SendHeartbeat(void);

/**
 * @brief 检查TCP连接状态并重连（定时器中调用）
 * @return 1-刚重连成功，0-正常检查或重连失败
 */
uint8_t WiFi_CheckConnection(void);

/**
 * @brief 获取WiFi连接状态
 * @return 1-已连接，0-未连接
 */
uint8_t WiFi_IsConnected(void);

/**
 * @brief 获取TCP连接状态
 * @return 1-已连接，0-未连接
 */
uint8_t WiFi_IsTcpConnected(void);

/**
 * @brief 获取运动状态机当前状态
 * @return 当前运动状态
 */
MoveState_t WiFi_GetMoveState(void);

/**
 * @brief 上报传感器状态到巴法云（阶段3实现）
 * @param distance 超声波距离
 * @param ir_status 红外状态（4位）
 */
void WiFi_ReportSensorStatus(uint16_t distance, uint8_t ir_status);

#endif  // _WIFI_CONTROL_H_
