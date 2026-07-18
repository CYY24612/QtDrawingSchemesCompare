# Knowledge 索引表

| ID | 标题 | 标签 | 摘要 | 文件 |
|----|------|------|------|------|
| K001 | Core连接按钮空闲时无法检测服务器断开 | FTP、保活、状态同步 | 状态缺保活检测，空闲时无法感知断开。 | entries/K001_keepalive_detection.md |
| K002 | AI误判TCP Sync仍活跃导致错误表述 | AI纠偏、模块残留 | 残留代码被误判为活跃功能，用户纠正。 | entries/K002_ai_module_judgment.md |
| K003 | FTP队列被已删除的死文件阻塞 | FTP、队列、文件检查 | 队列持久化旧条目，本地文件已删除。 | entries/K003_queue_dead_file.md |
| K004 | 设置页"服务器地址"字段无用 | Settings、UI清理、FTP | 用户已有FTP配置，冗余字段引困惑。 | entries/K004_redundant_setting.md |
| K005 | PASV返回0.0.0.0导致FTP数据连接失败 | FTP、PASV、Nexus | 全接口监听时localAddress()返回0.0.0.0。 | entries/K005_pasv_zero_ip.md |
| K006 | FileZilla Server TLS不兼容 | FTP、TLS、兼容性 | 明文FTP客户端与TLS强制服务器不兼容。 | entries/K006_filezilla_tls.md |
| K007 | Windows原生样式覆盖QSS | Qt、QSS、Fusion | windowsvista绕过QSS，需强制Fusion。 | entries/K007_windows_qss_fusion.md |
| K008 | 4层文件日志逐层收窄法 | 调试、日志、卡死 | 文件日志分层收窄定位启动卡死。 | entries/K008_file_log_diagnosis.md |
| K009 | 示波器滚动模式波形 | UI、波形、绘图 | 数据从右侧进入向左滚动。 | entries/K009_oscilloscope_waveform.md |
| K010 | 二进制文件替代SQLite | 存储、性能、架构 | per-channel二进制+偏移量轻量存储。 | entries/K010_binary_vs_sqlite.md |
| K011 | Shadcn UI风格偏好 | UI、设计、规范 | 4pt网格、暖灰、Fusion、卡片选中。 | entries/K011_shadcn_ui_style.md |
| K012 | 内存安全红线：STFT全系列崩溃 | 内存、越界、STFT | malloc未初始化、除零、resize陷阱。 | entries/K012_stft_memory_safety.md |
| K013 | 阶次分析关键参数约束 | 算法、阶次、参数 | CF修正因子、窗口≥3s、SpinBox上限。 | entries/K013_order_analysis_params.md |
| K014 | 组件化+EventBus解耦架构 | 架构、组件、事件 | IComponent生命周期+AppContext+EventBus。 | entries/K014_component_architecture.md |
| K015 | 自动重连三Timer协作模式 | FTP、重连、保活 | health+reconnect+autoSave三定时器。 | entries/K015_auto_reconnect_pattern.md |
| K016 | AI协作规范：先沟通再修改 | AI协作、沟通、规范 | 精确引用、展示推理、不当面编译。 | entries/K016_ai_communication_norms.md |
| K017 | 文件传输技术演进史 | FTP、演进、协议 | QNAM→raw TCP→保活+自动重连。 | entries/K017_ftp_evolution.md |
| K018 | 模板类控制变量法对比绘图引擎 | 架构、对比、模板 | CanvasImpl<T> 共享全部逻辑，仅基类不同。 | entries/K018_template_controlled_variable.md |
| K019 | QOpenGLWidget 无多重采样导致锯齿 | OpenGL、抗锯齿、Qt | QOpenGLWidget 不含分析型 AA，需显式开 MSAA。 | entries/K019_opengl_multisampling.md |
| K020 | repaint-vs-update 性能测试陷阱 | 性能、Qt、测评 | update() 被 Qt 合并帧，压测须用 repaint()。 | entries/K020_repaint_vs_update.md |
| K021 | MSVC GBK 代码页编译报语法错 | MSVC、编码、编译 | Unicode 注释在 GBK 下被解析为语法错误。 | entries/K021_msvc_utf8_fix.md |
| K022 | 新增绘图测试场景的三文件注册模式 | 架构、扩展、模板 | .h + CMakeLists + MainWindow 三步注册。 | entries/K022_new_test_scaffold.md |
