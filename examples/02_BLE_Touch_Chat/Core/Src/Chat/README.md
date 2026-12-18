# Touchscreen chat module

- `chat_model`: HAL-independent UTF-8 stream handling, message history, draft editing and length limits.
- `chat_font`: 7444 non-ASCII glyphs derived from Unifont; see third_party/unifont.
- `chat_draw`: 16-pixel text rendering through row writes, without a full-screen framebuffer.
- `chat`: PHONE / RECEIVED and STM32 / UART SENT bubbles, keyboard, status and touch handling.

Chat_Init registers BLE_SetReceiver. BLE_Update delivers raw bytes in foreground context. Registering the callback disables automatic PONG replies; SEND transmits the screen draft. An empty callback signals a receive fault and discards partial input.

CR/LF ends a message. Otherwise 150 ms of UART silence completes it; incomplete UTF-8 characters wait up to one second. Each message holds 160 bytes. Longer input is split at character boundaries into continuation messages. The latest eight messages are kept in RAM. Unsupported glyphs use placeholders while Unicode data is retained.

The keyboard supports ASCII letters, case switching, digits, symbols, SPACE, DEL and SEND. Release a key before pressing it again. OLDER/NEWER scroll history. The outgoing format is `STM32: <text>\r\n`. UART success does not confirm phone receipt; subscribe to Notify. A disconnected or failed transmission preserves the draft.

See the project README for wiring, operation and validation scope.
