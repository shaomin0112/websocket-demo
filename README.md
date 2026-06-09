# WebSocket Demo

一个基于 **CrowCpp** + **Qt6** 的 WebSocket 通信演示项目。

- **Server**: Qt6 图形界面 + Crow WebSocket 广播服务器，支持从 UI 手动发送通知
- **Client**: Qt6 图形界面客户端，使用 QWebSocket 连接服务器

## 项目结构

```
websocket-demo/
├── build.cmd                 # Windows 一键构建脚本
├── conanfile.py              # Conan 2 依赖管理（Crow）
├── CMakeLists.txt            # 根 CMake 配置
├── server/
│   ├── CMakeLists.txt
│   ├── include/
│   │   └── serverwindow.h       # 服务端 Qt 窗口
│   └── src/
│       ├── main.cpp             # Crow + QApplication 启动入口
│       └── serverwindow.cpp     # 服务端 UI 实现
├── client/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── mainwindow.h         # 客户端主窗口
│   │   └── websocketclient.h    # QWebSocket 封装
│   └── src/
│       ├── main.cpp
│       ├── mainwindow.cpp
│       └── websocketclient.cpp
└── README.md
```

## 前置要求

| 依赖 | 版本 | 说明 |
|---|---|---|
| CMake | >= 3.20 | 构建系统 |
| Conan | >= 2.0 | C++ 包管理器（管理 Crow） |
| Qt | 6.8.3 | 本地安装，需包含 `msvc2022_64` + `QtWebSockets` 模块 |
| MSVC | 2022 | C++17 编译器 |

## 构建

### 方式一：一键构建（推荐）

```cmd
build.cmd
```

### 方式二：手动构建

```bash
# 1. 安装依赖（Crow 从 ConanCenter 下载预编译包）
conan install . --output-folder build --build=missing

# 2. 配置 CMake
cmake -S . -B build -G "Visual Studio 17 2022" ^
    -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake ^
    -DCMAKE_POLICY_DEFAULT_CMP0091=NEW

# 3. 编译
cmake --build build --config Release
```

## 运行

```
# 1. 启动服务端
build\server\Release\server.exe

# 2. 启动客户端（可开多个）
build\client\Release\client.exe
```

## 功能说明

### 服务端 UI

- 实时显示连接的客户端数量
- 事件日志（客户端连接/断开/收到的消息）
- 文本输入框 + 「发送通知」按钮，向所有客户端广播通知

### 客户端 UI

- 输入设备名和服务器地址
- 点击「连接」后自动发送注册消息
- 实时显示收到的广播消息和通知

## 通信协议

客户端与服务器之间通过 JSON 文本帧通信：

### 客户端 → 服务器

```json
{"type": "register", "device_name": "传感器-A"}
```

### 服务器 → 客户端

服务器将客户端消息原样广播，同时支持从 UI 发送通知：

```json
{"type": "notification", "content": "这是一条通知"}
```

### 消息类型

| type | 方向 | 说明 |
|---|---|---|
| `register` | 客户端 → 服务器 → 广播 | 设备上线注册 |
| `notification` | 服务器 UI → 广播 | 服务端手动通知 |
| `broadcast` | 客户端 → 服务器 → 广播 | 客户端消息转发 |

## 测试流程

1. 启动 `server.exe`，出现服务端 UI 窗口
2. 启动 `client.exe` A，输入设备名 `传感器-A`，点击「连接」
3. 启动 `client.exe` B，输入设备名 `传感器-B`，点击「连接」
4. 两个客户端都能看到对方上线的通知
5. 在服务端输入框输入通知内容，点击「发送通知」，所有客户端收到通知
