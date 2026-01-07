#ifndef CODE_ASR_CTRL_H_
#define CODE_ASR_CTRL_H_

#include "zf_common_headfile.h"

#define ASR_TARGET_IP           "ws-api.xfyun.cn"
#define ASR_TARGET_PORT         "80"
#define ASR_DOMAIN              "wss://ws-api.xfyun.cn/v2/iat"
#define ASR_BUTTON              KEY4
#define ASR_PIT                 &g_timer1

#define ASR_WIFI_SSID           "xxx"                         // wifi名称 wifi需要是2.4G频率
#define ASR_WIFI_PASSWORD       "xxx"                            // wifi密码

#define ASR_APIID               "xxx"                              // 讯飞的id
#define ASR_APISecret           "xxx"      // 讯飞的Secret
#define ASR_APIKey              "xxx"      // 讯飞的Key

extern uint16 label_text_id;											// 创建一个文本标签ID
extern uint16 label_out_id;											// 创建一个文本标签ID

#endif /* CODE_ASR_CTRL_H_ */
