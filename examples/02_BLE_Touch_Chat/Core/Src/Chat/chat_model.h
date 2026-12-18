#ifndef CHAT_MODEL_H
#define CHAT_MODEL_H
#include <stdint.h>
#define CHAT_BYTES 160U
#define CHAT_HISTORY 8U
typedef struct {char text[CHAT_BYTES+1];uint8_t sender,continued;} ChatMessage;
typedef struct {
 ChatMessage messages[CHAT_HISTORY];uint8_t count,offset;
 char draft[CHAT_BYTES+1],incoming[CHAT_BYTES+1];uint16_t draft_length,in_length;
 uint32_t revision,history_revision,last_byte,codepoint,min_value;uint8_t remaining;
} ChatModel;
void ChatModel_Init(ChatModel *s);
void ChatModel_Receive(ChatModel *s,const uint8_t *data,unsigned n,uint32_t now);
void ChatModel_Tick(ChatModel *s,uint32_t now);
void ChatModel_ResetReceive(ChatModel *s);
void ChatModel_Key(ChatModel *s,char key);
void ChatModel_Backspace(ChatModel *s);
void ChatModel_Clear(ChatModel *s);
void ChatModel_Sent(ChatModel *s);
uint32_t Chat_Decode(const char **p);
#endif
