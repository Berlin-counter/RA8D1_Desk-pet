/*********************************************************************************************************************
* 桌面猫车 - 定时器心跳模块
* 
* 功能说明：
* 使用 GPT 定时器实现心跳和连接检查
* - 每 10 秒检查一次连接
* - 每 30 秒发送一次心跳
*********************************************************************************************************************/

#include "zf_common_headfile.h"
#include "wifi_control.h"

/**
 * @brief GPT 定时器回调函数（用于心跳和连接检查）
 * @param p_args 定时器参数
 * @note 在 FSP 中配置 GPT 定时器，周期为 10 秒
 *       每 10 秒触发一次，用于：
 *       - 每 1 次（10秒）检查一次连接
 *       - 每 3 次（30秒）发送一次心跳
 *       - 重连成功后重置counter，保证心跳时序正确
 */
void gpt_heartbeat_callback(timer_callback_args_t *p_args)
{
    if(p_args->event == TIMER_EVENT_CYCLE_END)
    {
        static uint8_t counter = 0;
        counter++;
        
        // 每 10 秒检查一次连接
        uint8_t reconnected = WiFi_CheckConnection();
        
        // 如果刚重连成功，重置counter，开始新的心跳周期
        if(reconnected) {
            counter = 0;
        }
        
        // 每 30 秒发送一次心跳（counter = 3）
        if(counter >= 3) {
            counter = 0;
            WiFi_SendHeartbeat();
        }
    }
}
