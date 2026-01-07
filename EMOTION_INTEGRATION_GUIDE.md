# 曼波机器狗表情图片集成指南

## ✅ 已完成的工作

### 1. 图片转换 ✓
- ✅ 从原项目OLED_Data.c提取12种表情的单色位图数据
- ✅ 转换为320×180的RGB565彩色图片
- ✅ 生成C数组和头文件
- ✅ 创建预览图片

### 2. 代码更新 ✓
- ✅ 更新`display.c`包含表情图片头文件
- ✅ 创建表情图片指针数组
- ✅ 修改`Display_ShowEmotion()`函数使用真实图片
- ✅ 更新欢迎界面显示站立表情

### 3. 文档完善 ✓
- ✅ 创建图片数据说明文档
- ✅ 更新编写规则文档
- ✅ 创建转换工具使用说明

## 📋 下一步操作（你需要做的）

### 步骤1：在Keil中添加图片文件

1. 打开Keil工程
2. 在左侧项目树中找到`src`分组
3. 右键点击`src`分组 → "Add Existing Files to Group"
4. 导航到`src/emotion_images/`文件夹
5. 选择所有`.c`文件（12个文件）：
   - emotion_stand.c
   - emotion_forward.c
   - emotion_left.c
   - emotion_right.c
   - emotion_dance.c
   - emotion_sleep1.c
   - emotion_love.c
   - emotion_sleep2.c
   - emotion_lazy.c
   - emotion_naughty.c
   - emotion_shy.c
   - emotion_cat.c
6. 点击"Add"按钮

### 步骤2：编译工程

1. 点击"Build"按钮（或按F7）
2. 检查编译输出，确保没有错误
3. 如果有警告可以忽略（中文注释警告）

### 步骤3：下载到开发板

1. 连接开发板
2. 点击"Download"按钮（或按F8）
3. 等待下载完成

### 步骤4：测试表情显示

1. 复位开发板
2. 观察屏幕显示：
   - 上方应该显示站立表情图片（白色）
   - 下方显示传感器状态（绿色文字）
3. 运行测试程序（如果需要）：
   ```c
   // 在hal_entry.c中调用
   Test_Display();  // 测试所有表情切换
   ```

## 🎯 预期效果

### 启动画面
```
+----------------------------------+
|                                  |
|     [站立表情图片 - 白色]         |
|        (320×180)                 |
|                                  |
+----------------------------------+
| 超声:-- 红外:----  状态:等待      |
+----------------------------------+
```

### 表情切换
- 调用`Display_ShowEmotion(EMOTION_FORWARD)`会显示前进表情（绿色）
- 调用`Display_ShowEmotion(EMOTION_DANCE)`会显示跳舞表情（黄色）
- 等等...

## 🔍 故障排除

### 问题1：编译错误 - 找不到头文件

**错误信息**：
```
cannot open source input file "emotion_images/emotion_stand.h"
```

**解决方法**：
1. 检查文件路径是否正确
2. 确保`src/emotion_images/`文件夹存在
3. 在Keil中添加头文件搜索路径：
   - 右键工程 → Options for Target
   - C/C++ 标签页
   - Include Paths 添加：`.\src\emotion_images`

### 问题2：编译错误 - 未定义的引用

**错误信息**：
```
undefined reference to `emotion_stand'
```

**解决方法**：
1. 确认已将所有`.c`文件添加到Keil工程
2. 重新编译整个工程（Clean + Rebuild）

### 问题3：屏幕显示异常

**现象**：屏幕花屏或显示不正常

**可能原因**：
1. 图片数据太大，内存不足
2. SPI通信速度设置不当
3. 屏幕初始化顺序错误

**解决方法**：
1. 检查Flash空间是否足够（需要约1.35MB）
2. 确认屏幕初始化代码正确
3. 尝试降低SPI速度或使用DMA

### 问题4：显示速度慢

**现象**：切换表情时有明显延迟

**原因**：逐像素绘制较慢

**优化方法**：
1. 使用`ips200pro_show_image()`函数（已实现）
2. 考虑使用DMA加速传输
3. 减少不必要的表情切换

## 📊 内存占用分析

### Flash占用
- 代码：约50KB
- 表情图片：约1.35MB（12张 × 112.5KB）
- 总计：约1.4MB / 2MB（70%）

### RAM占用
- 全局变量：约1KB
- 栈空间：约4KB
- 堆空间：根据需要分配
- 总计：约5KB / 1MB（0.5%）

## 🎨 自定义表情

如果你想使用自己设计的表情图片：

### 方法1：替换现有图片

1. 准备320×180的PNG/JPG图片
2. 使用转换工具：
   ```bash
   cd tools
   python image_converter.py my_emotion.png ../src/emotion_images/emotion_stand.c 320 180 emotion_stand
   ```
3. 重新编译

### 方法2：添加新表情

1. 在`display.h`中添加新的表情类型：
   ```c
   typedef enum {
       // ... 现有表情
       EMOTION_CUSTOM,     // 自定义表情
       EMOTION_COUNT       // 更新总数
   } emotion_type_t;
   ```

2. 转换图片并添加到工程

3. 在`display.c`中添加到图片数组：
   ```c
   static const uint16_t* emotion_images[EMOTION_COUNT] = {
       // ... 现有表情
       emotion_custom,     // 自定义表情
   };
   ```

## 📝 测试清单

- [ ] Keil工程编译通过
- [ ] 下载到开发板成功
- [ ] 启动显示站立表情
- [ ] 传感器状态显示正常
- [ ] 表情切换功能正常
- [ ] 所有12种表情都能正常显示
- [ ] 显示速度可接受
- [ ] 无内存溢出或异常

## 🚀 性能优化建议

### 1. 使用DMA传输
```c
// 使用DMA加速SPI传输
// 需要在FSP中配置DMA通道
```

### 2. 图片压缩
- 考虑使用RLE压缩算法
- 减少图片数据大小
- 运行时解压缩

### 3. 按需加载
- 将图片存储在SD卡
- 需要时动态加载
- 节省Flash空间

## 📚 相关文件

- `src/display.c` - 屏幕显示模块实现
- `src/display.h` - 屏幕显示模块接口
- `src/emotion_images/` - 表情图片数据文件夹
- `tools/convert_oled_to_rgb565.py` - OLED位图转换工具
- `tools/image_converter.py` - 通用图片转换工具
- `tools/README.md` - 工具使用说明

## 💡 提示

1. **首次编译**可能需要较长时间（处理1.35MB图片数据）
2. **预览图片**可以在`src/emotion_images/`文件夹中查看
3. **颜色调整**可以修改转换脚本中的颜色配置
4. **尺寸调整**如果内存不足，可以降低图片尺寸（如160×90）

---

**版本**: v1.0  
**创建日期**: 2025-12-27  
**状态**: 代码已更新，等待Keil集成测试
