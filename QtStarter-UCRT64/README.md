# Hello Qt

这是独立的 Qt Quick 入门工程。工具链来自本机 D:\MankalaDev\msys64\ucrt64，不需要复制 Qt 安装目录。

## 第一次运行

1. 解压到新的文件夹，例如 D:\gg\930game\HelloQt。
2. 用 VS Code 打开含 CMakeLists.txt 的整个文件夹。若询问预设，选 ucrt64。
3. 双击 run.cmd 或在该文件夹的 PowerShell 中输入 .\run.cmd。点击窗口中央按钮，次数会增加。
4. 关掉窗口后再编译。Ctrl+Shift+B 只构建，F5 使用 GDB 调试 C++。本模板没有设置 QML 断点调试。

## 自己动手

- 打开 Main.qml，修改窗口 title 或按钮文字，保存后重新运行。
- 把 onClicked: window.count++ 改成 onClicked: window.count += 2。观察界面文字随 count 自动更新。
- 想添加重置按钮时，把原 Button 换成下面的 Column。保留外层 ApplicationWindow 及 count 属性。

```qml
Column {
    anchors.centerIn: parent
    spacing: 12
    Button {
        text: "已点击 " + window.count + " 次"
        onClicked: window.count++
    }
    Button {
        text: "清零"
        onClicked: window.count = 0
    }
}
```

## 创建下一个项目

重新解压原模板到另一个空目录，修改 CMakeLists.txt 中 project(HelloQt LANGUAGES CXX) 的 HelloQt 和 Main.qml 的 title。编译目标固定叫 app，run.cmd 和 .vscode/launch.json 也使用 app.exe。不要复用其他项目的 build 目录。

main.cpp 创建应用和 QML 引擎，再进入事件循环。Main.qml 定义界面和点击行为。CMakeLists.txt 把 Main.qml 打包成 qrc:/Main.qml，所以每次修改后需要重新编译。

本模板没有依赖 Qt Network。如果以后要用网络模块，在 find_package 的 COMPONENTS 后面追加 Network，在 target_link_libraries 的 PRIVATE 后面追加 Qt6::Network。
