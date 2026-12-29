
import QtQuick
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window

    width: 500
    height: 750
    visible: true
    title: "Qt 控件学习"

    Column {
        anchors.centerIn: parent
        spacing: 15

        // 1. 文本
        Text {
            text: "欢迎学习 Qt"
            font.pixelSize: 24
            font.bold: true
            color: "blue"
        }

        // 2. 输入框
        TextField {
            id: username
            width: 300
            placeholderText: "请输入用户名"
        }

        // 3. 密码输入框
        TextField {
            id: password
            width: 300
            placeholderText: "请输入密码"
            echoMode: TextInput.Password
        }

        // 4. 按钮
        Button {
            text: "登录"

            onClicked: {
                result.text = "你好，" + username.text
            }
        }

        // 5. 显示结果
        Label {
            id: result
            text: "等待操作"
        }

        // 6. 复选框
        CheckBox {
            text: "记住密码"
        }

        // 7. 开关
        Switch {
            text: "开启声音"
        }

        // 8. 单选按钮
        Row {
            spacing: 10

            RadioButton {
                text: "单人游戏"
                checked: true
            }

            RadioButton {
                text: "多人游戏"
            }
        }

        // 9. 下拉框
        ComboBox {
            width: 200

            model: [
                "简单",
                "普通",
                "困难"
            ]
        }

        // 10. 滑动条
        Slider {
            id: slider
            width: 300

            from: 0
            to: 100
            value: 50
        }

        // 11. 显示滑动条数值
        Label {
            text: "当前音量：" + Math.round(slider.value)
        }

        // 12. 进度条
        ProgressBar {
            width: 300

            from: 0
            to: 100
            value: slider.value
        }

        // 13. 数字调节框
        SpinBox {
            from: 1
            to: 100
            value: 10
        }
    }
}
