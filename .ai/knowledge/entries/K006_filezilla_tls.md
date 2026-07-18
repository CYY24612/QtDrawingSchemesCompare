# K006 - FileZilla Server TLS不兼容

## 问题现象
用户尝试使用 FileZilla Server（127.0.0.1:21）作为 FTP 服务器时，日志显示：
```
FTP << 220 "FileZilla Server 1.12.6"
FTP >> "USER Administrator"
FTP << 503 "Use AUTH first."
```
连接无法建立。

## 排查过程
1. 控制连接成功（220 欢迎消息正常）
2. USER 命令发送后服务器返回 `503 Use AUTH first.`
3. 检查 FileZilla Server 默认配置：强制要求客户端先发送 `AUTH TLS` 进行加密握手

## 根本原因
Patron Connect 的 FTP 客户端使用 raw `QTcpSocket` 实现明文 FTP，不支持 SSL/TLS 加密。FileZilla Server 默认要求客户端先做 `AUTH TLS`，两者不兼容。

## 解决方案（二选一）

**方案 A（推荐）**：使用 Patron Nexus 内置 FTP 服务器
- 启动 `PatronNexus.exe`
- FTP 服务端口 2121，明文
- 默认用户 `patron`，密码 `connect`
- 设置页配置：host=localhost:2121

**方案 B**：修改 FileZilla Server 配置
- 在 FileZilla Server Admin 界面关闭 TLS 强制要求
- 允许明文 FTP 连接（Plain FTP）

## 影响范围
FileZilla Server 用户无法直接使用 Patron Connect 连接，必须切换到 Patron Nexus 内置 FTP 或修改 FileZilla 配置。
