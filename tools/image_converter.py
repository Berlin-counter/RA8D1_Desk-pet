#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
图片转RGB565格式转换工具
用于将图片转换为IPS200PRO屏幕可用的RGB565格式C数组

使用方法：
1. 安装依赖：pip install pillow
2. 运行脚本：python image_converter.py input.png output.c 320 180
   参数说明：
   - input.png: 输入图片文件
   - output.c: 输出C文件
   - 320: 目标宽度
   - 180: 目标高度

注意事项：
- 图片会自动缩放到目标尺寸（保持宽高比，居中裁剪）
- 输出格式为RGB565（16位色）
- 生成的数组可直接用于IPS200PRO屏幕显示
"""

import sys
from PIL import Image
import os

def rgb888_to_rgb565(r, g, b):
    """
    将RGB888转换为RGB565格式
    RGB888: R(8bit) G(8bit) B(8bit)
    RGB565: R(5bit) G(6bit) B(5bit)
    """
    r5 = (r >> 3) & 0x1F  # 取高5位
    g6 = (g >> 2) & 0x3F  # 取高6位
    b5 = (b >> 3) & 0x1F  # 取高5位
    
    # 组合成RGB565（16位）
    rgb565 = (r5 << 11) | (g6 << 5) | b5
    return rgb565

def resize_image_keep_ratio(img, target_width, target_height):
    """
    缩放图片并保持宽高比（居中裁剪）
    """
    # 计算缩放比例
    img_ratio = img.width / img.height
    target_ratio = target_width / target_height
    
    if img_ratio > target_ratio:
        # 图片更宽，按高度缩放
        new_height = target_height
        new_width = int(target_height * img_ratio)
    else:
        # 图片更高，按宽度缩放
        new_width = target_width
        new_height = int(target_width / img_ratio)
    
    # 缩放图片
    img_resized = img.resize((new_width, new_height), Image.Resampling.LANCZOS)
    
    # 居中裁剪
    left = (new_width - target_width) // 2
    top = (new_height - target_height) // 2
    right = left + target_width
    bottom = top + target_height
    
    img_cropped = img_resized.crop((left, top, right, bottom))
    
    return img_cropped

def convert_image_to_rgb565(input_path, output_path, width, height, array_name="image_data"):
    """
    将图片转换为RGB565格式的C数组
    """
    try:
        # 打开图片
        img = Image.open(input_path)
        print(f"原始图片尺寸: {img.width}×{img.height}")
        
        # 转换为RGB模式（去除Alpha通道）
        if img.mode != 'RGB':
            img = img.convert('RGB')
        
        # 缩放图片（保持宽高比）
        img = resize_image_keep_ratio(img, width, height)
        print(f"目标图片尺寸: {img.width}×{img.height}")
        
        # 转换为RGB565数组
        rgb565_data = []
        for y in range(height):
            for x in range(width):
                r, g, b = img.getpixel((x, y))
                rgb565 = rgb888_to_rgb565(r, g, b)
                rgb565_data.append(rgb565)
        
        # 生成C代码
        with open(output_path, 'w', encoding='utf-8') as f:
            # 文件头注释
            f.write("/*********************************************************************************************************************\n")
            f.write("* 图片数据 - RGB565格式\n")
            f.write(f"* 原始文件: {os.path.basename(input_path)}\n")
            f.write(f"* 尺寸: {width}×{height}\n")
            f.write(f"* 格式: RGB565 (16位色)\n")
            f.write(f"* 数据大小: {len(rgb565_data)} 像素 = {len(rgb565_data) * 2} 字节\n")
            f.write("*********************************************************************************************************************/\n\n")
            
            f.write("#include \"zf_common_headfile.h\"\n\n")
            
            # 数组定义
            f.write(f"// 图片尺寸\n")
            f.write(f"#define {array_name.upper()}_WIDTH  {width}\n")
            f.write(f"#define {array_name.upper()}_HEIGHT {height}\n\n")
            
            f.write(f"// RGB565图片数据（{width}×{height} = {len(rgb565_data)} 像素）\n")
            f.write(f"const uint16_t {array_name}[{len(rgb565_data)}] = {{\n")
            
            # 写入数据（每行16个数据）
            for i in range(0, len(rgb565_data), 16):
                f.write("    ")
                for j in range(16):
                    if i + j < len(rgb565_data):
                        f.write(f"0x{rgb565_data[i+j]:04X}")
                        if i + j < len(rgb565_data) - 1:
                            f.write(", ")
                f.write("\n")
            
            f.write("};\n")
        
        print(f"转换完成！输出文件: {output_path}")
        print(f"数组名称: {array_name}")
        print(f"数据大小: {len(rgb565_data)} 像素 = {len(rgb565_data) * 2} 字节")
        
        # 生成对应的头文件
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
        
        print(f"头文件: {header_path}")
        
    except Exception as e:
        print(f"错误: {e}")
        return False
    
    return True

def main():
    if len(sys.argv) < 5:
        print("用法: python image_converter.py <输入图片> <输出C文件> <宽度> <高度> [数组名称]")
        print("示例: python image_converter.py emotion_stand.png emotion_stand.c 320 180 emotion_stand")
        sys.exit(1)
    
    input_path = sys.argv[1]
    output_path = sys.argv[2]
    width = int(sys.argv[3])
    height = int(sys.argv[4])
    array_name = sys.argv[5] if len(sys.argv) > 5 else "image_data"
    
    if not os.path.exists(input_path):
        print(f"错误: 输入文件不存在: {input_path}")
        sys.exit(1)
    
    convert_image_to_rgb565(input_path, output_path, width, height, array_name)

if __name__ == "__main__":
    main()
