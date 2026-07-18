# K003 - FTP队列被已删除的死文件阻塞

## 问题现象
日志显示：`FTP: cannot open local file "E:/CYY/connectData/patron/2026-07-15/002 - 副本.txt" 系统找不到指定的文件。` 队列在该文件上反复重试 10 次才放弃，后续文件无法处理。

## 排查过程
1. 队列状态持久化到 `FileTransferQueue.json`（JSON 文件），跨会话保存
2. ConnectData 目录下的 `.txt` 文件被用户手动删除
3. 队列条目中记录的 `localPath` 指向已不存在的文件
4. `uploadViaFtp()` 调用 `QFile::open()` 失败，触发重试逻辑

## 根本原因
队列入队时不做文件存在性校验；上传时 QFile::open 失败后进入指数退避重试（最多 10 次），不会跳过该条目。

## 解决方案
在 `uploadNext()` 中调用 `uploadViaFtp()` 之前，先做 `QFile::exists(pf.localPath)` 检查。如果文件已不存在，直接 `dequeue()` 跳过，继续处理下一个。

```cpp
PendingFile pf = m_uploadQueue.head();

if (!QFile::exists(pf.localPath)) {
    qCWarning(patronCore) << "FileTransfer: local file no longer exists, skipping:" << pf.localPath;
    m_uploadQueue.dequeue();
    saveQueueState();
    m_uploading = false;
    QTimer::singleShot(0, this, &FileTransferComponent::processQueue);
    return;
}
```

## 相关文件
- `Code/patron-edge/components/transfer/FileTransferComponent.cpp`（uploadNext 方法）
