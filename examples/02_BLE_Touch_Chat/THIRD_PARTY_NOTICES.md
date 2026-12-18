# Third-party notices

`Drivers/STM32F1xx_HAL_Driver` and generated ST files under `Core` retain STMicroelectronics notices and the BSD-3-Clause license in their component LICENSE.txt files. `Drivers/CMSIS` and `Drivers/CMSIS/Device/ST/STM32F1xx` retain their original Arm/ST licenses. File headers take precedence for individual files.

The root MIT license applies to original demo code, including the BLE module, demo clock, main/MSP demo entry points, test harness, build scripts and documentation. It does not replace third-party licenses.

The LCD driver files `Core/Src/Screen/atk_md0430.c`, `atk_md0430.h` and `atk_md0430_fsmc.h` derive from ALIENTEK / Guangzhou Xingyi Electronic Technology Co., Ltd. examples supplied with the ATK-MD0430 module; their original copyright notices are preserved. These vendor-derived files are not covered by the demo MIT license. Their inclusion does not grant additional rights beyond the vendor terms.

The font data in `Core/Src/Chat/chat_font.c`, `Core/Src/Screen/atk_md0430_font.h` and `third_party/unifont/chat_subset.hex` is BLE Chat Bitmap, a subset derived from GNU Unifont 17.0.03, distributed under SIL Open Font License 1.1. See `third_party/unifont/OFL-1.1.txt`, `NOTICE.md` and upstream notices. Font tables are excluded from the demo MIT license.
