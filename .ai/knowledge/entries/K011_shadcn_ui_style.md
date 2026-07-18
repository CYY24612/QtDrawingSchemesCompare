# K011 - Shadcn UI风格偏好

## 背景
用户偏好简洁、清晰的UI风格，引用Shadcn UI设计哲学："简洁、清晰、功能与美学平衡，克制色彩"。以下是从多轮UI反馈中提炼的具体约束清单。

## UI设计规则

### 色彩体系
| 用途 | 颜色 | 色值 |
|------|------|------|
| 背景（卡片/面板） | 暖白 | `#FAFAF9` |
| 背景（页面/容器） | 浅灰 | `#F5F5F4` |
| 强调色（主色） | Blue-600 | `#2563EB` |
| 文字主要 | 深灰 | `#1C1917` |
| 文字次要 | 中灰 | `#78716C` |
| 文字三级 | — | `#A8A29E`（对比度不足，已升到`#78716C`） |
| 卡片选中边框 | 淡蓝 | `#93C5FD` |
| 卡片选中背景 | 浅蓝 | `#EFF6FF` |

### 字体规范
- 全局字体 `font-weight: 500`（medium），避免 `600/700` 在小字号下GDI渲染模糊
- 禁止英文大写标题（no uppercase section headers）
- 行高44px → 52px（输入框区域）

### 卡片规范
- 未选中：灰色边框（默认）
- 选中：淡蓝边框(`#93C5FD`) + 浅蓝背景(`#EFF6FF`)
- 选中以卡片容器（QFrame）为单位，不是文字样式变化
- 不可用 `QWidget` 做卡片（不渲染border/background），必须用 `QFrame`
- 参考腾讯会议卡片风格：左侧图标 + 中间标题/描述 + 右侧圆+按钮
- "Cards are the lazy answer" 反模式——不要无序堆叠卡片，要有组织

### 布局规范
- 4pt间距网格（所有间距都是4的倍数）
- 标题12.5px/500，描述11px 垂直堆叠
- 输入框背景 `#FAFAF9`（与卡片融合，有微妙区分）
- 不使用阴影/椭圆边框，用扁平白色条 + 竖向分隔线

### 交互规范
- 选中后可再次点击取消选中（toggle off）
- 鼠标悬浮有反馈（hover状态）
- 选择操作以卡片为单位，而不是内部文字

### 样式引擎
- 必须使用 `QStyleFactory::create("Fusion")`，禁止 `windowsvista`
- Fusion样式下QSS完全生效

## 反模式清单（Impeccable Anti-patterns）
1. ❌ uppercase section headers
2. ❌ "Cards are the lazy answer" 无序堆叠
3. ❌ QWidget做卡片容器
4. ❌ 文字模糊（font-weight > 500）
5. ❌ 对比度不足的灰色文字（<4.5:1）
6. ❌ windowsvista原生样式
7. ❌ 选中态变文字颜色而非卡片边框

## 相关文件
- `Code/patron-edge/ui/AppTheme.h`
- `Code/patron-edge/ui/pages/DeviceManagerPage.cpp/h`
- `Code/patron-edge/ui/widgets/DeviceCard.cpp/h`
