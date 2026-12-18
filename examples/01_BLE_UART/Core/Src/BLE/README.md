# BLE transport

USART3 RX interrupt ring buffer; foreground AT diagnostics and optional byte callback. Without a registered receiver, exact HI or HELLO returns PONG after LF/CR or 150ms UART silence. CIVER rejection is non-fatal; UART/MODE/UUID queries continue. No factory resets or persistent parameter writes. Use BLE_Send only after ENTM acknowledgement; BLE_IsConnected additionally checks STA low. Existing connection state is a pin indication, not application delivery confirmation.
