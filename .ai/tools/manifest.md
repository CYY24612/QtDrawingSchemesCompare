# 工具清单（Manifest）

| # | 工具名 | 功能 | 入参 | 出参 |
|---|--------|------|------|------|
| T1 | `cmake_configure.bat` | 配置VS2022+Qt 5.12.12构建环境 | 无 | 配置完成的build目录 |
| T2 | `cmake_build.bat` | 编译Debug/Release的可执行文件 | config名(默认Debug) | 编译产出的exe/dll |
| T3 | `windeployqt.bat` | 部署Qt DLL到输出目录 | exe路径, config名 | 部署完成的输出目录 |
| T4 | `pasv_fallback`(代码段) | PASV地址0.0.0.0回退127.0.0.1 | ip4: quint32 | 有效的IP地址 |
| T5 | `process_kill.bat` | 强制终止Patron相关进程 | 无 | 进程终止 |
| T6 | `grep_name_search.ps1` | 搜索项目中残留旧名称 | 旧名字符串 | 匹配文件/行列表 |
| T7 | `file_log_diagnosis`(模式) | 文件日志逐层收窄定位启动卡死 | 日志文件路径 | 定位到根因的报告 |
| T8 | `new_test_scaffold`(模式) | 新增绘图测试场景的标准三步 | 场景名（如"Lightfall"） | 注册完成的 .h + CMake + MainWindow |
