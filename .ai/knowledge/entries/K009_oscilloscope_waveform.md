# K009 - 示波器滚动模式波形

## 问题现象
波形全部挤压在界面左侧，数据从左侧向右堆积呈现。用户指出"波形不符合示波器规范"，要求参考示波器资料。

## 排查过程
1. AI初始实现将全部数据均匀绘制在整个绘图区域
2. AI猜测多种根因（归一化分母错误、缓存未清、坐标范围问题）
3. 用户多次指出问题依然存在，要求查阅示波器资料
4. 查阅示波器滚动模式（Roll Mode）资料后修正

## 根本原因
AI对波形显示的理解不符合示波器行业标准。示波器滚动模式下：
- 新数据从屏幕**右侧进入**
- 旧数据向**左侧滚动**
- 数据不满时不拉伸填满，保留空白

## 解决方案

### 绘图算法
```cpp
// 滚动模式下，nx从右向左递减
int drawCount = qMin(samples.size(), visibleWidth);
int startIdx = qMax(0, samples.size() - visibleWidth);

for (int i = 0; i < drawCount; ++i) {
    int nx = width - (drawCount - i);  // 从右向左
    int ny = centerY - samples[startIdx + i] * scaleY;
    // ... 绘制点到nx, ny
}
```

### 缓冲区管理
- 启动新的采集会话时，`clearAll()` 必须清理所有通道配置（`cfg.name` / `cfg.enabled` / `cfg.unit`）
- 延迟150ms二次清除，防止残留事件
- `m_cleared` 标志拒绝清除后到达的旧数据事件

### 停止采集防残留
- 门控 `m_acquisitionRunning`，停止后拒绝数据写入
- 开始/停止时同步操作波形图层
- 订阅通道启用/禁用事件，及时更新显示

## 关键原则
1. **数据从右向左滚动**，不是从左向右
2. **不满时不拉伸**，留白
3. **停止采集后必须全面清除**，包括通道配置，防止残留帧显示
4. **所有间距是4的倍数**（4pt间距网格）

## 相关文件
- `Code/patron-edge/ui/pages/WaveformPage.cpp`
- `Code/patron-edge/components/device/SimulatedDeviceManager.cpp`
