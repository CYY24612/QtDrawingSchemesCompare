# K013 - 阶次分析关键参数约束

## 问题现象
拖入阶次分析控件到仪表盘后程序卡死/无输出。日志显示计算异常或无数据输出。

## 排查过程

### 问题1：fMaxRpm未乘修正因子 → fMaxOrder超限 → UI卡死
- 转速范围计算未乘以修正因子(CF)
- `fMaxOrder` 计算结果为49287，远超合理范围
- 控件内部循环计算资源耗尽，UI线程卡死

**修复：** 计算 `fMaxOrder` 前对 RPM 乘以 CF
```cpp
double correctedRpm = rpm * correctionFactor;
fMaxOrder = correctedRpm / 60.0 * maxOrderRatio;
```

### 问题2：角域FFT窗口太窄 → 所有段被跳过 → 无输出
- 角域采样窗口宽度0.2秒
- 角域重采样后有效数据不足以完成FFT
- 所有段全部被跳过，界面无任何输出

**修复：** 窗口宽度修正为 ≥3 秒
```cpp
const double kMinWindowSeconds = 3.0;
double windowSamples = qMax(angularSampleRate * kMinWindowSeconds, minWindowSamples);
```

### 问题3：QDoubleSpinBox默认上限不够
- `QDoubleSpinBox` 默认 `maximum = 99.99`
- 用户输入大值时设置不上，UI无反馈

**修复：** 手动设 `maximum` 为合理大值
```cpp
spinBox->setRange(0.0, 100000.0);
spinBox->setDecimals(2);
```

### 问题4：离线模式 `m_mapAlgoObjs` 为空
- 在线模式下有UI控件创建算法对象
- 离线处理时未创建，for循环直接不执行

**修复：** 补全离线模式的算法对象创建路径

### 问题5：ResampleToAngleDomain O(n²) 性能
- 线性搜索导致大数组性能恶劣

**修复：** 优化为二分搜索 O(log n)

### 问题6：调试日志过多导致界面卡顿
- 每帧大量 `qDebug` 输出
- 控制台I/O成为瓶颈

**修复：** 删除冗余调试日志

## 关键参数清单

| 参数 | 约束 | 说明 |
|------|------|------|
| CF修正因子 | 计算fMax前必须乘 | 防止UI卡死 |
| 角域FFT窗口宽度 | ≥ 3秒 | 防止无输出 |
| QDoubleSpinBox maximum | 手动设大值 | 默认99.99不够 |
| 重叠率上限 | ≤ 0.75 | 防内存爆炸 |

## 通用防护模式
```cpp
// 1. 所有从UI传入的参数，计算前做范围校验
if (rpm <= 0 || correctionFactor <= 0) return;

// 2. 窗口/缓冲区大小设安全下限
int windowSize = qMax(userWindowSize, kMinWindowSize);

// 3. SpinBox设合理上限
spinBox->setMaximum(100000.0);

// 4. 离线模式确保算法对象已创建
if (m_mapAlgoObjs.isEmpty()) {
    initializeAlgorithms();
}
```

## 相关文件
- `PPASQt/PatronOrderAnalysisCtrl.cpp/h`
- `PPASQt/PatronOrderAnalysisAlgorithm.cpp/h`
