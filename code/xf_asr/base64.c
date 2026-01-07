#include "base64.h"

void base64_encode(uint8_t* input, char* output, uint32_t len)
{
    static const char base64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    uint32_t i, j;
    for(i = 0, j = 0; i < len; i += 3)
    {
        uint32_t octet_a = i < len ? input[i] : 0;
        uint32_t octet_b = (i + 1) < len ? input[i + 1] : 0;
        uint32_t octet_c = (i + 2) < len ? input[i + 2] : 0;

        uint32_t triple = (octet_a << 16) | (octet_b << 8) | octet_c;

        output[j++] = base64_table[(triple >> 18) & 0x3F];
        output[j++] = base64_table[(triple >> 12) & 0x3F];
        output[j++] = (i + 1) < len ? base64_table[(triple >> 6) & 0x3F] : '=';
        output[j++] = (i + 2) < len ? base64_table[triple & 0x3F] : '=';
    }
    output[j] = '\0';
}

// Base64解码函数 - 修复版：传入实际长度，避免strlen()被\0截断
int base64_decode(const char *input, int input_len, char *output, int output_size)
{
    static const unsigned char base64_decode_table[256] = {
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3E, 0xFF, 0xFF, 0xFF, 0x3F,
        0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0xFF, 0xFF, 0xFF, 0x40, 0xFF, 0xFF,  // '=' -> 0x40 (特殊标记)
        0xFF, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
        0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
        0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
        0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
    };
    
    if(!input || !output) {
        printf("[Base64] 错误：输入或输出为空\r\n");
        return 0;
    }
    
    if(input_len == 0) {
        printf("[Base64] 错误：输入长度为0\r\n");
        return 0;
    }
    
    printf("[Base64] 开始解码，输入长度: %d，输出缓冲区大小: %d\r\n", input_len, output_size);
    
    int output_len = 0;
    int i = 0;
    int loop_count = 0;
    
    while(i < input_len) {
        loop_count++;
        
        // 跳过非Base64字符
        while(i < input_len && (input[i] == '\r' || input[i] == '\n' || input[i] == ' ')) {
            i++;
        }
        
        if(i >= input_len) {
            printf("[Base64] 到达输入末尾，循环%d次\r\n", loop_count);
            break;
        }
        
        // 读取4个Base64字符
        unsigned char a = (i < input_len) ? base64_decode_table[(unsigned char)input[i++]] : 0xFF;
        unsigned char b = (i < input_len) ? base64_decode_table[(unsigned char)input[i++]] : 0xFF;
        unsigned char c = (i < input_len) ? base64_decode_table[(unsigned char)input[i++]] : 0xFF;
        unsigned char d = (i < input_len) ? base64_decode_table[(unsigned char)input[i++]] : 0xFF;
        
        // 每1000次循环打印一次调试信息
        if(loop_count % 1000 == 0) {
            printf("[Base64] 循环%d: i=%d, a=%02X, b=%02X, c=%02X, d=%02X, output_len=%d\r\n", 
                   loop_count, i-4, a, b, c, d, output_len);
        }
        
        // 检查是否有效
        if(a == 0xFF || b == 0xFF) {
            printf("[Base64] 停止：a或b无效 (i=%d, a=%02X, b=%02X, 字符='%c%c')\r\n", 
                   i-4, a, b, input[i-4], input[i-3]);
            break;
        }
        
        // 检查输出缓冲区大小
        if(output_len >= output_size) {
            printf("[Base64] 停止：输出缓冲区已满 (output_len=%d)\r\n", output_len);
            break;
        }
        
        // 解码第1个字节
        output[output_len++] = (a << 2) | (b >> 4);
        
        // 检查是否遇到填充字符 '='
        if(c == 0x40) {
            printf("[Base64] 停止：遇到填充字符'=' (位置c, i=%d)\r\n", i-2);
            break;
        }
        if(c == 0xFF) {
            printf("[Base64] 停止：c无效 (i=%d, c=%02X, 字符='%c')\r\n", i-2, c, input[i-2]);
            break;
        }
        if(output_len >= output_size) {
            printf("[Base64] 停止：输出缓冲区已满 (output_len=%d)\r\n", output_len);
            break;
        }
        
        // 解码第2个字节
        output[output_len++] = (b << 4) | (c >> 2);
        
        // 检查是否遇到填充字符 '='
        if(d == 0x40) {
            printf("[Base64] 停止：遇到填充字符'=' (位置d, i=%d)\r\n", i-1);
            break;
        }
        if(d == 0xFF) {
            printf("[Base64] 停止：d无效 (i=%d, d=%02X, 字符='%c')\r\n", i-1, d, input[i-1]);
            break;
        }
        if(output_len >= output_size) {
            printf("[Base64] 停止：输出缓冲区已满 (output_len=%d)\r\n", output_len);
            break;
        }
        
        // 解码第3个字节
        output[output_len++] = (c << 6) | d;
    }
    
    printf("[Base64] 解码完成：输入%d字节 -> 输出%d字节，循环%d次\r\n", input_len, output_len, loop_count);
    
    return output_len;
}
