# Qt Network Lab

这个独立工程用于学习 Mankala LAN Play 所需的 Qt 网络通信。工程不依赖 Mankala 源码、XMPP 账号或外网。

## 启动

双击 run.cmd。脚本会先编译并运行 CTest，成功后显示 Qt Quick 自检窗口。请从脚本启动，以便找到 Qt 动态库和 QML 插件。

也可以在 PowerShell 中执行

```powershell
Set-Location -LiteralPath 'D:\gg\930game\QT'
.\build.cmd
.\run.cmd
```

如果只想打开编辑器，在该目录运行 `code .`。用 VS Code 打开整个文件夹，按 Ctrl+Shift+B 编译并测试，按 F5 启动 GDB 调试。需要选择预设时，选择 ucrt64。可在 src/main.cpp 的 checkUdp 或 checkTcp 内设置断点。

## 文件

- src/main.cpp 实现 UDP 本机收发、TCP 双向回显和 QML 启动。
- src/Main.qml 显示检测结果。
- CMakePresets.json 固定编译器、构建目录及运行环境。
- .vscode 包含当前工作区的编译、调试和集成终端配置。
- build/ucrt64 是 Ninja 生成的构建目录。
- env.cmd 供命令提示符和脚本使用。普通 PowerShell 请使用 build.cmd 或 run.cmd。

## 环境和测试范围

工具链位于 D:\MankalaDev\msys64\ucrt64。使用 Qt 6.12.1、GCC 16.2.0、CMake 4.5.2、Ninja 1.13.2 和 GDB 18.1。移动工具链时同步修改 env.cmd、CMakePresets.json 和 .vscode 里的路径。请勿混用系统默认 TDM-GCC 或不同 Qt 发行版的 DLL。

自检只绑定 127.0.0.1，端口由系统分配。程序会检测 Qt Quick/QML 加载以及 UDP 和 TCP 数据往返。窗口不是联机大厅，尚未包含跨设备发现、邀请或游戏同步。自检中的阻塞等待只用于本机启动检查，后续交互式通信建议使用 Qt 的信号和槽。

这台机器上装有 Kirigami。最初的 Kirigami 示例在 GDB 退出阶段出现过偶发异常，因此当前示例只使用 Qt Quick Controls Basic。后续引入 Kirigami 时请单独验证调试退出流程。
