# K008 - 4层文件日志逐层收窄法

## 问题现象
应用程序启动后，Splash屏幕显示，但主窗口和系统托盘从未出现。程序未崩溃，无任何错误输出，始终卡住不响应。QMessageBox无法使用（main未执行完毕），调试器不方便附加。

## 排查过程
采用 **文件日志逐层收窄法**，从最外层逐层向内定位：

### 第1层 — ComponentRegistry
在 `ComponentRegistry::initializeAll()` 的每个 `initialize()` 调用前后加日志：
```
[REG] BEFORE main-window
[REG] AFTER  main-window        ← 没有这一行！
```
定位到：`main-window` 组件初始化卡住了。

### 第2层 — MainWindowComponent
在 `MainWindowComponent::onInitialize()` 方法中插入MW1~MW9标记日志：
```
MW1 → MW2 → ... → MW7（new MainWindow()之前）   ← 卡在MW7
```
定位到：`new MainWindow()` 调用卡住。

### 第3层 — MainWindow构造函数
在构造函数每个子控件创建前后加日志：
```
MW_CTOR → before buildUi() → SettingsPage → ...    ← 卡在 new SettingsPage()
```
定位到：`SettingsPage` 构造函数内部。

### 第4层 — SettingsPage构造函数
在SettingsPage构造函数内部逐行排查，发现：
```
m_autoSaveTimer = new QTimer(this);   ← 这一行在 buildUi() 之后
```
`loadSettings()` 被调用时触发 `textChanged` 信号 → 信号回调访问 `m_autoSaveTimer` → 空指针崩溃（但被Qt事件循环吃掉，表现为卡死非崩溃）。

## 根本原因
`m_autoSaveTimer` 指针在 `buildUi()` 完成之后才被创建，但 `loadSettings()`（在buildUi中通过信号触发）需要访问该定时器。对象尚未构造完成就被使用，导致未定义行为。

## 解决方案
将 `m_autoSaveTimer = new QTimer(this)` 移到 `buildUi()` **之前**，保证信号触发时定时器已就绪。

## 方法论价值

| | 文件日志 | QMessageBox |
|---|---------|------------|
| 事件循环 | 不阻塞 | ❌ 阻塞，卡死时无法显示 |
| shared库 | ✅ 可用 | ❌ 无QtWidgets模块 |
| 跨会话 | ✅ 持久可回顾 | ❌ 一次性 |
| 执行轨迹 | ✅ 完整轨迹 | ✅ 单点信息 |
| 诊断hang | ✅ 能定位 | ❌ 无法显示 |

## 通用诊断流程
```
程序卡死/不显示
  ↓
第1层：组件注册/初始化入口 加BEFORE/AFTER日志
  ↓ 定位到卡死的组件
第2层：目标组件初始化方法 加编号日志
  ↓ 定位到具体调用
第3层：构造函数/核心方法 加分段日志
  ↓ 定位到具体子对象
第4层：目标对象内部 加逐行日志
  ↓ 找到根因
修复
```

## 关键代码（诊断日志模板）
```cpp
// 第1层模板
qDebug() << "[REG] BEFORE" << componentName;
// ... initialize() ...
qDebug() << "[REG] AFTER" << componentName;

// 第2-4层模板 - 文件日志（推荐）
FILE *log = fopen("E:/patron_debug.log", "a");
fprintf(log, "[L2] MW1\n"); fflush(log);
```

## 相关文件
- `Code/shared/framework/ComponentRegistry.cpp`
- `Code/patron-edge/components/ui/MainWindowComponent.cpp`
- `Code/patron-edge/ui/MainWindow.cpp`
- `Code/patron-edge/ui/pages/SettingsPage.cpp`
