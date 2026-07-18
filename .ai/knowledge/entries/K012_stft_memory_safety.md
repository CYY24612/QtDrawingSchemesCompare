# K012 - 内存安全红线：STFT全系列崩溃

## 背景
Patron PPAS项目的STFT瀑布图在调试期间连续崩溃7+轮，涉及多种类型的内存安全问题。每个问题都是"看不见"的——不报错、不崩溃在事发点，而是堆腐蚀后许久才在无关位置崩溃。

## 崩溃清单

### ① `m_iSampleRate = 0`（构造函数遗漏）
**现象：** `N = m_iSampleRate * timeLen` 恒为0 → 所有计算结果为0
**根因：** `PatronSTFTAlgorithm` 子类构造时未给自己的 `m_iSampleRate` 赋值（只在基类赋值了 `m_nSampleRate`）
**修复：** 构造函数显式加 `m_iSampleRate = nSampleRate;`

### ② `noverlap == length_window` → 除零
**现象：** 重叠率100%时 `step = length_window - noverlap = 0`，`use_t_k = (N - noverlap) / step` 除零
**根因：** SDK层未做参数校验
**修复：** SDK入口加 `if (noverlap >= length_window) noverlap = 0;`

### ③ 矩阵列数不足 → 越界写入
**现象：** `computeReassign()` 中 `k(489) >> k1(5)`，循环越界写入堆内存
**根因：** `STFT_init` 用 `noverlap=0` 算 `k1`，但运行时 `noverlap` 变大导致 `k` 暴增
**修复：** 限制重叠率 ≤ 0.75，或动态重新分配矩阵

### ④ `malloc` 未初始化
**现象：** `istart/iend` 未初始化 → `len` 为垃圾值 → `powlen=0` → `m_iLineT=0`
**根因：** `malloc` 不初始化内存，后续代码依赖未定义的值
**修复：** 改为 `calloc` 显式清零，或手动 `= 0`

### ⑤ `resize()` 传元素个数而非字节数
**现象：** `frequencyOutput.resize(m_iFreqLen)` — 期望分配16388字节，实际只分配4097元素
**根因：** `QByteArray::resize()` 参数是**字节数**，不是元素个数
**修复：** `frequencyOutput.resize(m_iFreqLen * sizeof(float))`

### ⑥ `powerData` 分配时机错误
**现象：** `powerData` 在 `setArray_T` 之前分配 → `out_p.cols()=0` → 大小为0
**根因：** 分配顺序依赖 `t_lines`，但 `setArray_T` 还未执行
**修复：** `powerData` 分配移到 `setArray_T` 之后

### ⑦ `memcpy` 越界
**现象：** `length_window(5000) > sampleRate(4000)`，1秒数据不够一个窗
**根因：** 数据不足时仍执行 `memcpy`
**修复：** 加数据不足跳过逻辑（`calLen < length_window` 时累积为leave）

### ⑧ `leaveLen` 可能越界
**现象：** `k` 被限制后 `leaveLen` 可能变负或超过 `sampleRate`
**修复：** 加 `[0, sampleRate]` 范围保护

### ⑨ `malloc` 分配112MB失败
**现象：** 重叠率0.95时帧数489，矩阵总大小≈112MB
**根因：** 参数导致内存爆炸
**修复：** 降低重叠率上限到0.75

## 通用防护模板

```cpp
// SDK入口参数校验
if (noverlap >= length_window) noverlap = 0;
if (length_window > sampleRate) return; // 数据不足

// 缓冲区分配 - 用calloc替代malloc
float *buf = (float*)calloc(n, sizeof(float));
// 或者手动清零
float *buf = (float*)malloc(n * sizeof(float));
if (buf) memset(buf, 0, n * sizeof(float));

// resize时乘以sizeof
buffer.resize(elementCount * sizeof(T));

// 越界防护
int safeK = qMin(k, matrixCols - 1);
int safeLen = qBound(0, leaveLen, sampleRate);
```

## 教训总结
1. **防护先于功能** — SDK入口统一做参数校验
2. **永远不要假设malloc返回的内存是干净的** — 用calloc或手动清零
3. **resize参数默认是字节数** — 必须显式乘以 `sizeof(T)`
4. **分配时机决定数据正确性** — 依赖其他变量的分配必须在其之后
5. **matplotlib/perf等可视化工具优先于printf** — 肉眼检查矩阵分布
6. **限制参数范围** — 不让极端参数（如100%重叠率）进入计算核心

## 相关文件
- `PTSignal/STFT.cpp`
- `PPASQt/patronstftalgorithm.cpp`
- `PPASQt/globaltypedefine.h`
