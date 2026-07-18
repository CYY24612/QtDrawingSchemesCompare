# K022 — 新增绘图测试场景的三文件注册模式

## 问题现象
要在 QtDrawingSchemesCompare 工程中新增一个绘图测试场景，不知道需要改哪些文件。

## 解决方案
每个新场景只需修改 3 个位置，其余框架自动处理（FPS、paint time、控制面板、三栏布局）。

### 步骤一：新建测试类头文件
`src/tests/XxxTest.h`

```cpp
#pragma once
#include "../DrawingTest.h"

class XxxTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("My Test"); }
    QString description() const override {
        return QStringLiteral("一句话描述");
    }
    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 elapsedMs) override
    {
        // 绘图代码（所有 QPainter 调用在此）
    }
};  // ← 分号不能省！
```

### 步骤二：注册到 CMakeLists.txt
在 `set(HEADERS ...)` 列表中追加一行：
```cmake
src/tests/XxxTest.h
```

### 步骤三：注册到 MainWindow.cpp
顶部加 `#include "tests/XxxTest.h"`，`registerTests()` 中加 `m_tests.push_back(new XxxTest);`。

## 关键约束
- 类必须以 `};` 结尾（分号必写）。
- `QColor::fromHsvF()` 末尾 F 大写。
- 绘图接口参数：`dp.objectCount`（滑块控制）、`dp.antialiasing`（抗锯齿开关）、`elapsedMs`（从 Start 算起的毫秒数，做动画用）。

## 设计意图
框架采用模板化 `CanvasImpl<T>` 承载全部共享逻辑（FPS、paint time、背景填充、叠加层），新场景只需实现 `paint()`，无需关心框架细节。

## 适用场景
QtDrawingSchemesCompare 工程的所有场景扩展。
