#ifndef CODE_TTS_CTRL_H_
#define CODE_TTS_CTRL_H_

#include "zf_common_headfile.h"

// 讯飞TTS服务器配置
// 注意：虽然官方文档说使用wss://，但逐飞WiFi模块不支持SSL
// 实际使用端口80的普通WebSocket连接（ws://），讯飞服务器在80端口也提供服务
#define TTS_TARGET_IP           "tts-api.xfyun.cn"
#define TTS_TARGET_PORT         "80"
#define TTS_DOMAIN              "wss://tts-api.xfyun.cn/v2/tts"

// 讯飞API配置（与ASR共用）
#define TTS_WIFI_SSID           "Xiaomao"                                   // WiFi名称
#define TTS_WIFI_PASSWORD       "aa112233"                                  // WiFi密码

#define TTS_APPID               "d3b255c1"                                  // 讯飞APPID
#define TTS_APISecret           "MjRhOGY0MDY0NmRjZjk5M2I0NzIxOWZk"          // 讯飞APISecret
#define TTS_APIKey              "b5fee896c197693f09d44a86c3bd9880"          // 讯飞APIKey

// TTS参数配置
#define TTS_VOICE               "aisjiuxu"      // 音色：aisjiuxu=男声（浑厚），xiaoyan=女声（温柔）
#define TTS_SPEED               50              // 语速：0-100，默认50
#define TTS_VOLUME              80              // 音量：0-100，默认50
#define TTS_PITCH               50              // 音调：0-100，默认50

#endif /* CODE_TTS_CTRL_H_ */
