# K018 — 模板类控制变量法对比绘图引擎

## 问题现象
需要在同一个工程中公平对比 QPainter 在 CPU（QWidget / QRasterPaintEngine）与 GPU（QOpenGLWidget / QOpenGL2PaintEngine）上的性能差异。

## 用户要求
1. **控制变量**：两套方案的绘图代码要尽可能相同，差异仅限底层 paint engine。
2. **既看效果也看代码**：界面不仅要看到 FPS 差异，还要展示代码层面的区别。

## 解决方案
将所有绘图逻辑、FPS 统计、测试调度全部集中在模板类 `CanvasImpl<BaseWidget>` 中。两个"方案"仅通过 `using` 声明选择不同基类：

```cpp
template <typename BaseWidget>
class CanvasImpl : public BaseWidget {
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        // 全部共享逻辑：背景填充、测试调度、FPS统计、叠加层
    }
};

using RasterCanvas = CanvasImpl<QWidget>;        // → QRasterPaintEngine (CPU)
using OpenGLCanvas = CanvasImpl<QOpenGLWidget>;  // → QOpenGL2PaintEngine (GPU)
```

## 关键要诀
- 模板类承担 100% 逻辑，两个具体类仅 `using` 声明。
- 界面三栏布局：左=CPU 画布 + 中=GPU 画布 + 右=代码对比面板。
- 代码对比面板硬编码展示模板源码，高亮标记唯一的差异行。

## 适用场景
任何需要对比"同一接口、不同底层实现"性能的场景（不限于 Qt，任何可泛型的对比测试）。
