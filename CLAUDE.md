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
- Server 依赖 Qt 模块：`Core`、`Quick`、`QuickControls2`、`QuickLayouts`
- Client 依赖 Qt 模块：`Core`、`Quick`、`QuickControls2`、`QuickLayouts`、`WebSockets`
- `windeployqt` 带 `--qmldir` 参数指向 QML 源文件目录（`server/qml`、`client/qml`），以便 windeployqt 扫描 QML import 并部署对应的 QML 模块文件。QML 虽通过 `.qrc` 编译进二进制，但运行时仍需要 QtQuick/Controls/Layouts 等模块的 `qmldir` + 插件 DLL

## 架构

服务端和客户端是独立可执行文件，通过 WebSocket JSON 协议通信：

- **Server**（`server/`）：后台线程运行 Crow HTTP/WebSocket 服务器，主线程运行 Qt Quick (QML) UI。将收到的每条消息广播给所有已连接客户端。UI 提供文本输入框用于手动发送 `{"type":"notification"}` 通知
- **Client**（`client/`）：Qt Quick (QML) 应用，通过 `WebSocketClient` 封装类使用 `QWebSocket`。连接 `ws://localhost:8080/ws`，连接后发送 `{"type":"register"}`，在日志区显示收到的消息

### C++ / QML 分层

每个可执行文件都有一个 C++ "Backend" 对象（`QObject`），通过 `engine.rootContext()->setContextProperty()` 暴露给 QML：

```
QML UI (xxx.qml)  ←→  Backend (QObject)  ←→  网络 / 业务逻辑
  属性绑定                 Q_PROPERTY              WebSocket / Crow
  信号处理                 Q_INVOKABLE slots
```

- **ServerBackend**（`serverbackend.h/.cpp`）：管理客户端连接集合、消息广播、日志模型。QML 通过 `backend.statusText`、`backend.logModel`、`backend.notificationText` 绑定到 UI
- **ClientBackend**（`clientbackend.h/.cpp`）：封装 `WebSocketClient`，管理连接状态、设备名、日志。QML 通过 `backend.connected` 驱动按钮文字和状态颜色

日志使用 `QStringList` 作为模型，QML 端通过 `ListView` 展示，自动滚动到底部。

### 跨线程模型（服务端）

```
主线程:    QGuiApplication / QML 引擎 → QML UI 渲染与交互
Crow 线程: crow::SimpleApp::run() → WebSocket onopen/onmessage/onclose 回调
```

共享状态：`ServerBackend::m_clients`（`unordered_set<crow::websocket::connection*>`）+ `m_clientsMutex`（均为 private 成员，通过 public 方法访问）

- Crow→QML：`notifyClient*()` 方法使用 `QMetaObject::invokeMethod(this, [this]{...}, Qt::QueuedConnection)` 安全地从 Crow 工作线程更新 Q_PROPERTY 值，QML 绑定自动反映变更
- QML→Crow：`sendNotification()` slot 加锁 `m_clientsMutex` 后遍历 `m_clients` 调用 `conn->send_text()`

### 关键：crow.h 头文件包含顺序

**`#include <crow.h>` 必须在所有 Qt 头文件之前**。Crow 和 Qt 都定义了 `signals`、`slots`、`emit` 等同名宏，顺序错误会导致 `crow/app.h` 处出现编译错误。

## 通信协议

WebSocket 端口 8080，路径 `/ws`，JSON 文本帧：

| type | 方向 | 说明 |
|---|---|---|
| `register` | 客户端→服务器→广播 | 设备上线注册，携带 `device_name` |
| `notification` | 服务端 UI→广播 | 服务端手动通知，携带 `content` |
| `broadcast` | 客户端→服务器→广播 | 客户端消息转发 |
