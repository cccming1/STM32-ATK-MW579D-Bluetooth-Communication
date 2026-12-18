#include "chat_model.h"
#include <string.h>
static unsigned encode(uint32_t cp,char out[4])
{
 if(cp<128){out[0]=(char)cp;return 1;}
 if(cp<2048){out[0]=(char)(192|(cp>>6));out[1]=(char)(128|(cp&63));return 2;}
 if(cp<65536){out[0]=(char)(224|(cp>>12));out[1]=(char)(128|((cp>>6)&63));out[2]=(char)(128|(cp&63));return 3;}
 out[0]=(char)(240|(cp>>18));out[1]=(char)(128|((cp>>12)&63));out[2]=(char)(128|((cp>>6)&63));out[3]=(char)(128|(cp&63));return 4;
}
static void add(ChatModel *s,const char *text,uint8_t sender,uint8_t more)
{
 if(s->count==CHAT_HISTORY){memmove(s->messages,s->messages+1,(CHAT_HISTORY-1)*sizeof(ChatMessage));s->count--;}
 ChatMessage *m=&s->messages[s->count++];strncpy(m->text,text,CHAT_BYTES);m->text[CHAT_BYTES]=0;m->sender=sender;m->continued=more;s->offset=0;s->revision++;s->history_revision++;
}
static void flush(ChatModel *s,uint8_t more)
{if(s->in_length){s->incoming[s->in_length]=0;add(s,s->incoming,0,more);s->in_length=0;s->incoming[0]=0;}}
static void accept(ChatModel *s,uint32_t cp)
{
 if(cp=='\r'||cp=='\n'){flush(s,0);return;}
 if(cp=='\t')cp=' ';
 if(cp<32 || cp==127)cp=0xFFFD;
 char bytes[4];unsigned n=encode(cp,bytes);
 if(s->in_length+n>CHAT_BYTES)flush(s,1);
 memcpy(s->incoming+s->in_length,bytes,n);s->in_length+=(uint16_t)n;s->incoming[s->in_length]=0;
}
static void byte(ChatModel *s,uint8_t b)
{
 if(s->remaining){
  if((b&192)==128){s->codepoint=(s->codepoint<<6)|(b&63);if(--s->remaining==0){uint32_t cp=s->codepoint;accept(s,cp<s->min_value || cp>0x10FFFF || (cp>=0xD800&&cp<=0xDFFF)?0xFFFD:cp);}return;}
  s->remaining=0;accept(s,0xFFFD);
 }
 if(b<128){accept(s,b);return;}
 if(b>=0xC2&&b<=0xDF){s->remaining=1;s->codepoint=b&31;s->min_value=128;}
 else if(b>=0xE0&&b<=0xEF){s->remaining=2;s->codepoint=b&15;s->min_value=2048;}
 else if(b>=0xF0&&b<=0xF4){s->remaining=3;s->codepoint=b&7;s->min_value=65536;}
 else accept(s,0xFFFD);
}
void ChatModel_Init(ChatModel *s){memset(s,0,sizeof(*s));}
void ChatModel_Receive(ChatModel *s,const uint8_t *p,unsigned n,uint32_t now)
{if(!p){ChatModel_ResetReceive(s);return;}for(unsigned i=0;i<n;i++)byte(s,p[i]);s->last_byte=now;}
void ChatModel_Tick(ChatModel *s,uint32_t now)
{
 uint32_t idle=now-s->last_byte;
 if(s->remaining && idle>=1000U){s->remaining=0;accept(s,0xFFFD);}
 if(!s->remaining && s->in_length && idle>=150U)flush(s,0);
}
void ChatModel_ResetReceive(ChatModel *s){s->remaining=0;s->in_length=0;s->incoming[0]=0;}
void ChatModel_Key(ChatModel *s,char key)
{if(key>=32 && key<=126 && s->draft_length<CHAT_BYTES){s->draft[s->draft_length++]=key;s->draft[s->draft_length]=0;s->revision++;}}
void ChatModel_Backspace(ChatModel *s)
{if(s->draft_length){s->draft[--s->draft_length]=0;s->revision++;}}
void ChatModel_Clear(ChatModel *s){s->draft_length=0;s->draft[0]=0;s->revision++;}
void ChatModel_Sent(ChatModel *s){if(s->draft_length){add(s,s->draft,1,0);ChatModel_Clear(s);}}
uint32_t Chat_Decode(const char **p)
{
 const unsigned char *s=(const unsigned char *)*p;uint32_t cp;unsigned n;
 if(*s<128){cp=*s;if(*s)(*p)++;return cp;}
 if(*s>=0xC2&&*s<=0xDF){n=2;cp=*s&31;}
 else if(*s>=0xE0&&*s<=0xEF){n=3;cp=*s&15;}
 else if(*s>=0xF0&&*s<=0xF4){n=4;cp=*s&7;}
 else {(*p)++;return 0xFFFD;}
 for(unsigned i=1;i<n;i++){if(!s[i]||(s[i]&192)!=128){(*p)++;return 0xFFFD;}cp=(cp<<6)|(s[i]&63);}
 *p+=n;return cp;
}
