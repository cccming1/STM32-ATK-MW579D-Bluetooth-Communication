# ATK-MD0430 display and touch

screen.c initializes the ILI9806G/NT35510 LCD and GT911/GT115x touch controller, then runs Chat_Init/Chat_Update. The tested hardware reported LCD ID 0x9806 and touch PID 911, portrait 480 x 800.

The LCD uses 16-bit FSMC Bank4: RS PG0/A10, CS PG12, RD PD4, WR PD5 and backlight PB0. Data pins are PD14/PD15/PD0/PD1, PE7..PE15 and PD8..PD10. Software I2C touch uses PB1/PF9, INT PF10 and RESET PF11. This module initializes these pins and FSMC directly; do not duplicate that setup in CubeMX.

atk_md0430.c/.h and atk_md0430_fsmc.h are adapted from the supplied ALIENTEK Elite F103 example and retain author/copyright attribution. The ASCII font is an OFL-1.1 Unifont subset. screen_touch.c/.h uses DWT timing, checks ACK/status/coordinate ranges, and reads up to five points. Drawing writes a row buffer directly into LCD memory without allocating a full RGB565 framebuffer.
