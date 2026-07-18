# K002 - AI误判TCP Sync仍活跃导致错误表述

## 问题现象
用户问"自动重连有实现吗"，AI 回答"没真正实现——只控制了已停用的 TCP Sync 重连，我两个都加上"。用户立即纠正："什么叫两个都加上，现在不是没有tcp了吗"。

## 排查过程
- NexusSyncComponent 源码文件保留在项目中（`components/sync/NexusSyncComponent.h/.cpp`）
- `nexus/auto_reconnect` 设置项仍然被 `NexusSyncComponent` 的 `QSettings` 读取
- 但所有 UI 路径（MainWindowComponent、SettingsPage）中的 TCP 同步相关代码已被移除或注释
- AI 仅检测到代码存在 + 设置项被读取，就误判为活跃功能

## 根本原因
AI 未能区分"代码残留"与"活跃功能"。一个模块只要有源码残留、即使 UI 控制路径已被完全切断，AI 仍倾向于把它当作仍可堆叠新功能的目标。

## 经验教训
- 看到模块间有引用关系时，必须追踪到 UI 层或事件入口确认控制路径是否完整
- 用户说"没有tcp了"就意味着 TCP 同步的 UI 语义已死亡，不应再以其为基础做功能扩展

## 关键文件
- `Code/patron-edge/components/sync/NexusSyncComponent.cpp`（残留，不再被 UI 使用）
- `Code/patron-edge/components/ui/MainWindowComponent.cpp`（已删除 nexus/address 相关代码）
