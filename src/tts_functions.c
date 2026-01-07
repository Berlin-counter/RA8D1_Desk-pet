/*********************************************************************************************************************
* 文件名称: tts_functions.c
* 功能说明: TTS语音合成功能模块
********************************************************************************************************************/
#include "zf_common_headfile.h"
#include "tts_functions.h"
#include "utf-gbk/Utf8ToGbk.h"  // 添加UTF-8转GB2312的头文件

// TTS功能相关变量
uint8_t tts_response_buffer[256]; // TTS回复缓冲区
uint16_t tts_response_len = 0;    // TTS回复长度
uint8_t tts_response_ready = 0;   // TTS回复就绪标志
uint8_t tts_playing = 0;          // TTS播放状态：0-空闲，1-正在播放
uint32_t tts_response_count = 0;  // TTS回复计数器，用于区分开始和结束回复

// TTS消息队列
TTSQueue tts_queue = {0};        // TTS消息队列

// 分段消息处理相关变量
SegmentedMessage incoming_tts_message = {0}; // 接收到的TTS消息

// TTS消息队列操作函数
bool tts_queue_is_empty(void) {
    return tts_queue.count == 0;
}

bool tts_queue_is_full(void) {
    return tts_queue.count >= TTS_QUEUE_SIZE;
}

// 添加消息到队列
bool tts_queue_enqueue(const char* message, uint16_t length) {
    if (tts_queue_is_full() || length >= sizeof(tts_queue.messages[0].message)) {
        return false;
    }
    
    memset(tts_queue.messages[tts_queue.tail].message, 0, sizeof(tts_queue.messages[0].message));
    memcpy(tts_queue.messages[tts_queue.tail].message, message, length);
    tts_queue.messages[tts_queue.tail].length = length;
    
    tts_queue.tail = (tts_queue.tail + 1) % TTS_QUEUE_SIZE;
    tts_queue.count++;
    
    return true;
}

// 从队列获取消息
bool tts_queue_dequeue(char* message, uint16_t* length) {
    if (tts_queue_is_empty()) {
        return false;
    }
    
    memcpy(message, tts_queue.messages[tts_queue.head].message, tts_queue.messages[tts_queue.head].length);
    *length = tts_queue.messages[tts_queue.head].length;
    
    tts_queue.head = (tts_queue.head + 1) % TTS_QUEUE_SIZE;
    tts_queue.count--;
    
    return true;
}

// 处理TTS队列
void process_tts_queue(void) {
    if (!tts_playing && !tts_queue_is_empty()) {
        char message[256];
        uint16_t length;
        
        if (tts_queue_dequeue(message, &length)) {
            send_utf8_text_to_tts((uint8*)message, length);
        }
    }
}

// 检查字符串是否以指定前缀开始
bool starts_with(const char* str, const char* prefix, int prefix_len) {
    for (int i = 0; i < prefix_len; i++) {
        if (str[i] != prefix[i]) {
            return false;
        }
    }
    return true;
}

// 发送文本到TTS模块
void send_text_to_tts(const uint8 *text, uint16 len) 
{
    uart3_write_buffer(text, len);
    tts_playing = 1;
    tts_response_count = 0;
}

// 发送UTF-8文本到TTS模块（转换为GB2312编码）
void send_utf8_text_to_tts(const uint8 *utf8_text, uint16 utf8_len) 
{
    uint8 gb2312_text[256];
    int gb2312_len = 0;
    
    SwitchToGbk(utf8_text, utf8_len, gb2312_text, &gb2312_len);
    
    if (gb2312_len > 0 && gb2312_len < 255) {
        gb2312_text[gb2312_len] = 0x00;
        gb2312_len++;
    }
    
    send_text_to_tts(gb2312_text, gb2312_len);
}

