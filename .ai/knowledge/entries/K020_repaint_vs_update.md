# K020 — repaint() vs update() 性能测试陷阱

## 问题现象
在绘图性能对比测试中，CPU 侧和 GPU 侧的 FPS 数值接近，看不出明显差异。即使大幅增加图元数量，FPS 仍被限制在一个相近的水平。

## 排查过程
检查 CanvasImpl 的定时器驱动方式：

```cpp
connect(&m_timer, &QTimer::timeout, this, QOverload<>::of(&CanvasImpl::update));
//                                                                      ^^^^^^
```

`QWidget::update()` 是**异步合并**的——多次调用被 Qt 合并成一次 paintEvent，实际绘制速率受事件循环的隐性节流。

## 根本原因
`update()` 不保证立即绘制。它向事件队列投递一个重绘请求，Qt 会在下一个事件循环迭代中处理它，并且会合并短时间内多个 update() 请求。这使得实际帧率被事件循环的上限（通常 60-200 fps）限制，无法反映引擎的真实吞吐量。

## 解决方案
将 `update()` 替换为 `repaint()`：

```cpp
connect(&m_timer, &QTimer::timeout, this, QOverload<>::of(&CanvasImpl::repaint));
//                                                                      ^^^^^^^
```

`repaint()` 是**同步阻塞**的——调用后立即执行 paintEvent，画完才返回。FPS = 1000ms / 每帧实际绘制耗时，直接反映引擎性能。

## 补充
界面右下角 overlay 同时显示 **paint time（微秒/毫秒）**，比 FPS 更精确。当 CPU 侧从 us 级别跳到 ms 级别甚至几十 ms 时，GPU 侧往往仍维持在 us 级别——单位跨越本身就是结论。

## 适用场景
所有需要精确测量绘图/渲染性能的基准测试。
