# Validation record — 2026-12-18

## Complete firmware builds

Built and linked with STM32CubeIDE's Arm GCC 13.3: Cortex-M3/STM32F103xE, gnu11, -O0, -Wall -Wextra -Werror. ELF, HEX and BIN outputs were generated.

| Project | Source files | text | data | bss |
|---|---:|---:|---:|---:|
| 01_BLE_UART | 20 | 16072 | 116 | 3532 |
| 02_BLE_Touch_Chat | 28 | 285844 | 148 | 5220 |

Sizes are bytes reported by arm-none-eabi-size. The target has 512 KB Flash and 64 KB RAM; the linker checks section placement. Validation used direct GCC builds, not automated CubeIDE GUI builds. Both projects include CubeIDE metadata and equivalent command-line build scripts.

## Host regression tests

Passed with host cc, AddressSanitizer and UndefinedBehaviorSanitizer:

- BLE: receive rearming, split HI/HELLO and PONG, read-only AT queries, unsupported CIVER compatibility, ENTM acknowledgement gating, overflow, timeout, UART recovery and raw-byte callbacks.
- Chat model: fragmented UTF-8, CJK data, CRLF, idle flush, fault reset, character-safe long-message splitting, history eviction, editing limits and emoji preservation.
- Actual C UI: drawing bounds, glyph rendering, letter-case keyboard, held-key handling, disconnected draft retention and send payload. The harness generates docs/chat-preview.png using English sample conversations.

Run `make` and `make test` in each example directory. tools/generate_font.py rebuilds font tables from the bundled OFL hex subset; firmware compilation requires neither network access nor operating-system fonts.

The English-only documentation/comment update passed both firmware builds and all host tests again. UTF-8 regression fixtures retain escaped code points so language coverage is preserved without non-English source text.

## Hardware scope

The integrated project previously demonstrated phone HI → STM32 → PONG and bidirectional touchscreen chat. The LCD reported 0x9806, touch reported 911, and USART3 ran at 115200 8N1. The tested module firmware rejects AT+CIVER.

The public examples remove unrelated peripherals and replace the original prototype font with a redistributable subset. The standalone firmware has not been flashed again. Separate entry points, example 01 KEY0/LED behavior, the public font and complete standalone images still need hardware checks. Host simulation does not validate electrical behavior, touch feel or wireless delivery.
