# 01 — Standalone BLE UART communication

A complete STM32CubeIDE/HAL project for the ALIENTEK Elite STM32F103ZET6 board and ATK-MW579D with carrier board. Text written by the phone is received over USART3 and logged over USART1. Sending `HI` or `HELLO` produces `PONG`; pressing KEY0 sends a message to the phone. No display is required.

## Wiring

Power off before wiring. Check signal labels and connector orientation; the Elite board's ATK MODULE socket may be used.

| ATK-MW579D | STM32 Elite board |
|---|---|
| VCC | 5 V, for the D variant with carrier board only; logic remains 3.3 V |
| GND | GND |
| TXD | PB11 / USART3_RX |
| RXD | PB10 / USART3_TX |
| STA | PA4 |
| WKUP | PA15 |

- USART1: PA9 TX / PA10 RX, board USB_UART, 115200 8N1 logs.
- USART3: PB10 TX / PB11 RX, 115200 8N1, no flow control. Do not enable I2C2 on these pins.
- SWD: PA13/PA14. JTAG is disabled to release PA15.
- KEY0: PE4, active low, 25 ms debounce. LED0: PB5, connection-level indicator.
- The clock helper attempts 8 MHz HSE x 9 = 72 MHz, falling back to HSI/2 x 16 = 64 MHz if HSE fails. Flash uses two wait states; APB1 is HCLK/2.

## Build

### STM32CubeIDE

Choose File → Import → General → Existing Projects into Workspace and select this directory. Disable Copy projects into workspace, then refresh, clean and build. The project name is `ATK_MW579D_BLE_Demo`. Flash the ELF through ST-Link/SWD.

Code generation is not required. If regenerating from the IOC, verify that the USER CODE hooks for Demo_Clock, BLE_Init, BLE_Update and Button_Update remain intact. The IOC records the basic UART/GPIO configuration; the clock hook runs before peripheral initialization.

### Command line

Install Python 3 and a complete Arm GNU toolchain containing `arm-none-eabi-gcc` and newlib-nano (`nano.specs`). On macOS the script also searches the STM32CubeIDE bundled toolchain. Use `ARM_GCC` to specify the compiler explicitly.

```sh
make
make test
```

Outputs: `build/ATK_MW579D_BLE_Demo.elf`, `.hex` and `.bin`. Load BIN at `0x08000000`. Host tests require `cc` with AddressSanitizer and UndefinedBehaviorSanitizer.

## Phone test with LightBlue or another BLE GATT tool

1. Open the PC USB_UART port at 115200 8N1 and reset the board.
2. The firmware sends `+++a` without CRLF, then queries AT, version, UART, mode and UUIDs before leaving configuration with `AT+ENTM`. The tested module rejects the optional `AT+CIVER` query; that error is skipped. Other query failures stop the probe and attempt to leave configuration.
3. Confirm `AT+MODE?` reports `S`. Wait for the ENTM acknowledgement before connecting the phone. The advertised name may be ATK-BLE02.
4. Service: `9ECADC24-0EE5-A9E0-93F3-A3B50100406E`. Use the actual `AT+UUID?` result if different.
5. Subscribe to module TX Notify: `9ECADC24-0EE5-A9E0-93F3-A3B50300406E`.
6. Write ASCII/UTF-8 `HI` to module RX Write: `9ECADC24-0EE5-A9E0-93F3-A3B50200406E`. The PC should log `BLE RX: HI`; the phone should receive `PONG`.
7. Press KEY0. The phone should receive `STM32: hello from KEY0`. Keep Notify enabled; successful UART transmission alone does not prove phone receipt.

## Code layout

- `Core/Src/BLE`: interrupt receive buffer, read-only AT probe, error recovery, PONG and send API.
- `Core/Src/main.c`: peripheral initialization, KEY0 and LED handling.
- `Core/Src/demo_clock.c`: 72/64 MHz clock configuration.
- `Drivers`: ST HAL/CMSIS dependencies and original licenses.
- `tools/tests_ble`: simulated HAL protocol and error-path tests.

## Validation scope

The same BLE driver was confirmed on hardware on 2026-12-17: iPhone HI write, STM32 reception and PONG Notify return. The standalone project passes a complete build with `-Werror` and host regression tests. Its separate entry point, KEY0/LED behavior and full standalone image still require a hardware check.

Tests cover split replies, CIVER compatibility, RX rearming, timeouts, overflow, UART recovery, raw-byte callbacks and HI/HELLO framing. This is a low-rate interactive demonstration. The UART ring holds 1024 bytes; blocking foreground logs can lose sustained high-volume input. It has no persistent message storage or application-level delivery acknowledgement.

Original demo code uses MIT. Third-party components retain their own licenses; see LICENSE and THIRD_PARTY_NOTICES.md.