// 解析分段消息格式 tts(m|n):文本内容
bool parse_segmented_message(const char *text, uint16_t len, char *prefix, uint8_t *current_seg, uint8_t *total_segs, char *content, uint16_t *content_len)
{
    if (len < 8) {
        return false;
    }
    
    int prefix_len = 0;
    while (prefix_len < len && text[prefix_len] != '(' && prefix_len < 10) {
        prefix[prefix_len] = text[prefix_len];
        prefix_len++;
    }
    prefix[prefix_len] = '\0';
    
    if (prefix_len >= len || text[prefix_len] != '(') {
        return false;
    }
    
    int pos = prefix_len + 1;
    char num_buf[4] = {0};
    int num_pos = 0;
    
    while (pos < len && text[pos] != '|' && num_pos < 3) {
        num_buf[num_pos++] = text[pos++];
    }
    num_buf[num_pos] = '\0';
    *current_seg = atoi(num_buf);
    
    if (pos >= len || text[pos] != '|') {
        return false;
    }
    pos++;
    
    num_pos = 0;
    memset(num_buf, 0, sizeof(num_buf));
    while (pos < len && text[pos] != ')' && num_pos < 3) {
        num_buf[num_pos++] = text[pos++];
    }
    num_buf[num_pos] = '\0';
    *total_segs = atoi(num_buf);
    
    if (pos >= len || text[pos] != ')') {
        return false;
    }
    pos++;
    
    if (pos >= len || text[pos] != ':') {
        return false;
    }
    pos++;
    
    *content_len = len - pos;
    memcpy(content, &text[pos], *content_len);
    content[*content_len] = '\0';
    
    return true;
}

// 处理巴法云回复的消息
void process_cloud_response(const char *response, uint16_t len)
{
    const char* msg_part = strstr(response, "msg=");
    if (msg_part == NULL) {
        return;
    }
    
    msg_part += 4;
    
    const char* msg_end = strstr(msg_part, "&");
    if (msg_end == NULL) {
        msg_end = msg_part + strlen(msg_part);
    }
    
    size_t msg_len = msg_end - msg_part;
    char temp_response[256];
    if (msg_len < sizeof(temp_response) - 1) {
        memcpy(temp_response, msg_part, msg_len);
        temp_response[msg_len] = '\0';
    } else {
        memcpy(temp_response, msg_part, sizeof(temp_response) - 1);
        temp_response[sizeof(temp_response) - 1] = '\0';
        msg_len = sizeof(temp_response) - 1;
    }
    
    char prefix[16] = {0};
    uint8_t current_seg = 0;
    uint8_t total_segs = 0;
    char content[256] = {0};
    uint16_t content_len = 0;
    
    if (parse_segmented_message(temp_response, msg_len, prefix, &current_seg, &total_segs, content, &content_len)) {
        if (strcmp(prefix, "tts") == 0) {
            incoming_tts_message.current_segment = current_seg;
            incoming_tts_message.total_segments = total_segs;
            
            tts_queue_enqueue(content, content_len);
            process_tts_queue();
        }
    } else {
        if (msg_len > TTS_CMD_PREFIX_LEN && starts_with(temp_response, TTS_CMD_PREFIX, TTS_CMD_PREFIX_LEN)) {
            const char *text_content = temp_response + TTS_CMD_PREFIX_LEN;
            uint16_t text_len = msg_len - TTS_CMD_PREFIX_LEN;
            
            tts_queue_enqueue(text_content, text_len);
            process_tts_queue();
        }
    }
}

// 处理TTS消息，检查是否是TTS命令
void process_tts_message(const uint8 *text, uint16 len)
{
    if(len > TTS_CMD_PREFIX_LEN && starts_with((const char*)text, TTS_CMD_PREFIX, TTS_CMD_PREFIX_LEN)) {
        const uint8 *content = &text[TTS_CMD_PREFIX_LEN];
        uint16 content_len = len - TTS_CMD_PREFIX_LEN;
        
        tts_queue_enqueue((const char*)content, content_len);
        process_tts_queue();
    }
}

// 处理TTS模块的回复
void process_tts_response(void)
{
    if (tts_response_ready) {
        if (tts_playing) {
            tts_response_count++;
            if (tts_response_count >= 2) {
                tts_playing = 0;
                tts_response_count = 0;
                process_tts_queue();
            }
        }
        
        tts_response_ready = 0;
        tts_response_len = 0;
    }
}

// 从UART3接收缓冲区读取数据
uint16 tts_read_data(uint8 *buffer, uint16 len)
{
    uint16 read_len = 0;
    
    while (uart3_rx_head != uart3_rx_tail && read_len < len) {
        buffer[read_len++] = uart3_rx_buf[uart3_rx_tail];
        uart3_rx_tail = (uart3_rx_tail + 1) % UART3_RX_BUF_SIZE;
    }
    
    return read_len;
}

// 初始化TTS功能
void tts_init(void)
{
    tts_playing = 0;
    tts_response_ready = 0;
    tts_response_len = 0;
    tts_response_count = 0;
    
    tts_queue.head = 0;
    tts_queue.tail = 0;
    tts_queue.count = 0;
    
    memset(&incoming_tts_message, 0, sizeof(incoming_tts_message));
} 