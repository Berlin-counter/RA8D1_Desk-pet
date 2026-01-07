#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
OLED单色位图转RGB565彩色图片转换工具
将曼波机器狗原项目的OLED单色位图数据转换为IPS200PRO彩色屏幕的RGB565格式

使用方法：
python convert_oled_to_rgb565.py

功能：
1. 从OLED_Data.c中提取BMP1-BMP12的单色位图数据
2. 将128×64单色位图转换为320×180彩色图片
3. 生成RGB565格式的C数组文件
"""

import re
import os
from PIL import Image

# OLED位图格式说明：
# - 尺寸：128×64像素
# - 格式：纵向8点，高位在下，先从左到右，再从上到下
# - 每个字节代表垂直的8个像素点
# - 总共：128列 × 8行 = 1024字节

def parse_oled_bitmap(data_str):
    """
    解析OLED位图数据字符串，提取十六进制数据
    """
    # 提取所有0x开头的十六进制数
    hex_pattern = r'0x[0-9A-Fa-f]{2}'
    hex_values = re.findall(hex_pattern, data_str)
    
    # 转换为整数列表
    bitmap_data = [int(val, 16) for val in hex_values]
    
    return bitmap_data

def oled_bitmap_to_image(bitmap_data, width=128, height=64):
    """
    将OLED位图数据转换为PIL图像对象
    
    OLED数据格式：
    - 纵向8点，高位在下
    - 先从左到右，再从上到下
    - 每个字节代表垂直的8个像素
    """
    # 创建黑色背景图像
    img = Image.new('RGB', (width, height), color=(0, 0, 0))
    pixels = img.load()
    
    # 解析位图数据
    for page in range(height // 8):  # 8页（每页8行）
        for col in range(width):  # 128列
            byte_index = page * width + col
            if byte_index >= len(bitmap_data):
                continue
            
            byte_value = bitmap_data[byte_index]
            
            # 解析每个bit（垂直8个像素）
            for bit in range(8):
                if byte_value & (1 << bit):  # bit为1表示白色像素
                    x = col
                    y = page * 8 + bit
                    if x < width and y < height:
                        pixels[x, y] = (255, 255, 255)  # 白色
    
    return img

def colorize_image(img, fg_color=(255, 255, 255), bg_color=(0, 0, 0)):
    """
    给单色图像上色
    """
    img_colored = Image.new('RGB', img.size, color=bg_color)
    pixels_src = img.load()
    pixels_dst = img_colored.load()
    
    for y in range(img.height):
        for x in range(img.width):
            r, g, b = pixels_src[x, y]
            # 如果是白色像素，替换为前景色
            if r > 128:
                pixels_dst[x, y] = fg_color
            else:
                pixels_dst[x, y] = bg_color
    
    return img_colored

def resize_image_keep_ratio(img, target_width, target_height):
    """
    缩放图片并保持宽高比（居中填充）
    """
    # 计算缩放比例
    scale_x = target_width / img.width
    scale_y = target_height / img.height
    scale = max(scale_x, scale_y)  # 使用较大的缩放比例，确保填满
    
    # 计算新尺寸
    new_width = int(img.width * scale)
    new_height = int(img.height * scale)
    
    # 缩放图片（使用NEAREST保持像素风格）
    img_resized = img.resize((new_width, new_height), Image.Resampling.NEAREST)
    
    # 创建目标尺寸的黑色背景
    img_final = Image.new('RGB', (target_width, target_height), color=(0, 0, 0))
    
    # 居中粘贴
    offset_x = (target_width - new_width) // 2
    offset_y = (target_height - new_height) // 2
    img_final.paste(img_resized, (offset_x, offset_y))
    
    return img_final

def rgb888_to_rgb565(r, g, b):
    """
    将RGB888转换为RGB565格式
    """
    r5 = (r >> 3) & 0x1F
    g6 = (g >> 2) & 0x3F
    b5 = (b >> 3) & 0x1F
    rgb565 = (r5 << 11) | (g6 << 5) | b5
    return rgb565

def image_to_rgb565_array(img):
    """
    将PIL图像转换为RGB565数组
    """
    rgb565_data = []
    for y in range(img.height):
        for x in range(img.width):
            r, g, b = img.getpixel((x, y))
            rgb565 = rgb888_to_rgb565(r, g, b)
            rgb565_data.append(rgb565)
    return rgb565_data

def save_rgb565_to_c_file(rgb565_data, output_path, array_name, width, height, description):
    """
    保存RGB565数据为C文件
    """
    with open(output_path, 'w', encoding='utf-8') as f:
        # 文件头
        f.write("/*********************************************************************************************************************\n")
        f.write("* 曼波机器狗 - 表情图片数据\n")
        f.write(f"* 描述: {description}\n")
        f.write(f"* 尺寸: {width}×{height}\n")
        f.write(f"* 格式: RGB565 (16位色)\n")
        f.write(f"* 来源: 原OLED单色位图转换\n")
        f.write("*********************************************************************************************************************/\n\n")
        
        f.write("#include \"zf_common_headfile.h\"\n\n")
        
        # 数组定义
        f.write(f"// RGB565图片数据（{width}×{height} = {len(rgb565_data)} 像素）\n")
        f.write(f"const uint16_t {array_name}[{len(rgb565_data)}] = {{\n")
        
        # 写入数据（每行16个）
        for i in range(0, len(rgb565_data), 16):
            f.write("    ")
            for j in range(16):
                if i + j < len(rgb565_data):
                    f.write(f"0x{rgb565_data[i+j]:04X}")
                    if i + j < len(rgb565_data) - 1:
                        f.write(", ")
            f.write("\n")
        
        f.write("};\n")
    
    # 生成头文件
    header_path = output_path.replace('.c', '.h')
    with open(header_path, 'w', encoding='utf-8') as f:
        guard_name = f"__{array_name.upper()}_H__"
        f.write(f"#ifndef {guard_name}\n")
        f.write(f"#define {guard_name}\n\n")
        f.write("#include \"zf_common_headfile.h\"\n\n")
        f.write(f"// 图片尺寸\n")
        f.write(f"#define {array_name.upper()}_WIDTH  {width}\n")
        f.write(f"#define {array_name.upper()}_HEIGHT {height}\n\n")
        f.write(f"// RGB565图片数据\n")
        f.write(f"extern const uint16_t {array_name}[{len(rgb565_data)}];\n\n")
        f.write(f"#endif // {guard_name}\n")

def extract_bmp_from_file(file_path, bmp_name):
    """
    从OLED_Data.c中提取指定的BMP数据
    """
    with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
        content = f.read()
    
    # 尝试多种匹配模式
    patterns = [
        rf'const\s+uint8_t\s+{bmp_name}\[\]\s*=\s*{{([^}}]+)}}',  # 标准格式
        rf'const\s+uint8_t\s+{bmp_name}\[\]\s*=\s*//[^\n]*\n\s*{{([^}}]+)}}',  # 带注释
        rf'{bmp_name}\[\]\s*=\s*{{([^}}]+)}}',  # 简化格式
    ]
    
    for pattern in patterns:
        match = re.search(pattern, content, re.DOTALL)
        if match:
            data_str = match.group(1)
            return parse_oled_bitmap(data_str)
    
    return None

def main():
    print("========================================")
    print("曼波机器狗 - OLED位图转RGB565工具")
    print("========================================\n")
    
    # 配置
    oled_data_path = "../../../../manbo-robot-dog-master/Hardware/OLED_Data.c"
    output_dir = "../src/emotion_images"
    target_width = 320
    target_height = 180
    
    # 表情配置（名称、数组名、描述、颜色）
    emotions = [
        ("BMP1", "emotion_stand", "站立表情", (255, 255, 255)),      # 白色
        ("BMP2", "emotion_forward", "前进表情", (0, 255, 0)),        # 绿色
        ("BMP3", "emotion_left", "左转表情", (0, 128, 255)),         # 蓝色
        ("BMP4", "emotion_right", "右转表情", (0, 255, 255)),        # 青色
        ("BMP5", "emotion_dance", "跳舞表情", (255, 255, 0)),        # 黄色
        ("BMP6", "emotion_sleep1", "睡觉1表情", (128, 128, 128)),    # 灰色
        ("BMP7", "emotion_love", "爱心表情", (255, 0, 255)),         # 洋红
        ("BMP8", "emotion_sleep2", "睡觉2表情", (128, 128, 128)),    # 灰色
        ("BMP9", "emotion_lazy", "懒腰表情", (255, 128, 0)),         # 橙色
        ("BMP10", "emotion_naughty", "调皮表情", (255, 255, 0)),     # 黄色
        ("BMP11", "emotion_shy", "害羞表情", (255, 0, 255)),         # 洋红
        ("BMP12", "emotion_cat", "猫猫表情", (0, 255, 255)),         # 青色
    ]
    
    # 检查输入文件
    if not os.path.exists(oled_data_path):
        print(f"错误: 找不到OLED_Data.c文件: {oled_data_path}")
        print("请确保曼波机器狗原项目在正确的位置")
        return
    
    # 创建输出目录
    os.makedirs(output_dir, exist_ok=True)
    
    # 转换每个表情
    success_count = 0
    for bmp_name, array_name, description, fg_color in emotions:
        print(f"[{success_count+1}/12] 转换: {description} ({bmp_name})...")
        
        # 提取OLED位图数据
        bitmap_data = extract_bmp_from_file(oled_data_path, bmp_name)
        if bitmap_data is None:
            print(f"  ⚠️  警告: 未找到{bmp_name}数据")
            continue
        
        if len(bitmap_data) != 1024:
            print(f"  ⚠️  警告: {bmp_name}数据长度不正确 ({len(bitmap_data)} != 1024)")
            continue
        
        # 转换为PIL图像
        img = oled_bitmap_to_image(bitmap_data)
        
        # 上色
        img_colored = colorize_image(img, fg_color=fg_color, bg_color=(0, 0, 0))
        
        # 缩放到目标尺寸
        img_resized = resize_image_keep_ratio(img_colored, target_width, target_height)
        
        # 转换为RGB565
        rgb565_data = image_to_rgb565_array(img_resized)
        
        # 保存为C文件
        output_path = os.path.join(output_dir, f"{array_name}.c")
        save_rgb565_to_c_file(rgb565_data, output_path, array_name, 
                             target_width, target_height, description)
        
        # 保存预览图片（可选）
        preview_path = os.path.join(output_dir, f"{array_name}_preview.png")
        img_resized.save(preview_path)
        
        print(f"  ✓ 完成: {output_path}")
        print(f"  ✓ 预览: {preview_path}")
        success_count += 1
    
    print(f"\n========================================")
    print(f"转换完成！成功: {success_count}/12")
    print(f"输出目录: {output_dir}")
    print(f"========================================\n")
    
    if success_count == 12:
        print("下一步：")
        print("1. 在Keil工程中添加生成的.c文件")
        print("2. 在display.c中包含对应的.h文件")
        print("3. 修改Display_ShowEmotion()函数使用图片数据")
        print("4. 编译并测试")

if __name__ == "__main__":
    main()
