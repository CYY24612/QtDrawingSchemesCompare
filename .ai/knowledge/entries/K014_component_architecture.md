# K014 - 组件化+EventBus解耦架构

## 架构概览
PartronEdge/Nexus 使用标准的组件化架构，核心原则是**组件间不直接持有指针**，通过 AppContext 查找 + EventBus 发布/订阅实现松耦合。

## IComponent 生命周期
```
Created → Initialized → Running → Stopped → Error
                                              ↓
                                          Cleanup
```

| 阶段 | 方法 | 说明 |
|------|------|------|
| Created | 构造函数 | 成员初始化，不得依赖其他组件 |
| Initialized | `initialize()` | 获取依赖组件引用、连接信号 |
| Running | `start()` | 开始工作（定时器、监听） |
| Stopped | `stop()` | 暂停工作 |
| Error | 任意阶段异常 | 组件进入错误状态 |

## ComponentRegistry
```cpp
// 注册组件（带依赖顺序）
registry.registerComponent("device-manager", 
    std::make_unique<DeviceManagerComponent>(), 
    {"ui-main"});  // 依赖ui-main先初始化

// 拓扑排序初始化
registry.initializeAll();  // 按依赖顺序依次调用initialize()

// 统一生命周期管理
registry.startAll();
registry.stopAll();
registry.shutdownAll();
```

## AppContext（服务定位器）
```cpp
// 组件查找 — 不直接持有指针
auto *deviceMgr = context->getComponent<DeviceManagerComponent>("device-manager");
if (deviceMgr) {
    deviceMgr->doSomething();
}

// 注册服务
context->registerService("deviceManager", deviceMgrInstance);
```

## EventBus（类型安全事件总线）
```cpp
// 事件定义（PatronEvents.h）
struct FrameReadyEvent {
    QString channelId;
    QByteArray data;
    qint64 timestamp;
};

struct DeviceConnectedEvent {
    QString deviceId;
    QString deviceName;
};

// 发布事件
PATRON_PUBLISH(FrameReadyEvent{"ai0", data, now()});

// 订阅事件
class WaveformPage : public IComponent {
    void onInit() override {
        subscribe<FrameReadyEvent>([](const FrameReadyEvent &e) {
            // 处理帧数据
        });
        subscribe<DeviceConnectedEvent>(this, &WaveformPage::onDeviceConnected);
    }
};
```

### 线程安全
EventBus 内部使用 `Qt::QueuedConnection` 保证跨线程安全：
```cpp
connect(sender, &EventBus::eventPublished,
        receiver, &EventHandler::onEvent,
        Qt::QueuedConnection);
```

## 架构优势
1. **松耦合** — 组件A不知道组件B的存在，只通过事件通信
2. **可测试** — 每个组件可独立测试，Mock依赖
3. **可替换** — 替换实现只需改注册代码，不影响其他组件
4. **生命周期可控** — 启动/停止顺序由依赖图保证

## 注意事项
- 异步事件链超过3跳时，建议加**直接调用**作为双保险
- 长链事件可能丢失或延迟，关键操作需要双重保障
- EventBus不适合大数据量传递（拷贝开销），大数据用指针+生命周期管理

## 相关文件
- `Code/shared/framework/IComponent.h`
- `Code/shared/framework/ComponentRegistry.h/.cpp`
- `Code/shared/framework/AppContext.h/.cpp`
- `Code/shared/framework/EventBus.h`
- `Code/shared/framework/PatronEvents.h`
