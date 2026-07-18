# K015 - 自动重连三Timer协作模式

## 背景
FTP上传组件需要处理三种不同时间维度的自动行为：连接保活、断线重连、配置自动保存。三种行为由三个独立Timer协作完成。

## 三Timer架构

```
┌─────────────────────────────────────────────────┐
│              FileTransferComponent               │
│                                                   │
│  m_healthTimer (15s) ──── 保活检测                │
│       ↓ TCP连接验证FTP端口(+220响应)               │
│       ↓ 失败 → onConnectionLost()                 │
│                                                   │
│  m_reconnectTimer (5s) ── 自动重连                │
│       ↓ 尝试FTP登录 → 成功则恢复连接              │
│       ↓ 失败 → 继续等待下一周期                    │
│                                                   │
│  m_autoSaveTimer (500ms) ─ 配置去抖保存           │
│       ↓ 用户停止输入后500ms保存                   │
│       ↓ 连续修改只触发一次保存                    │
└─────────────────────────────────────────────────┘
```

### 1. m_healthTimer（保活检测）
- **间隔：** 15000ms（15秒）
- **触发条件：** 连接状态为"已连接"
- **动作：** TCP连接FTP控制端口 → 读取220欢迎消息
- **失败处理：** 调用 `onConnectionLost()`

```cpp
void FileTransferComponent::onHealthCheckTimer() {
    if (!m_nexusConnected) { m_healthTimer->stop(); return; }

    QTcpSocket checkSock;
    checkSock.setProxy(QNetworkProxy::NoProxy);
    checkSock.connectToHost(host, port);
    if (!checkSock.waitForConnected(3000))
        return onConnectionLost("FTP服务器不可达");
    if (!readFtpResponse(checkSock, 220))
        return onConnectionLost("FTP服务器无响应");
    checkSock.disconnectFromHost();
}
```

### 2. m_reconnectTimer（自动重连）
- **间隔：** 5000ms（5秒）
- **触发条件：** 连接断开且设置了自动重连
- **动作：** 尝试完整FTP登录流程
- **成功后：** 停止重连定时器，恢复上传队列

```cpp
void FileTransferComponent::onReconnectTimer() {
    // 尝试FTP登录
    if (ftpLogin()) {
        m_nexusConnected = true;
        m_reconnectTimer->stop();
        m_healthTimer->start();
        processQueue();  // 恢复队列处理
    }
}
```

### 3. m_autoSaveTimer（配置自动保存）
- **间隔：** 500ms（去抖）
- **触发条件：** 任何设置项的值变化（信号触发）
- **动作：** 停止上次定时器 → 重新启动500ms → 到时保存

```cpp
// 设置页构造函数中
connect(edit, &QLineEdit::textChanged, this, &SettingsPage::onSettingChanged);
// ...
void SettingsPage::onSettingChanged() {
    m_autoSaveTimer->start();  // 重启去抖定时器
}

void SettingsPage::onAutoSave() {
    saveSettings();  // 实际保存到QSettings
}
```

## 关键陷阱
1. **m_autoSaveTimer 创建时机：** 必须在 `buildUi()` **之前**创建，因为 `loadSettings()`（buildUi中触发信号）会访问它
2. **m_healthTimer 需等待连接建立后启动**：不能一开始就运行
3. **m_reconnectTimer 需限制最大尝试次数：** 防止无限重连
4. **三个Timer都有独立的 `stop()` 条件**，各自负责自己的生命周期

## 相关文件
- `Code/patron-edge/components/transfer/FileTransferComponent.cpp/h`
- `Code/patron-edge/ui/pages/SettingsPage.cpp/h`
