# K010 - per-channel二进制文件替代SQLite存储

## 问题现象
AI提议使用SQLite数据库存储采集的波形缓存数据。用户拒绝："每个通道不是独立保存的吗？为什么需要去结构化查询"。

## 排查过程
1. AI最初设计：所有通道数据写入同一个SQLite DB
2. 用户指出数据特点是per-channel独立、append-only、按时间顺序
3. 重新审视需求：缓存数据需要上传到Nexus，需要追踪每个通道的上传进度

## 根本原因
AI默认选择"数据库"方案（SQLite）来存储时序数据，但实际上：
- 每个通道数据**完全独立**，无跨通道关联查询需求
- 数据是**append-only**写入模式，无需随机更新
- 需要**按字节偏移量**追踪上传进度，而非按行号
- SQLite的ACID和SQL能力在此场景下是过剩的

## 解决方案

### per-channel 二进制文件
```
ConnectData/
├── 厂商A/
│   ├── 2026-07-15/
│   │   ├── Ch1.bin          # 通道1的裸数据
│   │   ├── Ch2.bin          # 通道2的裸数据
│   │   └── checkpoint.json  # 各通道上传偏移量
│   └── 2026-07-16/
└── 厂商B/
    └── ...
```

### 写入模式
```cpp
// 向通道文件追加数据
QFile file(channelPath);
file.open(QIODevice::Append | QIODevice::Unbuffered);
file.write(data, dataSize);
file.close();
```

### 上传进度追踪（checkpoint.json）
```json
{
  "Ch1": { "uploadedBytes": 1048576, "totalBytes": 2097152 },
  "Ch2": { "uploadedBytes": 0, "totalBytes": 1048576 }
}
```

### 硬链接策略
- **同盘**：使用 `QFile::link()` 硬链接（秒级、不占额外空间、源文件保留）
- **跨盘**：多线程拷贝

## 验证
- 写入性能远优于SQLite INSERT
- 上传进度追踪精确到字节级
- 目录结构直观，可直接用文件管理器查看
- 无数据库锁冲突风险

## 选择原则
| 场景 | 推荐方案 |
|------|---------|
| append-only时序数据 | 二进制文件 + 偏移量追踪 |
| 需要关联查询/复杂过滤 | SQLite |
| per-channel独立 | per-channel .bin文件 |
| 需要事务/回滚 | SQLite |

## 相关文件
- `Code/patron-edge/components/cache/CacheComponent.cpp`
- `Code/patron-edge/components/cache/CacheComponent.h`
