# 桌面猫车

基于瑞萨 RA8D1 的智能桌面猫宠项目，具备自动避障、远程控制、表情显示和语音合成功能。

## 功能特性

- **运动控制**：4舵机驱动，支持前进、后退、左转、右转、跳舞、打招呼等动作
- **自动避障**：超声波测距 + 四方向红外边缘检测，防止碰撞和跌落
- **表情显示**：2.0寸IPS彩屏显示12种RGB565彩色表情
- **WiFi远程控制**：通过巴法云平台实现手机/电脑远程操控
- **TTS语音合成**：支持文字转语音播报

## 硬件配置

| 模块 | 引脚 | 说明 |
|------|------|------|
| 舵机1 (左前) | PB06 | GPT9_GTIOC9A |
| 舵机2 (左后) | PB07 | GPT9_GTIOC9B |
| 舵机3 (右前) | PA11 | GPT6_GTIOC6A |
| 舵机4 (右后) | PA12 | GPT6_GTIOC6B |
| 超声波 TRIG | P400 | 触发脉冲输出 |
| 超声波 ECHO | P401 | 回波检测输入 |
| 红外前方 | P700 | 边缘检测 |
| 红外后方 | P701 | 边缘检测 |
| 红外左侧 | P702 | 边缘检测 |
| 红外右侧 | P703 | 边缘检测 |
| IPS屏幕 | SPI2 | 320×240 彩色屏 |

## 项目结构

```
src/
├── hal_entry.c          # 主程序入口
├── servo_control.c/h    # 舵机控制模块
├── movement.c/h         # 运动步态控制
├── sensor_ultrasonic.c/h # 超声波测距
├── sensor_infrared.c/h  # 红外边缘检测
├── display.c/h          # 屏幕显示模块
├── wifi_control.c/h     # WiFi通信控制
├── tts_functions.c/h    # TTS语音合成
├── timer_heartbeat.c    # 心跳定时器
├── emotion_images/      # 表情图片资源
└── utf-gbk/             # 字符编码转换
```

## 运行模式

- **手动模式（默认）**：通过WiFi接收远程控制指令
- **自动模式**：自动避障巡逻，检测到障碍物或边缘时自动规避

## 避障逻辑

1. **红外传感器**（最高优先级）：检测到边缘立即后退并转向
2. **超声波传感器**：前方障碍物距离 < 12cm 时后退转向
3. **正常前进**：无障碍时持续前进

## 远程控制主题

通过巴法云平台订阅以下主题：

| 主题 | 功能 |
|------|------|
| dogforward001 | 前进 (on/off) |
| dogback001 | 后退 (on/off) |
| dogleft001 | 左转 (on/off) |
| dogright001 | 右转 (on/off) |
| dogstand001 | 站立 |
| dogdance001 | 跳舞 |
| dogshake001 | 摇摆 |
| doghello001 | 打招呼 |
| dogmode006 | 模式切换 (on=手动, off=自动) |
| dogstop001 | 紧急停止 |
| dogvoice005 | TTS语音播放 |

## 开发环境

- **IDE**：Keil MDK 5.38
- **芯片**：瑞萨 RA8D1
- **配置工具**：Renesas FSP

## 编译烧录

1. 使用 Keil MDK 打开 `zf_ra_motherboard_demo.uvprojx`
2. 编译项目
3. 通过 J-Link 或 DAP 烧录到开发板

## 表情列表

| 表情 | 说明 |
|------|------|
| EMOTION_STAND | 站立（默认） |
| EMOTION_FORWARD | 前进 |
| EMOTION_LEFT | 左转 |
| EMOTION_RIGHT | 右转 |
| EMOTION_DANCE | 跳舞 |
| EMOTION_SLEEP1 | 睡觉1 |
| EMOTION_SLEEP2 | 睡觉2 |
| EMOTION_LOVE | 爱心 |
| EMOTION_LAZY | 懒腰 |
| EMOTION_NAUGHTY | 调皮 |
| EMOTION_SHY | 害羞 |
| EMOTION_CAT | 猫猫 |
