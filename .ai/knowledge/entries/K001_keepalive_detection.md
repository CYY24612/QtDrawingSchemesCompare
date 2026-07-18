# K001 - Core连接按钮空闲时无法检测服务器断开

## 问题现象
关闭 Patron Nexus 服务器后，Patron Connect 的 "Core连接" 按钮仍显示 "已连接" 状态，长时间不更新。

## 排查过程
1. 追踪 `m_nexusConnected` 布尔标志的变化路径
2. 发现该标志仅在两处被设为 `false`：用户手动点击断开、`uploadViaFtp()` 失败
3. 当队列为空（所有文件已上传完毕）或者没有新文件产生时，`uploadViaFtp()` 永远不会被调用
4. 服务器断开后没有任何代码去验证连接是否仍然有效

## 根本原因
连接状态缺乏保活（keep-alive）机制。`m_nexusConnected = true` 之后，系统仅在**有文件需要上传时**才会尝试 FTP 操作并验证连接；空闲时段内服务器断开完全无法被感知。

## 解决方案
添加一个保活检测定时器 `m_healthTimer`（15 秒间隔），在连接状态下定期执行：
1. TCP 连接 FTP 控制端口
2. 读取 220 欢迎消息
3. 若任一失败，调用统一的 `onConnectionLost()` 方法：
   - 设置 `m_nexusConnected = false`
   - 停止保活定时器
   - 发布 `NexusDisconnectedEvent` 通知 UI 回退按钮状态
   - 启动自动重连定时器（5 秒）

## 关键代码

**FileTransferComponent.h 新增成员：**
```cpp
QTimer *m_healthTimer = nullptr;
void onHealthCheckTimer();
void onConnectionLost(const QString &reason);
static constexpr int kHealthCheckIntervalMs = 15000;
```

**保活检测实现（FileTransferComponent.cpp）：**
```cpp
void FileTransferComponent::onHealthCheckTimer()
{
    if (!m_nexusConnected) { m_healthTimer->stop(); return; }

    QString host = resolveFtpHost();
    if (host.isEmpty()) return;

    QSettings s("Patron", "PatronConnect");
    quint16 port = static_cast<quint16>(s.value("ftp/port", "2121").toUInt());

    QTcpSocket checkSock;
    checkSock.setProxy(QNetworkProxy::NoProxy);
    checkSock.connectToHost(host, port);
    if (!checkSock.waitForConnected(3000))
        return onConnectionLost("FTP 服务器不可达");

    if (!readFtpResponse(checkSock, 220))
        return onConnectionLost("FTP 服务器无响应");

    checkSock.disconnectFromHost();
}

void FileTransferComponent::onConnectionLost(const QString &reason)
{
    if (!m_nexusConnected) return;
    m_nexusConnected = false;
    m_healthTimer->stop();
    PATRON_PUBLISH((NexusDisconnectedEvent{ reason.toUtf8().constData() }));
    PATRON_PUBLISH((Patron::StatusMessageEvent{ "Core 连接断开：" + reason, 3000 }));

    QSettings autoS("Patron", "PatronConnect");
    if (autoS.value("nexus/auto_reconnect", true).toBool())
        m_reconnectTimer->start();
}
```

## 相关文件
- `Code/patron-edge/components/transfer/FileTransferComponent.cpp`
- `Code/patron-edge/components/transfer/FileTransferComponent.h`
