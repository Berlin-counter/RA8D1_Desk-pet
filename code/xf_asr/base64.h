#ifndef _BASE64_H  
#define _BASE64_H  
  
#include <stdlib.h>  
#include <string.h>  
#include <stdio.h>  
#include <stdint.h>
  
void base64_encode(uint8_t *input, char *output, uint32_t len);
int base64_decode(const char *input, int input_len, char *output, int output_size);
  
#endif  