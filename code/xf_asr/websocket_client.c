#include "zf_common_headfile.h"
#include "websocket_client.h"
#include "sha1.h"
#include "base64.h"
#include "asr_ctrl.h"

extern char temp_data[10240];

void url_encode(const char* str, char* encoded)
{
    const char* hex_chars = "0123456789ABCDEF";
    size_t len = strlen(str);
//    size_t encoded_len = 3 * len + 1; // 最坏情况下每个字符都编码

    char* ptr = encoded;
    for(size_t i = 0; i < len; i++)
    {
        unsigned char c = str[i];
        if((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' || c == '~')
        {
            *ptr++ = c;
        }
        else if(c == ' ')
        {
            *ptr++ = '+'; // 将空格编码为 +
        }
        else
        {
            *ptr++ = '%';
            *ptr++ = hex_chars[(c >> 4) & 0x0F];
            *ptr++ = hex_chars[c & 0x0F];
        }
    }
    *ptr = '\0';
}

// 创建 WebSocket 握手请求
static void create_handshake_request(const char* host, const char* path, const char* key, char* request)
{
    snprintf(request, 1024,
             "GET %s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Upgrade: websocket\r\n"
             "Connection: Upgrade\r\n"
             "Sec-WebSocket-Key: %s\r\n"
             "Sec-WebSocket-Version: 13\r\n\r\n",
             path, host, key);
}

// 解析 WebSocket 握手响应
static bool parse_handshake_response(const char* response, const char* expected_accept_key)
{
    const char* accept_header = "Sec-WebSocket-Accept: ";
    const char* pos = strstr(response, accept_header);
    if(!pos) return false;

    pos += strlen(accept_header);
    const char* end = strchr(pos, '\r');
    if(!end) return false;

    char accept_key[128];
    strncpy(accept_key, pos, end - pos);
    accept_key[end - pos] = '\0';

    return strcmp(accept_key, expected_accept_key) == 0;
}

// 连接到 WebSocket 服务器
bool websocket_client_connect(const char* url)
{
    const char* protocol = "wss://";
    if(strncmp(url, protocol, strlen(protocol)) != 0)
    {
        return false;
    }

    const char* host_start = url + strlen(protocol);
    const char* path_start = strchr(host_start, '/');
    if(!path_start)
    {
        return false;
    }

    char host[128], path[512];
    char hostname[256];
    memset(host, 0, sizeof(host));
    memset(path, 0, sizeof(path));
    memset(hostname, 0, sizeof(hostname));
    strncpy(host, host_start, path_start - host_start);
    host[path_start - host_start] = '\0';
    strcpy(path, path_start);

    // 提取主机和端口
    const char* port_pos = strchr(host, ':');
    if(port_pos)
    {
        strncpy(hostname, host, port_pos - host);
        hostname[port_pos - host] = '\0';
    }
    else
    {
        strcpy(hostname, host);
    }

    // 注意：虽然URL是wss://，但逐飞WiFi模块不支持SSL，使用端口80的普通WebSocket
    if(wifi_uart_connect_tcp_servers(hostname, "80", WIFI_UART_COMMAND))
    {
        printf("[WebSocket] 连接TCP服务器失败: %s:80\r\n", hostname);
        return false;
    }
    
    printf("[WebSocket] TCP连接成功: %s:80\r\n", hostname);

    char sec_websocket_key[32] = "dGhlIHNhbXBsZSBub25jZQ==";
    memset(sec_websocket_key, 0, sizeof(sec_websocket_key));
    uint8_t random_bytes[16];
    for(int i = 0; i < 16; i++) random_bytes[i] = rand() % 256;
    base64_encode(random_bytes, sec_websocket_key, 16);

    const char* guid = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    char combined_key[512];
    memset(combined_key, 0, sizeof(combined_key));
    snprintf(combined_key, sizeof(combined_key), "%s%s", sec_websocket_key, guid);

    uint8_t hash[SHA1_HASH_SIZE];
    memset(hash, 0, sizeof(hash));
    sha1_hash((const uint8_t*)combined_key, strlen(combined_key), hash);

    char sec_websocket_accept[128];
    memset(sec_websocket_accept, 0, sizeof(sec_websocket_accept));
    base64_encode(hash, sec_websocket_accept, SHA1_HASH_SIZE);

    char handshake_request[1024];
    memset(handshake_request, 0, sizeof(handshake_request));

    create_handshake_request(hostname, path, sec_websocket_key, handshake_request);

    wifi_uart_send_buffer((uint8_t*)handshake_request, strlen(handshake_request));
    system_delay_ms(1500);
    // 接收握手响应
    uint8_t handshake_response[1024];
    memset(handshake_response, 0, sizeof(handshake_response));
    uint32_t bytes_received = wifi_uart_read_buffer(handshake_response, sizeof(handshake_response));
    if(bytes_received <= 0)
    {
        printf("Handshake receive failed");
        return false;
    }
    handshake_response[bytes_received] = '\0';
    // 验证握手响应
    if(!parse_handshake_response((char*)handshake_response, sec_websocket_accept))
    {
        return false;
    }

    // 更新客户端状态
    return true;
}

// 发送数据到 WebSocket 服务器
bool websocket_client_send(const uint8_t* data, uint32_t len)
{
    printf("[WebSocket] 准备发送数据，长度: %d\r\n", len);
    
    memset(temp_data, 0, sizeof(temp_data));
    uint32_t frame_len = websocket_create_frame((uint8*)temp_data, data, len, 1, 1); // 使用文本帧操作码
    
    printf("[WebSocket] WebSocket帧长度: %d\r\n", frame_len);
    
    uint8_t result = wifi_uart_send_buffer((uint8*)temp_data, frame_len);
    
    printf("[WebSocket] 发送结果: %d (0=成功)\r\n", result);
    
    return result == 0;
}

bool websocket_client_receive(uint8_t* buffer)
{
    // 不清空buffer，保留之前的数据
    // 找到buffer中已有数据的末尾
    int existing_len = strlen((char*)buffer);
    
    // 从末尾开始接收新数据
    uint32_t bytes_received = wifi_uart_read_buffer(buffer + existing_len, 4096 - existing_len);
    
    if(bytes_received > 0) {
        printf("[WebSocket] 接收到 %d 字节原始数据，累计: %d 字节\r\n", bytes_received, existing_len + bytes_received);
        
        // 返回true表示有新数据
        return true;
    }
    
    return false;
}

// 关闭 WebSocket 连接
void websocket_client_close()
{
    wifi_uart_disconnect_link(); // 断开 TCP 连接
}

// WebSocket 数据帧创建函数
uint32_t websocket_create_frame(uint8_t* frame, const uint8_t* payload, uint64_t payload_len, uint8_t type, bool mask)
{
    printf("[WebSocket] 开始创建帧，payload长度: %d\r\n", (int)payload_len);
    
    uint8_t* ptr = frame;
    static uint8_t mask_key[4] = {0};
    static uint32_t random_seed = 0;  // 简单的随机种子

    *ptr++ = 0x80 | (type & 0x0F); // FIN=1, Opcode=操作码

    if(mask && (mask_key[0] + mask_key[1] + mask_key[2] + mask_key[3]) == 0)
    {
        printf("[WebSocket] 生成掩码键...\r\n");
        // 使用简单的伪随机数，避免ADC卡住
        random_seed = (random_seed * 1103515245 + 12345) & 0x7fffffff;
        mask_key[0] = (random_seed >> 0) & 0xFF;
        mask_key[1] = (random_seed >> 8) & 0xFF;
        mask_key[2] = (random_seed >> 16) & 0xFF;
        mask_key[3] = (random_seed >> 24) & 0xFF;
        printf("[WebSocket] 掩码键: %02X %02X %02X %02X\r\n", 
               mask_key[0], mask_key[1], mask_key[2], mask_key[3]);
    }
    
    printf("[WebSocket] 设置长度字段...\r\n");
    if(payload_len <= 125)
    {
        *ptr++ = (uint8_t)(payload_len | (mask ? 0x80 : 0x00)); // 设置 MASK 标志位
    }
    else if(payload_len <= 65535)
    {
        *ptr++ = 126 | (mask ? 0x80 : 0x00);                    // 标记使用 16 位长度，并设置 MASK 标志位
        *ptr++ = (uint8_t)((payload_len >> 8) & 0xFF);          // 高字节
        *ptr++ = (uint8_t)(payload_len & 0xFF);                 // 低字节
    }
    else
    {
        *ptr++ = 127 | (mask ? 0x80 : 0x00);                    // 标记使用 64 位长度，并设置 MASK 标志位
        // 将 64 位长度按大端序写入
        for(int i = 7; i >= 0; i--)
        {
            *ptr++ = (uint8_t)((payload_len >> (i * 8)) & 0xFF);
        }
    }

    // 添加掩码键（如果需要）
    if(mask)
    {
        memcpy(ptr, mask_key, 4);
        ptr += 4;
    }

    printf("[WebSocket] 掩码处理payload...\r\n");
    // 掩码有效载荷（如果需要）
    uint8_t* payload_start = ptr;
    for(uint64_t i = 0; i < payload_len; i++)
    {
        if(mask)
        {
            payload_start[i] = payload[i] ^ mask_key[i % 4];
        }
        else
        {
            payload_start[i] = payload[i];
        }
    }
    
    uint32_t total_len = (uint32_t)((payload_start - frame) + payload_len);
    printf("[WebSocket] 帧创建完成，总长度: %d\r\n", total_len);
    
    // 返回帧总长度
    return total_len;
}

