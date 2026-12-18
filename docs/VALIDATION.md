# 验证记录 — 2026-12-18

## 完整固件构建

使用STM32CubeIDE随附Arm GCC 13.3，Cortex-M3/STM32F103xE、gnu11、-O0、-Wall -Wextra -Werror，完整编译、链接，生成ELF/HEX/BIN。

| 工程 | 源文件数 | text | data | bss |
|---|---:|---:|---:|---:|
| 01_BLE_UART | 20 | 16072 | 116 | 3532 |
| 02_BLE_Touch_Chat | 28 | 285844 | 148 | 5220 |

数值单位为字节，来自arm-none-eabi-size。Flash容量512KB，RAM容量64KB；链接器检查段布局。未使用GUI自动构建；两工程附有CubeIDE元数据与等效直接GCC构建脚本。

## 主机回归

通过主机cc + AddressSanitizer/UndefinedBehaviorSanitizer执行：

- BLE：接收重挂接、分段HI/HELLO与PONG、只读AT查询、CIVER不支持兼容、ENTM确认门控、缓冲溢出、超时、UART错误恢复、原始字节回调。
- 聊天模型：UTF-8跨段、中文、CRLF、静默收尾、错误重置、长消息按完整字符拆分、历史淘汰、编辑长度限制、emoji数据保留。
- 实际C界面代码：绘图边界、中文点阵、大小写键盘、按住不重复、断线草稿保留、发送格式；生成docs/chat-preview.png。

运行方法：在每个示例目录执行make与make test。字体可用tools/generate_font.py从随附OFL hex子集重建；编译不依赖网络或系统字体。

## 实物边界

此前用户已在集成工程确认ATK-MW579D的手机HI→STM32→PONG双向通信，并确认带屏幕键盘的聊天收发正常。实测LCD ID为0x9806、触摸PID为911，USART3为115200 8N1，AT+CIVER在该模块固件中不支持。

此次公开版拆除无关外设，拆成两个完整工程，并用开源字体替换系统字体；没有再次烧录开发板。因此独立入口、01的KEY0/LED、公开版字体和完整固件仍需上板复核。主机模拟不能替代电气、触摸手感或BLE无线交付验证。
