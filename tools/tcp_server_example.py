#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
曼波机器狗 - TCP服务器示例
用于测试WiFi通信功能

功能：
1. 监听TCP连接（默认端口8080）
2. 接收机器狗状态数据
3. 发送控制指令
4. 实时显示通信日志

使用方法：
1. 修改服务器IP地址（在wifi_control.h中）
2. 运行此脚本：python tcp_server_example.py
3. 机器狗会自动连接到服务器
4. 在控制台输入指令（w/s/a/d/r等）控制机器狗

依赖：
- Python 3.6+
- 无需额外库（使用标准库）
"""

import socket
import threading
import time
import json
from datetime import datetime

# ========== 配置参数 ==========
SERVER_IP = '0.0.0.0'  # 监听所有网络接口
SERVER_PORT = 8080      # 服务器端口
BUFFER_SIZE = 1024      # 接收缓冲区大小

# ========== 全局变量 ==========
client_socket = None
client_address = None
running = True

# ========== 指令说明 ==========
COMMANDS = {
    '1': '站立',
    'w': '前进',
    's': '后退',
    'a': '左转',
    'd': '右转',
    'q': '前后摇摆',
    'e': '左右摇摆',
    'r': '跳舞',
    'h': '打招呼',
    '2': '睡觉',
    'p': '唤醒',
    'm': '自动模式',
    'n': '手动模式',
    '?': '查询状态',
    '!': '紧急停止',
    '#': '重启'
}

def print_banner():
    """打印欢迎信息"""
    print("=" * 60)
    print("   曼波机器狗 - TCP服务器")
    print("   Manbo Robot Dog - TCP Server")
    print("=" * 60)
    print(f"服务器地址: {SERVER_IP}:{SERVER_PORT}")
    print(f"启动时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    print("=" * 60)
    print("\n等待机器狗连接...\n")

def print_commands():
    """打印指令列表"""
    print("\n" + "=" * 60)
    print("可用指令：")
    print("-" * 60)
    for cmd, desc in COMMANDS.items():
        print(f"  {cmd} - {desc}")
    print("=" * 60)
    print("输入指令后按回车发送，输入 'quit' 退出服务器\n")

def handle_client(sock, addr):
    """处理客户端连接"""
    global client_socket, client_address
    
    client_socket = sock
    client_address = addr
    
    print(f"\n[连接] 机器狗已连接: {addr[0]}:{addr[1]}")
    print(f"[时间] {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    print_commands()
    
    try:
        while running:
            # 接收数据
            data = sock.recv(BUFFER_SIZE)
            if not data:
                break
            
            # 解析数据
            message = data.decode('utf-8', errors='ignore').strip()
            timestamp = datetime.now().strftime('%H:%M:%S')
            
            # 打印接收到的数据
            print(f"\n[{timestamp}] 收到数据:")
            
            # 尝试解析JSON格式
            if message.startswith('{'):
                try:
                    status = json.loads(message)
                    print(f"  时间戳: {status.get('ts', 'N/A')}")
                    print(f"  模式: {'自动' if status.get('mode') == 1 else '手动'}")
                    print(f"  距离: {status.get('dist', 'N/A')} cm")
                    print(f"  红外: 前{status.get('ir', [0,0,0,0])[0]} "
                          f"后{status.get('ir', [0,0,0,0])[1]} "
                          f"左{status.get('ir', [0,0,0,0])[2]} "
                          f"右{status.get('ir', [0,0,0,0])[3]}")
                    print(f"  表情: {status.get('emotion', 'N/A')}")
                    print(f"  电量: {status.get('battery', 'N/A')}%")
                except json.JSONDecodeError:
                    print(f"  原始数据: {message}")
            else:
                print(f"  原始数据: {message}")
            
            print("-" * 60)
            
    except Exception as e:
        print(f"\n[错误] 连接异常: {e}")
    finally:
        print(f"\n[断开] 机器狗已断开: {addr[0]}:{addr[1]}")
        print(f"[时间] {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        sock.close()
        client_socket = None
        client_address = None

def send_command(cmd):
    """发送指令到机器狗"""
    global client_socket
    
    if client_socket is None:
        print("[错误] 机器狗未连接！")
        return False
    
    try:
        client_socket.send(cmd.encode('utf-8'))
        timestamp = datetime.now().strftime('%H:%M:%S')
        desc = COMMANDS.get(cmd, '未知指令')
        print(f"[{timestamp}] 发送指令: {cmd} ({desc})")
        return True
    except Exception as e:
        print(f"[错误] 发送失败: {e}")
        return False

def input_thread():
    """输入线程，处理用户输入"""
    global running
    
    while running:
        try:
            cmd = input()
            
            if cmd.lower() == 'quit':
                print("\n正在关闭服务器...")
                running = False
                break
            
            if cmd in COMMANDS:
                send_command(cmd)
            elif cmd:
                print(f"[警告] 无效指令: {cmd}")
                print("输入有效指令或 'quit' 退出")
        except EOFError:
            break
        except KeyboardInterrupt:
            print("\n\n正在关闭服务器...")
            running = False
            break

def main():
    """主函数"""
    global running
    
    # 打印欢迎信息
    print_banner()
    
    # 创建TCP服务器
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    
    try:
        # 绑定地址和端口
        server_socket.bind((SERVER_IP, SERVER_PORT))
        server_socket.listen(1)
        server_socket.settimeout(1.0)  # 设置超时，以便可以响应退出信号
        
        # 启动输入线程
        input_thread_obj = threading.Thread(target=input_thread, daemon=True)
        input_thread_obj.start()
        
        # 主循环：接受连接
        while running:
            try:
                client_sock, client_addr = server_socket.accept()
                
                # 为每个客户端创建处理线程
                client_thread = threading.Thread(
                    target=handle_client,
                    args=(client_sock, client_addr),
                    daemon=True
                )
                client_thread.start()
                
            except socket.timeout:
                continue
            except Exception as e:
                if running:
                    print(f"[错误] 接受连接失败: {e}")
        
    except Exception as e:
        print(f"[错误] 服务器启动失败: {e}")
    finally:
        server_socket.close()
        print("\n服务器已关闭")
        print("=" * 60)

if __name__ == '__main__':
    try:
        main()
    except KeyboardInterrupt:
        print("\n\n服务器已停止")
