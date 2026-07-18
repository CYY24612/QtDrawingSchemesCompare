# K007 - Windows原生样式覆盖QSS

## 问题现象
- QSS全局样式表定义了，但界面完全未生效
- ComboBox下拉框纯黑背景，下拉框箭头位置黑色粗横条
- 文字选中态背景不生效（QPlainTextEdit的selection-color无效）
- QTableWidget/QTreeWidget选中行看不清（浅蓝底+深色字）
- 3+轮修改QSS后依然无效

## 排查过程
1. 确认 `AppTheme::styleSheet()` 已定义完整QSS
2. 检查 `main.cpp` — 发现 `app.setStyleSheet()` 从未被调用（第1轮修复）
3. 调用后部分QSS生效，但ComboBox等widget仍被原生样式覆盖
4. 调查发现Qt 5.12在Windows上使用 `windowsvista` 原生样式引擎
5. `windowsvista` 使用Native Events直接绘制，不走QSS路径

## 根本原因
Windows平台上Qt默认的 `windowsvista` 样式引擎通过系统原生API渲染控件，完全绕过QSS层。只有显式设置为 `Fusion` 样式后，Qt才会使用其内部QSS渲染引擎。

```
windowsvista 样式 → 系统Native绘制 → 忽略QSS
Fusion 样式     → Qt自绘引擎    → 完全遵守QSS
```

## 解决方案
在 `main.cpp` 中强制使用Fusion样式：

```cpp
#include <QStyleFactory>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setStyleSheet(AppTheme::styleSheet());
    // ...
}
```

**注意：** `setStyle()` 必须在 `setStyleSheet()` **之前**调用，否则Fusion引擎可能被后续QSS覆盖。

## 额外发现
- Fusion样式下 `QWidget` 子类的类选择器不可靠（`QWidget` 不渲染 `border`/`background`）
- 需要自定义边框/背景的卡片必须用 `QFrame` 而非 `QWidget`
- Fusion下字体 `font-weight:600/700` 在小字号渲染模糊，建议全局降至 `500`

## 验证
- ComboBox下拉框背景正确
- 文字选中态显示正常
- 卡片 `border-radius` 和阴影效果可用
- 所有QSS规则完全生效

## 相关文件
- `Code/patron-edge/ui/AppTheme.h`
- `Code/patron-edge/ui/pages/ScriptEditorPage.cpp`
- `Code/patron-edge/main.cpp`
