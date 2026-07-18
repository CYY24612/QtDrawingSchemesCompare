# K019 — QOpenGLWidget 无多重采样导致锯齿

## 问题现象
相同的 QPainter 绘图代码，CPU（QWidget）侧圆形平滑，OpenGL（QOpenGLWidget）侧圆形有明显毛刺/锯齿。

## 排查过程
对比两个引擎的渲染路径后发现：CPU Raster 引擎内置**分析型抗锯齿（Analytic AA）**，逐像素计算覆盖率；而 OpenGL 引擎依赖 GPU 层面的 **多重采样（MSAA）**，QSurfaceFormat 默认 `samples=0`（未开启）。

## 根本原因
`QOpenGLWidget` 使用 `QOpenGL2PaintEngine`，该引擎通过将 QPainter 指令翻译为 OpenGL 图元来工作。若未请求多重采样帧缓冲，GL 渲染的曲线边缘没有中间过渡像素，产生锯齿。

## 解决方案
在 `main()` 中设置 `QSurfaceFormat` 默认格式，开启多重采样：

```cpp
QSurfaceFormat fmt;
fmt.setSamples(8);  // 8x MSAA
QSurfaceFormat::setDefaultFormat(fmt);
```

必须在 `QApplication` 构造后、任何 `QOpenGLWidget` 创建前调用。

## 适用场景
所有使用 `QOpenGLWidget` 配合 QPainter 绘制曲线/圆弧/斜线的场景。
