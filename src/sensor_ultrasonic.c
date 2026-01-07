/*********************************************************************************************************************
* 文件名称: sensor_ultrasonic.c
* 功能说明: 超声波测距模块实现
********************************************************************************************************************/

#include "sensor_ultrasonic.h"

// ========== 全局变量 ==========
static uint32_t last_echo_time_us = 0;     // 最后一次回波时间(us)
static uint16_t filter_buffer[ULTRASONIC_FILTER_SIZE] = {0};  // 滤波缓冲区
static uint8_t filter_index = 0;           // 滤波索引

// ========== 内部函数 ==========

/**
 * @brief  微秒级延时（精确）
 * @param  us: 延时时间(微秒)
 * @return 无
 * @note   使用系统时钟实现精确延时
 */
static void delay_us_precise(uint32_t us)
{
    // RA8D1主频480MHz，每个时钟周期约2.08ns
    // 1us = 480个时钟周期
    volatile uint32_t count = us * 120;  // 粗略估算，需根据实际调整
    while(count--);
}

/**
 * @brief  测量ECHO高电平持续时间
 * @param  无
 * @return 时间(us)，0表示超时
 */
static uint32_t measure_echo_time(void)
{
    uint32_t timeout_count = 0;
    uint32_t start_time, end_time;
    
    // 等待ECHO变为高电平（超时30ms）
    timeout_count = 0;
    while(gpio_get_level(ULTRASONIC_ECHO) == 0)
    {
        delay_us_precise(1);
        timeout_count++;
        if(timeout_count > ULTRASONIC_TIMEOUT_US) {
            return 0;  // 超时，无回波
        }
    }
    
    // 记录开始时间
    start_time = timeout_count;
    
    // 等待ECHO变为低电平（超时30ms）
    timeout_count = 0;
    while(gpio_get_level(ULTRASONIC_ECHO) == 1)
    {
        delay_us_precise(1);
        timeout_count++;
        if(timeout_count > ULTRASONIC_TIMEOUT_US) {
            return 0;  // 超时，回波异常
        }
    }
    
    // 记录结束时间
    end_time = start_time + timeout_count;
    
    // 返回高电平持续时间
    return (end_time - start_time);
}

/**
 * @brief  中值滤波
 * @param  value: 新测量值
 * @return 滤波后的值
 */
static uint16_t median_filter(uint16_t value)
{
    uint16_t temp_buffer[ULTRASONIC_FILTER_SIZE];
    uint16_t temp;
    
    // 更新滤波缓冲区
    filter_buffer[filter_index] = value;
    filter_index = (filter_index + 1) % ULTRASONIC_FILTER_SIZE;
    
    // 复制到临时缓冲区
    for(uint8_t i = 0; i < ULTRASONIC_FILTER_SIZE; i++) {
        temp_buffer[i] = filter_buffer[i];
    }
    
    // 冒泡排序
    for(uint8_t i = 0; i < ULTRASONIC_FILTER_SIZE - 1; i++) {
        for(uint8_t j = 0; j < ULTRASONIC_FILTER_SIZE - 1 - i; j++) {
            if(temp_buffer[j] > temp_buffer[j + 1]) {
                temp = temp_buffer[j];
                temp_buffer[j] = temp_buffer[j + 1];
                temp_buffer[j + 1] = temp;
            }
        }
    }
    
    // 返回中值
    return temp_buffer[ULTRASONIC_FILTER_SIZE / 2];
}

// ========== 公共函数实现 ==========

/**
 * @brief  超声波模块初始化
 */
void Ultrasonic_Init(void)
{
    // TRIG和ECHO引脚已在FSP中配置
    // TRIG: P400, Output mode, Initial Low
    // ECHO: P401, Input mode, Pull down
    
    // 确保TRIG初始为低电平
    gpio_set_level(ULTRASONIC_TRIG, 0);
    
    // 初始化滤波缓冲区
    for(uint8_t i = 0; i < ULTRASONIC_FILTER_SIZE; i++) {
        filter_buffer[i] = 0;
    }
    filter_index = 0;
    
    printf("[超声波] 初始化完成\r\n");
}

/**
 * @brief  触发超声波测距
 */
void Ultrasonic_Trigger(void)
{
    // 发送10us高电平触发脉冲
    gpio_set_level(ULTRASONIC_TRIG, 1);
    delay_us_precise(10);
    gpio_set_level(ULTRASONIC_TRIG, 0);
}

/**
 * @brief  测量距离（单次，无滤波）
 */
uint16_t Ultrasonic_GetDistance_Raw(void)
{
    uint32_t echo_time_us;
    uint16_t distance_cm;
    
    // 触发测距
    Ultrasonic_Trigger();
    
    // 测量回波时间
    echo_time_us = measure_echo_time();
    
    // 保存原始时间
    last_echo_time_us = echo_time_us;
    
    // 超时检测
    if(echo_time_us == 0) {
        return 0;  // 测量失败
    }
    
    // 计算距离：距离(cm) = 时间(us) × 0.017
    distance_cm = (uint16_t)(echo_time_us * ULTRASONIC_SPEED_CM_US);
    
    // 距离限幅
    if(distance_cm < ULTRASONIC_MIN_DISTANCE) {
        distance_cm = ULTRASONIC_MIN_DISTANCE;
    }
    else if(distance_cm > ULTRASONIC_MAX_DISTANCE) {
        distance_cm = ULTRASONIC_MAX_DISTANCE;
    }
    
    return distance_cm;
}

/**
 * @brief  测量距离（带滤波）
 */
uint16_t Ultrasonic_GetDistance(void)
{
    uint16_t raw_distance;
    
    // 获取原始距离
    raw_distance = Ultrasonic_GetDistance_Raw();
    
    // 测量失败
    if(raw_distance == 0) {
        return 0;
    }
    
    // ========== 避障模式：禁用滤波，提高响应速度 ==========
    // 中值滤波会导致3-4秒延迟，不适合实时避障
    // 如果需要滤波，可以改用简单平均或减小窗口
    return raw_distance;  // 直接返回原始值
    
    // 原来的中值滤波（已禁用）
    // filtered_distance = median_filter(raw_distance);
    // return filtered_distance;
}

/**
 * @brief  检测前方是否有障碍物
 */
uint8_t Ultrasonic_DetectObstacle(uint16_t threshold)
{
    uint16_t distance = Ultrasonic_GetDistance();
    
    if(distance == 0) {
        return 0;  // 测量失败，视为无障碍物
    }
    
    return (distance < threshold) ? 1 : 0;
}

/**
 * @brief  获取最后一次测量的原始时间
 */
uint32_t Ultrasonic_GetLastTime(void)
{
    return last_echo_time_us;
}

// ========== 兼容性接口实现 ==========

/**
 * @brief  超声波初始化（兼容接口）
 */
void UltrasonicWave_Init(void)
{
    Ultrasonic_Init();
}

/**
 * @brief  触发测距（兼容接口）
 */
void UltrasonicWave_Start(void)
{
    Ultrasonic_Trigger();
}

/**
 * @brief  获取距离（兼容接口）
 */
uint16_t UltrasonicWave_Getvalue(void)
{
    return Ultrasonic_GetDistance();
}
