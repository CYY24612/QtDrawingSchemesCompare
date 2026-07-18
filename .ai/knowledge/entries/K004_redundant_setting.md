# K004 - 设置页"服务器地址"字段无用

## 问题现象
用户提问："这个服务器地址是干嘛用的，我不是有ftp地址吗，没用就去了。"

## 排查过程
- "服务器地址"（`nexus/address`）在 SettingsPage 中存储，在 `FileTransferComponent::resolveFtpHost()` 中作为回退：
  ```cpp
  // 仅在 ftp/host 为空时才使用 nexus/address
  QString ftpHost = s.value("ftp/host").toString();
  if (!ftpHost.isEmpty()) return ftpHost;
  return s.value("nexus/address").toString();
  ```
- 用户始终配置了独立的 FTP 主机/端口/用户/密码

## 根本原因
`nexus/address` 字段的唯一用途是当用户未配置 FTP 地址时提供一个回退。但用户始终有完整的 FTP 配置，该字段完全冗余，反而造成困惑。

## 解决方案
1. 删除 SettingsPage 中"服务器地址"输入行（buildUi）
2. 删除 loadSettings / saveSettings 中对应的读写代码
3. 删除 SettingsPage.h 中的 `m_editNexusAddr` 成员
4. 删除 MainWindowComponent 中响应 nexus/address 变更的重连逻辑（该逻辑原是给 TCP Sync 使用的，TCP Sync 已停用）
5. 在 resolveFtpHost() 中删除 nexus/address 回退路径

## 相关文件
- `Code/patron-edge/ui/pages/SettingsPage.cpp`
- `Code/patron-edge/ui/pages/SettingsPage.h`
- `Code/patron-edge/components/ui/MainWindowComponent.cpp`
