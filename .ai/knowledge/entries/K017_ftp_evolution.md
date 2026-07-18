# K017 - 文件传输技术演进史

## 背景
Patron Connect 到 Patron Nexus 的文件上传机制经历了三次重大迭代才稳定运行。

## 演进路径

### Phase 1: QNetworkAccessManager + ftp://（失败）
**尝试：** 使用 Qt5 的 `QNetworkAccessManager::put()` 通过 `ftp://` URL 上传文件
**结果：** Qt5 的 QNetworkAccessManager **只支持 ftp:// 下载，不支持上传**
**失败原因：** Qt5 文档未明确说明此限制，代码编译运行无错但 PUT 请求静默失败

### Phase 2: raw QTcpSocket + FTP PASV/STOR
**方案：** 使用 raw QTcpSocket 自行实现 FTP 协议
```cpp
// FTP 控制连接
sock->connectToHost(host, port);        // 连接
readResponse(sock, 220);                // 等待欢迎消息
sendCommand(sock, "USER patron");       // 用户名
readResponse(sock, 331);                // 需要密码
sendCommand(sock, "PASS connect");      // 密码
readResponse(sock, 230);                // 登录成功
sendCommand(sock, "TYPE I");            // 二进制传输
readResponse(sock, 200);                // OK

// PASV 模式 - 服务器开放数据端口
sendCommand(sock, "PASV");
readResponse(sock, 227);                // (h1,h2,h3,h4,p1,p2)

// 数据连接
QTcpSocket dataSock;
dataSock.connectToHost(ip, port);
sendCommand(sock, "STOR " + filename);  // 开始上传
dataSock.write(fileData);               // 发送文件
dataSock.waitForBytesWritten();
dataSock.disconnectFromHost();
readResponse(sock, 226);                // 传输完成
```

### Phase 2.1 — 代理问题（hotfix）
**问题：** `QTcpSocket` 默认走系统代理，局域网IP被代理拦截
**修复：** `socket->setProxy(QNetworkProxy::NoProxy)`

### Phase 2.2 — PASV 0.0.0.0（hotfix）
**问题：** Nexus 监听全接口时 `localAddress()` 返回 `0.0.0.0`
**修复：** PASV响应中 `ip==0` 时回退 `127.0.0.1`

### Phase 2.3 — 默认凭据错误（hotfix）
**问题：** 客户端用Windows用户名"Administrator"登录 → Nexus 期望 patron/connect
**修复：** 设置页默认值改为 patron/connect

### Phase 2.4 — 端口冲突（hotfix）
**问题：** 端口21被FileZilla或系统FTP占用
**修复：** Connect端使用2121端口

### Phase 3: 保活检测 + 自动重连（稳定化）
**问题：** 空闲时无法感知服务器断开
**方案：** 加入三Timer模型（详见 K015）

## 关键代码
```cpp
// 代理绕过（必须在connectToHost之前设置）
socket->setProxy(QNetworkProxy::NoProxy);

// PASV地址回退
quint32 ip = addr.toIPv4Address();
if (ip == 0) {
    ip = QHostAddress(QHostAddress::LocalHost).toIPv4Address();
}

// FTP响应读取（通用）
bool readFtpResponse(QTcpSocket *sock, int expectedCode) {
    if (!sock->waitForReadyRead(5000)) return false;
    QByteArray resp = sock->readAll();
    int code = resp.left(3).toInt();
    return code == expectedCode;
}
```

## 经验总结
1. Qt5的 `QNetworkAccessManager` 不支持ftp上传，必须用 raw socket
2. 局域网FTP必须绕过系统代理
3. PASV模式在全接口监听时有IP回退需求
4. FTP连接空闲时必须保活验证
5. 所有默认凭据、端口、路径必须在设置页可见可配置

## 相关文件
- `Code/patron-edge/components/transfer/FileTransferComponent.cpp/h`
- `Code/patron-nexus/components/ingestion/FtpServerComponent.cpp`
- `Code/patron-edge/ui/pages/SettingsPage.cpp/h`
