# AI协作速查表（人类使用手册）

> 项目：QtDrawingSchemesCompare — QPainter CPU vs GPU 绘图性能对比工具

## 本项目的核心原则

1. 对比测试用模板类控制唯一变量，其余代码全复用。
2. QOpenGLWidget 必须 `setSamples(N)` 开启多重采样。
3. 性能压测用 `repaint()` 同步绘制，禁 `update()` 合并。
4. MSVC 中文注释编译报错时加 `/utf-8`。
5. 先沟通确认状态再写代码，不盲目猜测修复。
6. 改 QSS 后检查渲染引擎，Windows 强制 Fusion 样式。

## 可用工具

- `cmake_configure.bat` — 配置 VS2022+Qt5 构建环境
- `cmake_build.bat` — 编译 Debug/Release
- `windeployqt.bat` — 部署 Qt DLL 到输出目录
- `new_test_scaffold`（模式）— 新增测试场景的标准三步

## 日常咒语

| 场景 | 对 AI 说 |
|------|---------|
| 开始新对话 | "读取 `.ai/rules/core_principles.md` 和 `.ai/tools/manifest.md`。" |
| 新增测试场景 | "教我加一个新场景：[描述]" |
| 查知识库 | "查知识库，有关于 [关键词] 的案例吗？" |
| 记新坑 | "记一下：[问题+解法]" |
| 复盘项目 | "复盘" |

## 新增场景三步走

1. `src/tests/` 下新建 `XxxTest.h`，实现 `paint()`
2. `CMakeLists.txt` 的 HEADERS 列表加一行
3. `MainWindow.cpp` 顶部 `#include` + `registerTests()` 内 `push_back`

## 三不原则

1. 启动时不读 Knowledge（按索引查）。
2. Manifest 只给名字不给代码。
3. Rules 必须 < 30 字。
