# 表情图片转换工具使用说明

## 📋 功能说明

将表情图片转换为IPS200PRO彩色屏幕可用的RGB565格式C数组。

## 🔧 环境准备

### 1. 安装Python 3.x
- 下载地址：https://www.python.org/downloads/
- 安装时勾选"Add Python to PATH"

### 2. 安装Pillow库
```bash
pip install pillow
```

## 📁 准备图片文件

### 图片要求
- **格式**：PNG、JPG、BMP等常见格式
- **尺寸**：任意尺寸（脚本会自动缩放）
- **比例建议**：16:9（例如1920×1080）最适合320×180显示区域
- **内容**：12种表情图片

### 图片命名规范
在`tools/images/`文件夹中放置以下图片：

| 文件名 | 说明 | 对应动作 |
|--------|------|----------|
| `emotion_stand.png` | 站立表情 | 默认站立 |
| `emotion_forward.png` | 前进表情 | 前进 |
| `emotion_left.png` | 左转表情 | 左转 |
| `emotion_right.png` | 右转表情 | 右转 |
| `emotion_dance.png` | 跳舞表情 | 跳舞/开心 |
| `emotion_sleep1.png` | 睡觉1表情 | 普通睡觉 |
| `emotion_love.png` | 爱心表情 | 爱心 |
| `emotion_sleep2.png` | 睡觉2表情 | 睡觉（流口水） |
| `emotion_lazy.png` | 懒腰表情 | 伸懒腰 |
| `emotion_naughty.png` | 调皮表情 | 调皮 |
| `emotion_shy.png` | 害羞表情 | 害羞 |
| `emotion_cat.png` | 猫猫表情 | 猫猫 |

## 🚀 使用方法

### 方法1：批量转换（推荐）

1. 将12张表情图片放在`tools/images/`文件夹
2. 双击运行`convert_all_emotions.bat`
3. 等待转换完成

转换后的文件会保存在`src/emotion_images/`文件夹：
```
src/emotion_images/
├── emotion_stand.c
├── emotion_stand.h
├── emotion_forward.c
├── emotion_forward.h
├── ...
└── emotion_cat.h
```

### 方法2：单个转换

```bash
python image_converter.py <输入图片> <输出C文件> <宽度> <高度> [数组名称]
```

示例：
```bash
python image_converter.py images/emotion_stand.png ../src/emotion_images/emotion_stand.c 320 180 emotion_stand
```

## 📝 代码集成

### 1. 添加文件到Keil工程

在Keil中将生成的`.c`文件添加到工程：
- 右键点击`src`分组
- 选择"Add Existing Files to Group"
- 选择`src/emotion_images/`下的所有`.c`文件

### 2. 修改display.c

在`display.c`中包含头文件：
```c
#include "emotion_images/emotion_stand.h"
#include "emotion_images/emotion_forward.h"
#include "emotion_images/emotion_left.h"
#include "emotion_images/emotion_right.h"
#include "emotion_images/emotion_dance.h"
#include "emotion_images/emotion_sleep1.h"
#include "emotion_images/emotion_love.h"
#include "emotion_images/emotion_sleep2.h"
#include "emotion_images/emotion_lazy.h"
#include "emotion_images/emotion_naughty.h"
#include "emotion_images/emotion_shy.h"
#include "emotion_images/emotion_cat.h"
```

### 3. 创建图片指针数组

```c
// 表情图片数据指针数组
static const uint16_t* emotion_images[EMOTION_COUNT] = {
    emotion_stand,      // 站立
    emotion_forward,    // 前进
    emotion_left,       // 左转
    emotion_right,      // 右转
    emotion_dance,      // 跳舞
    emotion_sleep1,     // 睡觉1
    emotion_love,       // 爱心
    emotion_sleep2,     // 睡觉2
    emotion_lazy,       // 懒腰
    emotion_naughty,    // 调皮
    emotion_shy,        // 害羞
    emotion_cat         // 猫猫
};
```

### 4. 修改Display_ShowEmotion函数

```c
void Display_ShowEmotion(emotion_type_t emotion)
{
    // 检查范围
    if(emotion >= EMOTION_COUNT) {
        emotion = EMOTION_STAND;
    }
    
    // 显示图片（使用逐飞库的图片显示函数）
    // 注意：需要先清空背景
    ips200pro_set_color(g_label_emotion, COLOR_BACKGROUND, COLOR_BLACK);
    
    // 显示RGB565图片
    // 方法1：使用ips200pro_show_image()（如果逐飞库支持）
    // ips200pro_show_image(0, 0, 320, 180, emotion_images[emotion]);
    
    // 方法2：使用ips200pro_draw_point()逐像素绘制
    for(uint16_t y = 0; y < 180; y++) {
        for(uint16_t x = 0; x < 320; x++) {
            uint16_t color = emotion_images[emotion][y * 320 + x];
            ips200pro_draw_point(x, y, color);
        }
    }
}
```

## ⚠️ 注意事项

### 1. 图片比例
- **重要**：图片会自动缩放到320×180，但会保持原始宽高比
- 如果原图比例不是16:9，会进行居中裁剪
- 建议使用16:9比例的图片（如1920×1080）

### 2. 内存占用
- 每张图片：320×180×2字节 = 115,200字节 ≈ 112.5KB
- 12张图片：约1.35MB
- **建议**：如果内存不足，可以：
  - 只转换常用的几张图片
  - 使用更小的尺寸（如160×90）
  - 从SD卡动态加载图片

### 3. 显示性能
- 逐像素绘制较慢（约100-200ms）
- 如果逐飞库支持`ips200pro_show_image()`，使用该函数会更快
- 可以考虑使用DMA加速传输

## 🎨 图片制作建议

### 推荐工具
- **Photoshop**：专业图像处理
- **GIMP**：免费开源替代品
- **在线工具**：Canva、Pixlr等

### 设计建议
1. **简洁明了**：表情要清晰易识别
2. **色彩鲜艳**：彩色屏幕，充分利用色彩
3. **对比度高**：确保在不同光线下可见
4. **居中构图**：主要内容放在中心区域
5. **留白适当**：避免边缘被裁剪

### 参考风格
- 卡通风格（可爱、夸张）
- 像素风格（复古、简洁）
- 表情包风格（有趣、生动）

## 📊 转换流程

```
原始图片 (任意尺寸)
    ↓
缩放 (保持宽高比)
    ↓
裁剪 (320×180)
    ↓
RGB888 → RGB565
    ↓
生成C数组
    ↓
输出.c和.h文件
```

## 🔍 故障排除

### 问题1：Python未找到
- 确认Python已安装并添加到PATH
- 重启命令行窗口

### 问题2：Pillow安装失败
```bash
# 使用国内镜像源
pip install pillow -i https://pypi.tuna.tsinghua.edu.cn/simple
```

### 问题3：图片显示变形
- 检查原图比例是否接近16:9
- 使用图像编辑软件预先调整比例

### 问题4：内存不足
- 减少图片数量
- 降低图片尺寸（如160×90）
- 使用SD卡存储图片

## 📚 参考资料

- IPS200PRO屏幕手册
- RGB565颜色格式说明
- 逐飞科技例程文档

---

**版本**: v1.0  
**创建日期**: 2025-12-27  
**用途**: 曼波机器狗表情图片转换
