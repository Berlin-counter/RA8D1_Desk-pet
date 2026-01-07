/*********************************************************************************************************************
* 文件名称: tts_functions.h
* 功能说明: TTS语音合成功能模块头文件
********************************************************************************************************************/
#ifndef TTS_FUNCTIONS_H
#define TTS_FUNCTIONS_H

#include "zf_common_headfile.h"

// TTS功能相关定义
#define TTS_CMD_PREFIX         "tts:"
#define TTS_CMD_PREFIX_LEN     4

// 分段消息相关定义
#define MAX_SEGMENT_SIZE       50    // 每段最大字符数
#define MAX_SEGMENTS           10    // 最大段数

// TTS消息队列定义
#define TTS_QUEUE_SIZE         20    // 队列大小，最多缓存20条消息

// TTS功能相关变量 - 自定义UART3接收缓冲区
#define UART3_RX_BUF_SIZE      256   // UART3接收缓冲区大小

// TTS模块外部变量声明
extern volatile uint8_t uart3_rx_buf[];      // UART3接收缓冲区
extern volatile uint16_t uart3_rx_head;      // 接收缓冲区头指针
extern volatile uint16_t uart3_rx_tail;      // 接收缓冲区尾指针

// TTS模块相关变量声明
extern uint8_t tts_response_buffer[];        // TTS回复缓冲区
extern uint16_t tts_response_len;            // TTS回复长度
extern uint8_t tts_response_ready;           // TTS回复就绪标志
extern uint8_t tts_playing;                  // TTS播放状态：0-空闲，1-正在播放
extern uint32_t tts_response_count;          // TTS回复计数器，用于区分开始和结束回复

// TTS消息队列
typedef struct {
    char message[256];           // 消息内容
    uint16_t length;             // 消息长度
} TTSMessage;

typedef struct {
    TTSMessage messages[TTS_QUEUE_SIZE];  // 消息数组
    uint8_t head;                         // 队列头指针
    uint8_t tail;                         // 队列尾指针
    uint8_t count;                        // 队列中的消息数量
} TTSQueue;

// 分段消息处理相关结构
typedef struct {
    uint8_t current_segment;      // 当前段索引
    uint8_t total_segments;       // 总段数
    uint8_t is_complete;          // 是否接收完成
    char    message[MAX_SEGMENTS * MAX_SEGMENT_SIZE]; // 完整消息缓冲区
    uint16_t message_len;         // 完整消息长度
} SegmentedMessage;

// TTS功能函数声明
// 队列操作函数
bool tts_queue_is_empty(void);
bool tts_queue_is_full(void);
bool tts_queue_enqueue(const char* message, uint16_t length);
bool tts_queue_dequeue(char* message, uint16_t* length);
void process_tts_queue(void);

// 字符串处理函数
bool starts_with(const char* str, const char* prefix, int prefix_len);

// TTS通信函数
void send_text_to_tts(const uint8 *text, uint16 len);
void send_utf8_text_to_tts(const uint8 *utf8_text, uint16 utf8_len);
bool parse_segmented_message(const char *text, uint16_t len, char *prefix, uint8_t *current_seg, uint8_t *total_segs, char *content, uint16_t *content_len);
void process_cloud_response(const char *response, uint16_t len);
void process_tts_message(const uint8 *text, uint16 len);
void process_tts_response(void);
uint16 tts_read_data(uint8 *buffer, uint16 len);

// TTS初始化函数
void tts_init(void);

#endif // TTS_FUNCTIONS_H 