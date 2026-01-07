# 表情映射对照表

> **原项目（STM32）与RA8D1版本的表情对应关系**

---

## 📊 表情对照表

| 原项目BMP | RA8D1枚举 | 枚举值 | 颜色 | 用途 | 使用场景 |
|-----------|-----------|--------|------|------|----------|
| BMP1 | EMOTION_STAND | 0 | 白色 | 站立/默认 | 站立、慢站立、懒腰后、抬头前 |
| BMP2 | EMOTION_FORWARD | 1 | 绿色 | 前进 | 前进、后退、伸懒腰中 |
| BMP3 | EMOTION_LEFT | 2 | 蓝色 | 左转 | 左转 |
| BMP4 | EMOTION_RIGHT | 3 | 青色 | 右转 | 右转 |
| BMP5 | EMOTION_DANCE | 4 | 黄色 | 跳舞/开心 | 跳舞、元素周期表、校训、世界之巅 |
| BMP6 | EMOTION_SLEEP1 | 5 | 紫色 | 普通睡觉 | 睡觉（随机选择） |
| BMP7 | EMOTION_LOVE | 6 | 粉色 | 爱心 | 表白、打招呼 |
| BMP8 | EMOTION_SLEEP2 | 7 | 深紫 | 闭眼睡觉 | 睡觉（随机选择） |
| BMP9 | EMOTION_LAZY | 8 | 橙色 | 懒腰/害羞 | 懒腰、表白中、高兴时 |
| BMP10 | EMOTION_NAUGHTY | 9 | 红色 | 调皮 | 抬头、元素周期表、校训 |
| BMP11 | EMOTION_SHY | 10 | 灰色 | 淘气/害羞 | 前后摇摆、左右摇摆、表白中 |
| BMP12 | EMOTION_CAT | 11 | 棕色 | 猫猫 | 打招呼、伸懒腰后、元素周期表 |

---

## 🎯 动作与表情绑定规则

### 基础运动
```c
// 站立
move_stand() → EMOTION_STAND (白色)

// 前进
move_forward() → EMOTION_FORWARD (绿色)

// 后退
move_behind() → EMOTION_FORWARD (绿色) // 注意：与前进相同

// 左转
move_left() → EMOTION_LEFT (蓝色)

// 右转
move_right() → EMOTION_RIGHT (青色)
```

### 特殊动作
```c
// 跳舞
move_dance() → EMOTION_DANCE (黄色)

// 前后摇摆
move_shake_qianhou() → EMOTION_SHY (灰色)

// 左右摇摆
move_shake_zuoyou() → EMOTION_SHY (灰色)

// 打招呼
move_hello() → EMOTION_CAT (棕色)
```

### 随机表情动作
```c
// 睡觉（随机选择）
mode_sleep() → {
    if(rand() % 2) {
        EMOTION_SLEEP1 (紫色)  // 普通睡觉
    } else {
        EMOTION_SLEEP2 (深紫)  // 闭眼睡觉
    }
}
```

### 复杂动作序列（多表情切换）
```c
// 伸懒腰
mode_stretch() → {
    EMOTION_STAND (白色)    // 站立准备
    EMOTION_FORWARD (绿色)  // 伸展中
    EMOTION_CAT (棕色)      // 完成
}

// 懒腰
mode_lanyao() → {
    EMOTION_STAND (白色)    // 站立准备
    EMOTION_LAZY (橙色)     // 懒腰中
    EMOTION_STAND (白色)    // 完成
}

// 抬头
mode_headup() → {
    EMOTION_STAND (白色)    // 站立准备
    EMOTION_NAUGHTY (红色)  // 抬头中
}

// 表白（最复杂）
mode_biaobai() → {
    EMOTION_LOVE (粉色)     // 爱心表情
    EMOTION_SHY (灰色)      // 害羞表情
    EMOTION_LAZY (橙色)     // 懒腰表情
    EMOTION_LOVE (粉色)     // 再次爱心
}
```

---

## 🔄 RA8D1版本的表情使用策略

### 当前实现（hal_entry.c）

#### 1. 自动避障模式
```c
// 边缘检测（红外）
if(ir_detected) {
    move_behind();
    Display_ShowEmotion(EMOTION_SHY);  // 害羞表情（灰色）
    // 转向...
}

// 障碍物检测（超声波）
else if(distance < 12) {
    move_behind();
    Display_ShowEmotion(EMOTION_NAUGHTY);  // 调皮表情（红色）
    // 转向...
}

// 正常前进
else {
    move_forward();
    Display_ShowEmotion(EMOTION_FORWARD);  // 前进表情（绿色）
}
```

#### 2. 特殊动作触发
```c
// 每100步跳舞一次
if(loop_count % 100 == 0) {
    Display_ShowEmotion(EMOTION_DANCE);  // 跳舞表情（黄色）
    move_dance();
}

// 每50步随机表情
if(loop_count % 50 == 0) {
    uint8_t random = (system_time_ms / 1000) % 12;
    Display_ShowEmotion(random);  // 随机表情
}
```

---

## 💡 优化建议

### 1. 添加随机睡觉表情（参考原项目）
```c
// 在display.c中添加随机睡觉函数
void Display_ShowSleepEmotion(void)
{
    // 使用系统时间作为随机种子
    if((system_time_ms / 100) % 2) {
        Display_ShowEmotion(EMOTION_SLEEP1);  // 普通睡觉
    } else {
        Display_ShowEmotion(EMOTION_SLEEP2);  // 闭眼睡觉
    }
}
```

### 2. 添加表情序列播放（用于复杂动作）
```c
// 在display.c中添加表情序列函数
void Display_ShowEmotionSequence(emotion_type_t* emotions, uint8_t count, uint16_t delay_ms)
{
    for(uint8_t i = 0; i < count; i++) {
        Display_ShowEmotion(emotions[i]);
        system_delay_ms(delay_ms);
    }
}

// 使用示例：表白动作
emotion_type_t biaobai_seq[] = {
    EMOTION_LOVE,   // 爱心
    EMOTION_SHY,    // 害羞
    EMOTION_LAZY,   // 懒腰
    EMOTION_LOVE    // 再次爱心
};
Display_ShowEmotionSequence(biaobai_seq, 4, 2000);
```

### 3. 根据传感器状态自动切换表情
```c
// 在ProcessAutoMode中添加表情逻辑
void ProcessAutoMode(void)
{
    // 读取传感器
    uint16_t distance = Ultrasonic_GetDistance();
    
    // 根据距离切换表情
    if(distance < 5) {
        Display_ShowEmotion(EMOTION_NAUGHTY);  // 太近了，调皮
    }
    else if(distance < 12) {
        Display_ShowEmotion(EMOTION_SHY);      // 有点近，害羞
    }
    else if(distance > 50) {
        Display_ShowEmotion(EMOTION_DANCE);    // 很远，开心
    }
    else {
        Display_ShowEmotion(EMOTION_FORWARD);  // 正常，前进
    }
}
```

---

## 📝 注意事项

1. **表情切换频率**
   - 不要太频繁切换表情（建议间隔>100ms）
   - 避免在同一个动作中多次切换

2. **表情与动作同步**
   - 表情应该在动作开始前显示
   - 复杂动作可以在中途切换表情

3. **随机表情**
   - 使用系统时间作为随机种子
   - 避免使用真随机数（需要额外硬件）

4. **表情优先级**
   - 危险状态（边缘、障碍）> 正常状态
   - 特殊动作表情 > 默认表情

---

*文档版本: v1.0*  
*创建日期: 2025-12-30*  
*用途: 表情映射参考*
