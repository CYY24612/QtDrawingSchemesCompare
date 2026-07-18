# K005 - PASV返回0.0.0.0导致FTP数据连接失败

## 问题现象
FTP 控制连接成功（220 → USER → 331 → PASS → 230 → TYPE I → 200），但 PASV 命令返回 `(0,0,0,0,p1,p2)`，客户端尝试连接 `0.0.0.0:port` 失败，日志报 "The address is not available"。

## 排查过程
1. 定位到 Patron Nexus 的 `FtpServerComponent.cpp` 中的 PASV 响应构造代码
2. PASV 响应的 IP 来自 `session.socket->localAddress()`
3. QTcpServer 监听 `QHostAddress::Any` 时，传入连接的 `localAddress()` 返回 `0.0.0.0`
4. 客户端尝试连接 `0.0.0.0` 必然失败——这不是一个可达的 IP 地址

## 根本原因
`QTcpSocket::localAddress()` 在服务器监听全接口（`QHostAddress::Any` 即 `0.0.0.0`）时返回 `0.0.0.0`。客户端无法连接到 `0.0.0.0`，需要替换为实际可达的服务器 IP。

## 解决方案
在 PASV 处理器中，当 `ip == 0` 时回退到 `127.0.0.1`（LocalHost）：

```cpp
// FtpServerComponent.cpp - PASV 响应构造
QHostAddress addr = session.socket->localAddress();
quint32 ip = addr.toIPv4Address();
if (ip == 0) {
    // 监听全接口时 localAddress() 返回 0.0.0.0，客户端连不上
    // 回退到 127.0.0.1
    ip = QHostAddress(QHostAddress::LocalHost).toIPv4Address();
}
```

## 验证
修复后日志确认 PASV 返回 `(127,0,0,1,196,193)` 代替之前的 `(0,0,0,0,193,124)`，数据通道成功建立。

## 相关文件
- `Code/patron-nexus/components/ingestion/FtpServerComponent.cpp`
