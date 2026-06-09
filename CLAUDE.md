# CLAUDE.md

本文件为 Claude Code (claude.ai/code) 在此仓库中工作时提供指导。

## 构建命令

**一键构建（Windows）：**
```cmd
build.cmd
```

**手动构建：**
```bash
conan install . --output-folder build --build=missing
cmake -S . -B build -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_POLICY_DEFAULT_CMP0091=NEW
cmake --build build --config Release
```

**产物路径：** `build/server/Release/server.exe`、`build/client/Release/client.exe`

项目无测试。

## 依赖管理

- **Conan 2** 仅管理 Crow（`crowcpp-crow/1.3.2`，见 `conanfile.py`）
- **Qt 6.8.3** 通过官方安装器安装于 `C:/Qt/6.8.3/msvc2022_64`，不走 Conan。`server/CMakeLists.txt` 和 `client/CMakeLists.txt` 中硬编码了 `Qt6_DIR` 和 `windeployqt` 路径
- `windeployqt` 作为两个目标的 POST_BUILD 步骤自动运行，将 Qt DLL 复制到 exe 旁边

## 架构

服务端和客户端是独立可执行文件，通过 WebSocket JSON 协议通信：

- **Server**（`server/`）：后台线程运行 Crow HTTP/WebSocket 服务器，主线程运行 Qt Widgets UI。将收到的每条消息广播给所有已连接客户端。UI 提供文本输入框用于手动发送 `{"type":"notification"}` 通知
- **Client**（`client/`）：Qt Widgets 应用，通过 `WebSocketClient` 封装类使用 `QWebSocket`。连接 `ws://localhost:8080/ws`，连接后发送 `{"type":"register"}`，在日志区显示收到的消息

### 跨线程模型（服务端）

```
主线程:    QApplication 事件循环 → UI 控件、发送按钮
Crow 线程: crow::SimpleApp::run() → WebSocket onopen/onmessage/onclose 回调
```

共享状态：`ServerWindow::clients`（`unordered_set<crow::websocket::connection*>`）+ `clients_mutex`（均为 public 成员）

- Crow→Qt：`notifyClient*()` 方法使用 `QMetaObject::invokeMethod(this, ..., Qt::QueuedConnection)` 安全地从 Crow 工作线程更新 UI
- Qt→Crow：`onSendClicked()` 加锁 `clients_mutex` 后遍历 `clients` 调用 `conn->send_text()`

### 关键：crow.h 头文件包含顺序

**`#include <crow.h>` 必须在所有 Qt 头文件之前**。Crow 和 Qt 都定义了 `signals`、`slots`、`emit` 等同名宏，顺序错误会导致 `crow/app.h` 处出现编译错误。

## 通信协议

WebSocket 端口 8080，路径 `/ws`，JSON 文本帧：

| type | 方向 | 说明 |
|---|---|---|
| `register` | 客户端→服务器→广播 | 设备上线注册，携带 `device_name` |
| `notification` | 服务端 UI→广播 | 服务端手动通知，携带 `content` |
| `broadcast` | 客户端→服务器→广播 | 客户端消息转发 |
