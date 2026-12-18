# STM32 + ATK-MW579D BLE 收发示例

独立的 STM32CubeIDE / HAL 工程，面向正点原子精英 STM32F103ZET6 开发板与带底板 ATK-MW579D。手机通过 BLE 写入文字，STM32 经 USART3 接收并输出到 USART1；发送 `HI` 或 `HELLO` 后回复 `PONG`。也可按板载 KEY0 主动向手机发送文字。**不依赖 TFT/OLED、Somnia App 或中文字库。**

## 接线

先断电，按丝印核对方向；可使用精英板 ATK MODULE 排座。

| ATK-MW579D | STM32 精英板 |
|---|---|
| VCC | 5V（仅限带底板 D 版，IO仍为3.3V） |
| GND | GND |
| TXD | PB11 / USART3_RX |
| RXD | PB10 / USART3_TX |
| STA | PA4 |
| WKUP | PA15 |

- USART1：PA9 TX / PA10 RX，板载 USB_UART，115200 8N1 日志。
- USART3：PB10 TX / PB11 RX，115200 8N1；不要同时启用 I2C2。
- SWD：PA13/PA14；JTAG关闭，释放PA15。
- KEY0：PE4，按下低电平，25ms去抖。LED0：PB5，连接指示。
- 默认尝试8MHz HSE×9=72MHz，HSE起振失败时回退HSI/2×16=64MHz。Flash两等待周期，APB1÷2。

## 构建

### STM32CubeIDE

File → Import → General → Existing Projects into Workspace，选择仓库根目录。取消 Copy projects into workspace，Refresh / Clean / Build。工程名为 `ATK_MW579D_BLE_Demo`。通过ST-Link/SWD烧录生成的ELF。无需先Generate Code。IOC记录最小UART/GPIO配置；如重新生成，检查USER CODE中的Demo_Clock、BLE_Init/BLE_Update及Button_Update调用是否保留。

### 命令行

安装Python3与Arm GNU工具链（`arm-none-eabi-gcc`）；需要包含newlib-nano（nano.specs）；macOS上脚本也会查找CubeIDE自带完整工具链。可用ARM_GCC环境变量指定编译器路径。

```sh
make
make test
```

产物位于 `build/ATK_MW579D_BLE_Demo.elf/.hex/.bin`。BIN下载地址为 `0x08000000`。测试需要主机 `cc`（Clang/GCC）和AddressSanitizer/UBSan。

## 手机测试（LightBlue等BLE GATT工具）

1. 打开电脑USB_UART串口，115200 8N1；重启开发板。
2. 开机自动发送 `+++a`（无CRLF），查询AT、版本、UART、模式、UUID，再用 `AT+ENTM` 返回透传。实测模块不支持文档中的 `AT+CIVER`，该可选查询返回ERROR时跳过。其他查询失败会终止诊断并尝试退出配置。
3. 确认 `AT+MODE?` 返回 `S`，并看到ENTM确认后，用手机连接模块。默认广播名可能为ATK-BLE02。
4. Service：`9ECADC24-0EE5-A9E0-93F3-A3B50100406E`。UUID应以实际 `AT+UUID?` 返回为准。
5. 先订阅模块TX特征 `9ECADC24-0EE5-A9E0-93F3-A3B50300406E` 的Notify。
6. 向RX特征 `9ECADC24-0EE5-A9E0-93F3-A3B50200406E` 以UTF-8/ASCII写入 `HI`。电脑应打印 `BLE RX: HI`，手机应收到 `PONG`。
7. 按KEY0，手机应收到 `STM32: hello from KEY0`。UART发送成功不等于手机收到，需保持Notify订阅。

## 代码结构

- `Core/Src/BLE`：接收中断缓冲、AT查询、错误恢复、PONG及发送API。
- `Core/Src/main.c`：外设初始化、KEY0和LED。
- `Core/Src/demo_clock.c`：72MHz/64MHz时钟配置。
- `Drivers`：ST HAL / CMSIS依赖及其原始许可证。
- `tools/tests_ble`：模拟HAL下的协议/错误路径回归。

## 验证范围

2026-12-17：相同BLE驱动已在集成工程中由用户实物确认iPhone写入HI、STM32接收、PONG Notify回传。独立拆分工程已通过从零编译/链接（开启-Werror）和模拟回归；**独立工程的KEY0/LED和拆分后的完整固件尚需上板确认，不能把集成工程验收等同于每个独立入口均已验收。**

测试覆盖分段应答、CIVER兼容、接收重挂接、超时/溢出/错误恢复、原始字节回调与HI/HELLO分帧。演示是人工低速通信PoC：UART缓冲1024字节，前台阻塞打印可能造成持续大流量丢字；不会承诺无限吞吐或跨重启可靠交付。无日历业务、身份认证或应用层送达确认。

项目不包含用户日历、聊天记录、密钥、本机路径、系统字体或原厂PDF/示例压缩包。第三方文件遵循各自LICENSE，原创演示层见LICENSE。
