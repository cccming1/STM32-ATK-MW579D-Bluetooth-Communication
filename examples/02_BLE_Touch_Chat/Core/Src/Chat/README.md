# 屏幕聊天模块

- chat_model：不依赖HAL的UTF-8分包、消息历史、输入草稿与长度处理。
- chat_font：由开源Unifont生成的7444个非ASCII字形；见third_party/unifont。
- chat_draw：16px文字合成，按行写屏，不使用全屏帧缓冲。
- chat：PHONE / RECEIVED与STM32 / UART SENT气泡、键盘、状态与触摸。

Chat_Init注册BLE_SetReceiver，BLE_Update在前台交付原始字节。注册后不会自动回复PONG；手机收到的文字由屏幕SEND发送。接收错误用空回调清理未完成消息。CR/LF结束消息，无换行时150ms静默收尾；未完成UTF-8字符等待至1秒。每条160字节，超长按完整字符分成续条；仅保留最近8条，掉电不保存。字库外字符显示占位框，数据仍按Unicode保存。

键盘支持英文大小写、数字、符号、SPACE、DEL、SEND；需要松手再按，不支持拼音输入。OLDER/NEWER查看历史。发送格式STM32: <text>\r\n；UART成功不代表手机已收到，需要订阅Notify。断线或UART失败时保留草稿。

完整操作、接线与验证范围见工程根目录README.md。
