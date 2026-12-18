# ATK-MD0430屏幕与触摸

screen.c负责ILI9806G/NT35510 LCD、GT911/GT115x触摸初始化，然后运行Chat_Init/Chat_Update。实物已识别LCD 0x9806和触摸911，竖屏480×800。

LCD使用16位FSMC Bank4：RS PG0/A10、CS PG12、RD PD4、WR PD5、BL PB0；数据PD14/PD15/PD0/PD1、PE7..PE15、PD8..PD10。触摸使用软件I2C PB1/PF9，INT PF10，RESET PF11。模块自己初始化这些引脚与FSMC，CubeMX中不要重复配置。

atk_md0430.c/.h与fsmc.h基于用户提供的正点原子精英F103示例适配，保留原作者与版权声明；公开版本ASCII字库使用OFL-1.1的Unifont。screen_touch.c/.h使用DWT定时的软件I2C，读取最多5点并检查ACK、状态与范围。屏幕绘图通过行缓冲直接写LCD显存，不申请全屏RGB565缓冲。
