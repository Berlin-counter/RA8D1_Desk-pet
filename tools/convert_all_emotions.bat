@echo off
REM 批量转换所有表情图片为RGB565格式
REM 使用方法：
REM 1. 将12张表情图片放在 images/ 文件夹中
REM 2. 图片命名：emotion_stand.png, emotion_forward.png, 等等
REM 3. 运行此脚本

echo ========================================
echo 曼波机器狗 - 表情图片批量转换工具
echo ========================================
echo.

REM 检查Python是否安装
python --version >nul 2>&1
if errorlevel 1 (
    echo 错误: 未检测到Python，请先安装Python 3.x
    pause
    exit /b 1
)

REM 检查Pillow是否安装
python -c "import PIL" >nul 2>&1
if errorlevel 1 (
    echo 正在安装Pillow库...
    pip install pillow
)

REM 创建输出目录
if not exist "..\src\emotion_images" mkdir "..\src\emotion_images"

REM 转换12种表情图片（320×180）
echo 开始转换表情图片...
echo.

set WIDTH=320
set HEIGHT=180

REM 1. 站立表情
if exist "images\emotion_stand.png" (
    echo [1/12] 转换: 站立表情...
    python image_converter.py images\emotion_stand.png ..\src\emotion_images\emotion_stand.c %WIDTH% %HEIGHT% emotion_stand
)

REM 2. 前进表情
if exist "images\emotion_forward.png" (
    echo [2/12] 转换: 前进表情...
    python image_converter.py images\emotion_forward.png ..\src\emotion_images\emotion_forward.c %WIDTH% %HEIGHT% emotion_forward
)

REM 3. 左转表情
if exist "images\emotion_left.png" (
    echo [3/12] 转换: 左转表情...
    python image_converter.py images\emotion_left.png ..\src\emotion_images\emotion_left.c %WIDTH% %HEIGHT% emotion_left
)

REM 4. 右转表情
if exist "images\emotion_right.png" (
    echo [4/12] 转换: 右转表情...
    python image_converter.py images\emotion_right.png ..\src\emotion_images\emotion_right.c %WIDTH% %HEIGHT% emotion_right
)

REM 5. 跳舞表情
if exist "images\emotion_dance.png" (
    echo [5/12] 转换: 跳舞表情...
    python image_converter.py images\emotion_dance.png ..\src\emotion_images\emotion_dance.c %WIDTH% %HEIGHT% emotion_dance
)

REM 6. 睡觉1表情
if exist "images\emotion_sleep1.png" (
    echo [6/12] 转换: 睡觉1表情...
    python image_converter.py images\emotion_sleep1.png ..\src\emotion_images\emotion_sleep1.c %WIDTH% %HEIGHT% emotion_sleep1
)

REM 7. 爱心表情
if exist "images\emotion_love.png" (
    echo [7/12] 转换: 爱心表情...
    python image_converter.py images\emotion_love.png ..\src\emotion_images\emotion_love.c %WIDTH% %HEIGHT% emotion_love
)

REM 8. 睡觉2表情
if exist "images\emotion_sleep2.png" (
    echo [8/12] 转换: 睡觉2表情...
    python image_converter.py images\emotion_sleep2.png ..\src\emotion_images\emotion_sleep2.c %WIDTH% %HEIGHT% emotion_sleep2
)

REM 9. 懒腰表情
if exist "images\emotion_lazy.png" (
    echo [9/12] 转换: 懒腰表情...
    python image_converter.py images\emotion_lazy.png ..\src\emotion_images\emotion_lazy.c %WIDTH% %HEIGHT% emotion_lazy
)

REM 10. 调皮表情
if exist "images\emotion_naughty.png" (
    echo [10/12] 转换: 调皮表情...
    python image_converter.py images\emotion_naughty.png ..\src\emotion_images\emotion_naughty.c %WIDTH% %HEIGHT% emotion_naughty
)

REM 11. 害羞表情
if exist "images\emotion_shy.png" (
    echo [11/12] 转换: 害羞表情...
    python image_converter.py images\emotion_shy.png ..\src\emotion_images\emotion_shy.c %WIDTH% %HEIGHT% emotion_shy
)

REM 12. 猫猫表情
if exist "images\emotion_cat.png" (
    echo [12/12] 转换: 猫猫表情...
    python image_converter.py images\emotion_cat.png ..\src\emotion_images\emotion_cat.c %WIDTH% %HEIGHT% emotion_cat
)

echo.
echo ========================================
echo 转换完成！
echo 输出目录: ..\src\emotion_images\
echo ========================================
echo.
echo 下一步：
echo 1. 在Keil工程中添加生成的.c文件
echo 2. 在display.c中包含对应的.h文件
echo 3. 使用ips200pro_show_image()显示图片
echo.
pause
