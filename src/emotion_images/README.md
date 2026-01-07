# 曼波机器狗表情图片数据

## 📁 文件说明

本文件夹包含12种表情的RGB565格式图片数据，已从原项目的OLED单色位图转换而来。

### 文件列表

| 表情 | C文件 | 头文件 | 预览图 | 说明 |
|------|-------|--------|--------|------|
| 站立 | emotion_stand.c | emotion_stand.h | emotion_stand_preview.png | 默认站立表情 |
| 前进 | emotion_forward.c | emotion_forward.h | emotion_forward_preview.png | 前进表情 |
| 左转 | emotion_left.c | emotion_left.h | emotion_left_preview.png | 左转表情 |
| 右转 | emotion_right.c | emotion_right.h | emotion_right_preview.png | 右转表情 |
| 跳舞 | emotion_dance.c | emotion_dance.h | emotion_dance_preview.png | 跳舞/开心表情 |
| 睡觉1 | emotion_sleep1.c | emotion_sleep1.h | emotion_sleep1_preview.png | 普通睡觉表情 |
| 爱心 | emotion_love.c | emotion_love.h | emotion_love_preview.png | 爱心表情 |
| 睡觉2 | emotion_sleep2.c | emotion_sleep2.h | emotion_sleep2_preview.png | 睡觉（流口水）表情 |
| 懒腰 | emotion_lazy.c | emotion_lazy.h | emotion_lazy_preview.png | 伸懒腰表情 |
| 调皮 | emotion_naughty.c | emotion_naughty.h | emotion_naughty_preview.png | 调皮表情 |
| 害羞 | emotion_shy.c | emotion_shy.h | emotion_shy_preview.png | 害羞表情 |
| 猫猫 | emotion_cat.c | emotion_cat.h | emotion_cat_preview.png | 猫猫表情 |

## 📊 技术参数

- **原始格式**：OLED单色位图（128×64）
- **目标格式**：RGB565彩色图片（320×180）
- **颜色深度**：16位色（65536色）
- **数据大小**：每张图片 57,600 像素 = 115,200 字节 ≈ 112.5KB
- **总大小**：12张图片 ≈ 1.35MB

## 🔧 集成到Keil工程

### 1. 添加源文件

在Keil工程中添加所有`.c`文件：

1. 右键点击`src`分组
2. 选择"Add Existing Files to Group"
3. 选择`src/emotion_images/`下的所有`.c`文件
4. 点击"Add"

### 2. 包含头文件

在`display.c`中已经包含了所有头文件：

```c
#include "emotion_images/emotion_stand.h"
#include "emotion_images/emotion_forward.h"
// ... 其他头文件
```

### 3. 使用图片数据

`display.c`中已经创建了图片指针数组：

```c
static const uint16_t* emotion_images[EMOTION_COUNT] = {
    emotion_stand,      // 站立
    emotion_forward,    // 前进
    // ... 其他表情
};
```

### 4. 显示函数

`Display_ShowEmotion()`函数会自动使用图片数据：

```c
void Display_ShowEmotion(emotion_type_t emotion)
{
    ips200pro_show_image(0, 0, 320, 180, 
        (const uint16*)emotion_images[emotion]);
}
```

## 🎨 图片特点

### 转换特性

1. **保持原始风格**：保留了原OLED单色位图的像素风格
2. **彩色化处理**：每种表情使用不同的颜色
3. **缩放算法**：使用NEAREST算法保持像素清晰度
4. **居中显示**：图片居中显示在320×180区域

### 颜色方案

| 表情 | 颜色 | RGB值 |
|------|------|-------|
| 站立 | 白色 | (255, 255, 255) |
| 前进 | 绿色 | (0, 255, 0) |
| 左转 | 蓝色 | (0, 128, 255) |
| 右转 | 青色 | (0, 255, 255) |
| 跳舞 | 黄色 | (255, 255, 0) |
| 睡觉1 | 灰色 | (128, 128, 128) |
| 爱心 | 洋红 | (255, 0, 255) |
| 睡觉2 | 灰色 | (128, 128, 128) |
| 懒腰 | 橙色 | (255, 128, 0) |
| 调皮 | 黄色 | (255, 255, 0) |
| 害羞 | 洋红 | (255, 0, 255) |
| 猫猫 | 青色 | (0, 255, 255) |

## 🔄 重新生成图片

如果需要修改颜色或重新生成图片：

```bash
cd tools
python convert_oled_to_rgb565.py
```

脚本会自动从原项目的`OLED_Data.c`中提取位图数据并转换。

## 📝 数据格式说明

### C数组格式

```c
// 图片尺寸定义
#define EMOTION_STAND_WIDTH  320
#define EMOTION_STAND_HEIGHT 180

// RGB565数据数组
const uint16_t emotion_stand[57600] = {
    0x0000, 0x0000, 0x0000, ...  // 57600个RGB565值
};
```

### RGB565格式

- **R（红色）**：5位（0-31）
- **G（绿色）**：6位（0-63）
- **B（蓝色）**：5位（0-31）
- **组合方式**：`RGB565 = (R << 11) | (G << 5) | B`

## ⚠️ 注意事项

### 内存占用

- 每张图片占用约112.5KB Flash空间
- 12张图片共占用约1.35MB Flash空间
- 确保RA8D1的Flash空间足够（RA8D1有2MB Flash）

### 显示性能

- 使用`ips200pro_show_image()`函数显示
- 显示一张图片约需50-100ms
- 如果需要更快的切换速度，可以考虑使用DMA

### 自定义图片

如果想使用自己的图片：

1. 准备320×180的PNG/JPG图片
2. 使用`tools/image_converter.py`转换
3. 替换对应的`.c`和`.h`文件
4. 重新编译

## 📚 相关文档

- `tools/README.md` - 图片转换工具使用说明
- `tools/convert_oled_to_rgb565.py` - OLED位图转换脚本
- `tools/image_converter.py` - 通用图片转换脚本
- `../display.c` - 屏幕显示模块实现
- `../display.h` - 屏幕显示模块接口

---

**版本**: v1.0  
**创建日期**: 2025-12-27  
**来源**: 曼波机器狗原项目OLED位图数据  
**转换工具**: convert_oled_to_rgb565.py
