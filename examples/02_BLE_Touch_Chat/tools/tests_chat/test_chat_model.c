#include "chat_model.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ChatModel s;
int main(void){
 ChatModel_Init(&s);
 const unsigned char cn[]={0xE4,0xBD,0xA0,0xE5,0xA5,0xBD};
 ChatModel_Receive(&s,cn,1,0);ChatModel_Tick(&s,500);assert(s.count==0);
 ChatModel_Receive(&s,cn+1,2,501);ChatModel_Receive(&s,cn+3,3,502);
 ChatModel_Tick(&s,653);assert(s.count==1 && !strcmp(s.messages[0].text,"\u4f60\u597d"));
 ChatModel_Receive(&s,(const uint8_t *)"one\r\ntwo\n",9,700);assert(s.count==3);
 assert(!strcmp(s.messages[1].text,"one")&&!strcmp(s.messages[2].text,"two"));
 ChatModel_Receive(&s,cn,1,800);ChatModel_Receive(&s,0,0,800);ChatModel_Tick(&s,1900);assert(s.count==3);
 unsigned char long_cn[300];for(unsigned i=0;i<100;i++)memcpy(long_cn+3*i,cn,3);
 ChatModel_Receive(&s,long_cn,300,2000);ChatModel_Tick(&s,2151);assert(s.count==5);
 assert(strlen(s.messages[3].text)==159&&strlen(s.messages[4].text)==141);
 for(unsigned i=0;i<300;i++)ChatModel_Key(&s,'X');assert(s.draft_length==160);
 ChatModel_Backspace(&s);assert(s.draft_length==159);ChatModel_Sent(&s);assert(!s.draft_length && s.messages[5].sender==1);
 for(unsigned i=0;i<30;i++)ChatModel_Receive(&s,(const uint8_t *)"x\n",2,3000+i);
 assert(s.count==8);for(unsigned i=0;i<8;i++)assert(!strcmp(s.messages[i].text,"x"));
 ChatModel_Init(&s);const unsigned char bad[]={0xFF,0xC0,0x80,'A','\n'};ChatModel_Receive(&s,bad,sizeof(bad),0);
 assert(s.count==1&&strstr(s.messages[0].text,"A"));
 ChatModel_Receive(&s,(const uint8_t *)"\xF0\x9F\x98\x80\n",5,0);assert(s.count==2);
 const char *p=s.messages[1].text;assert(Chat_Decode(&p)==0x1F600&&!*p);
 puts("PASS: fragmented UTF-8, CJK, CRLF, idle flush, fault reset, long-message splitting, history eviction, editing limit and emoji preservation");
}
