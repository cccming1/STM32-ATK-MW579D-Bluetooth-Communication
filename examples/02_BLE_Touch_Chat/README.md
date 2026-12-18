# 02 — BLE触屏聊天

正点原子精英STM32F103ZET6 + 带底板ATK-MW579D + ATK-MD0430 4.3寸电容屏，竖屏480×800。左边显示PHONE / RECEIVED，右边显示STM32 / UART SENT；屏幕英文键盘可以回复手机。公开版保留中文显示，字体改为可分发的Unifont点阵，因此字形与原本机原型略有不同。

## 接线

蓝牙接线、115200 8N1设置和LightBlue特征UUID见[蓝牙示例](../01_BLE_UART/README.md)。USART1继续输出电脑日志；USART3 PB10/PB11连接模块；STA PA4、WKUP PA15；保留SWD并释放JTAG。

屏幕插精英板TFTLCD排座，断电核对方向与对齐；VDD 3.3V、背光V5 5V、IO 3.3V，LCD RESET接板RESET。

| 屏幕信号 | STM32 |
|---|---|
| CS / RS / WR / RD / BL | PG12 / PG0(A10) / PD5 / PD4 / PB0 |
| D0..D3 | PD14 / PD15 / PD0 / PD1 |
| D4..D12 | PE7..PE15 |
| D13..D15 | PD8..PD10 |
| Touch SCL / SDA / INT / RESET | PB1 / PF9 / PF10 / PF11 |

LCD为16位FSMC Bank4，触摸用独立软件I2C。Screen模块自行配置引脚，无需在CubeMX再初始化FSMC。该例移除了其他传感器与蜂鸣器依赖。

## 构建与使用

STM32CubeIDE：File → Import → General → Existing Projects into Workspace，选本目录，工程名ATK_MW579D_BLE_Chat。Refresh / Clean / Build，用ST-Link/SWD下载ELF。无需Generate Code；如重新生成，保留USER CODE中的Demo_Clock、BLE_Init、Screen_Init、BLE_Update和Screen_Update。IOC只记录UART及基础GPIO，屏幕引脚由模块配置。

命令行：安装Python3及含newlib-nano的Arm GNU工具链，运行 `make` 和 `make test`。macOS自动查找CubeIDE完整工具链，也可用ARM_GCC指定编译器。产物为build/ATK_MW579D_BLE_Chat.elf/.hex/.bin，BIN地址0x08000000。测试需要主机cc和ASan/UBSan。

开机自动只读AT查询，确认退出配置后连接手机。LightBlue先订阅TX Notify `9ECADC24-0EE5-A9E0-93F3-A3B50300406E`，再向RX Write `9ECADC24-0EE5-A9E0-93F3-A3B50200406E` 写入UTF-8文本。Service为 `9ECADC24-0EE5-A9E0-93F3-A3B50100406E`，以AT+UUID?实测值为准。

手机文字显示在左侧。触摸键盘输入，SHIFT切大小写、SYM/ABC切符号、SPACE空格、DEL删除、SEND发送；手机收到 `STM32: <text>\r\n`。本例把所有来信交给聊天界面，发送HI不会自动回复PONG。请在01示例中做HI/PONG诊断。

每条160字节，保存最近8条消息，OLDER/NEWER翻页，掉电不保留。CR/LF分消息，无换行时150ms静默后收尾；长消息建议加LF。字库外emoji/生僻字显示占位框。键盘输入限ASCII；手机可以发送常用中文。数据量适合人工聊天，UART/绘图仍有前台阻塞。

## 验证

原集成版本已由用户确认实物聊天收发与触摸正常。2026-12-18公开拆分版单独执行GCC完整构建及主机回归：UTF-8分包/错误/长度/历史、真实C绘图边界、按键与按住、断线保留草稿、发送前缀。公开版调整了字库并移除无关外设，尚未重新烧录实物。

[界面预览](../../docs/chat-preview.png)来自测试代码模拟，非开发板照片。

## 字体与来源

16px中文/标点与8×16 ASCII来自[GNU Unifont 17.0.03](https://unifoundry.com/pub/unifont/unifont-17.0.03/)，按SIL OFL-1.1分发，附带原始声明。无需系统字体；运行 `python3 tools/generate_font.py` 可从随附hex子集重新生成C表。ALIENTEK LCD驱动保留作者声明，详情见THIRD_PARTY_NOTICES.md。
