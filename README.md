# STM32 ATK-MW579D Bluetooth Communication

STM32F103ZET6与ATK-MW579D BLE双向通信示例，包含独立串口收发和4.3寸触屏聊天。两个目录均为完整STM32CubeIDE工程，可分别导入；不依赖Somnia App。

| 示例 | 功能 | 文档 |
|---|---|---|
| 01_BLE_UART | 手机文字→串口日志；HI/HELLO→PONG；KEY0主动发送 | [接线与操作](examples/01_BLE_UART/README.md) |
| 02_BLE_Touch_Chat | 手机/STM32气泡、收发方标识、触屏英文键盘、常用中文显示 | [屏幕聊天](examples/02_BLE_Touch_Chat/README.md) |

![聊天界面代码模拟预览](docs/chat-preview.png)

上图由实际C绘图测试代码模拟，非开发板照片。

## 快速开始

1. 使用正点原子精英STM32F103ZET6开发板与带底板ATK-MW579D。蓝牙TXD→PB11、RXD→PB10、STA→PA4、WKUP→PA15，共地；USART1保留电脑日志。
2. STM32CubeIDE导入其中一个examples目录，Clean / Build，再用ST-Link/SWD下载。已有源码可直接构建，无需先Generate Code。
3. USB_UART串口115200 8N1观察AT查询与透传就绪；iPhone使用LightBlue等BLE GATT工具连接，订阅模块TX Notify，再向RX特征写文字。
4. 先用01确认HI→PONG；接好ATK-MD0430屏幕后用02体验聊天。详细供电、完整接线与UUID见各示例README。

命令行可在各示例目录运行 `make` / `make test`。需要Python3、含newlib-nano的Arm GNU工具链；主机回归需要cc与ASan/UBSan。构建产物生成在各自build目录。

## 验证与许可证

两个公开示例已独立编译链接，蓝牙协议和聊天模型/UI主机回归通过。相同BLE驱动和原集成屏幕聊天已在实物验证；公开拆分版及替换后的开源字体尚需重新上板。具体记录见[验证说明](docs/VALIDATION.md)。

原创示例代码采用MIT；ST HAL/CMSIS、正点原子LCD驱动和OFL字体遵循各自声明，见[第三方说明](THIRD_PARTY_NOTICES.md)。
