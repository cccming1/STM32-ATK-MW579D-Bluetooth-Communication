#include "chat.h"
#include "chat_model.h"
#include "chat_draw.h"
#include "../BLE/ble.h"
#include "../Screen/atk_md0430.h"
#include "../Screen/screen_touch.h"
#include "../Screen/screen_config.h"
#include <stdio.h>
#include <string.h>
#define BG 0x0843U
#define IN_BG 0x19ABU
#define OUT_BG 0x032BU
static ChatModel model;
static uint8_t available,held,upper,symbols,last_link;
static uint32_t poll_at,status_at,drawn_revision,drawn_history;
static const char *notice="Open TX Notify on phone before SEND";
static void text(unsigned x,unsigned y,unsigned w,unsigned lines,const char *s,uint16_t color,uint16_t bg)
{ChatDraw_Text(x,y,w,lines,s,color,bg);}
static void rect(unsigned x,unsigned y,unsigned w,unsigned h,uint16_t c){Screen_LCD_FastFill(x,y,w,h,c);}
static void receive(const uint8_t *p,uint16_t n)
{ChatModel_Receive(&model,p,n,HAL_GetTick());if(!p){notice="RX overflow/error: partial message discarded";drawn_revision=~model.revision;}}
static void history(void)
{
 rect(0,88,480,378,BG);
 unsigned end=model.count-model.offset,begin=end>3?end-3:0,slot=0;
 for(unsigned i=begin;i<end;i++,slot++){
  ChatMessage *m=&model.messages[i];unsigned x=m->sender?68:12,y=94+slot*122;uint16_t bg=m->sender?OUT_BG:IN_BG;
  rect(x,y,400,112,bg);
  text(x+10,y+5,380,1,m->sender?"STM32 / UART SENT":(m->continued?"PHONE / RECEIVED (+)":"PHONE / RECEIVED"),m->sender?0x07E0:0x07FF,bg);
  text(x+10,y+28,380,4,m->text,0xFFFF,bg);
 }
}
static char key_at(unsigned row,unsigned col)
{
 static const char *normal[4]={"1234567890","qwertyuiop","asdfghjkl.","zxcvbnm,?!"};
 static const char *symbol[4]={"1234567890","!@#$%^&*()","[]{}<>/\\|=","+-_:;\"'`~?"};
 char c=(symbols?symbol[row]:normal[row])[col];
 if(!symbols && upper && c>='a' && c<='z')c=(char)(c-'a'+'A');
 return c;
}
static void key(unsigned x,unsigned y,unsigned w,const char *s,uint16_t bg)
{rect(x,y,w,42,bg);unsigned len=(unsigned)strlen(s);text(x+(w-len*8)/2,y+13,w,1,s,0xFFFF,bg);}
static void keyboard(void)
{
 for(unsigned row=0;row<4;row++)for(unsigned col=0;col<10;col++) {char s[2]={key_at(row,col),0};key(10+col*46,538+row*46,42,s,0x21AE);}
 key(10,722,66,upper?"SHIFT*":"SHIFT",0x318C);key(80,722,66,symbols?"ABC":"SYM",0x318C);
 key(150,722,136,"SPACE",0x318C);key(290,722,66,"DEL",0x318C);key(360,722,110,"SEND",0x046A);
}
static void draft(void)
{
 rect(10,470,460,60,0x10A6);char s[36];snprintf(s,sizeof(s),"STM32 input %u/%u",model.draft_length,(unsigned)CHAT_BYTES);
 text(18,473,420,1,s,0x07FF,0x10A6);
 const char *p=model.draft; if(model.draft_length>104)p+=model.draft_length-104;
 text(18,494,444,2,p,0xFFFF,0x10A6);
}
static void status(void)
{
 rect(10,35,460,49,BG);text(14,39,330,1,BLE_IsConnected()?"BLE connected / UTF-8":"BLE not ready / disconnected",BLE_IsConnected()?0x07E0:0xFFE0,BG);
 text(14,63,450,1,notice,0xFFFF,BG);
}
static void send_draft(void)
{
 if(!model.draft_length)return;
 if(!BLE_IsConnected()){notice="Not connected: input kept";status();return;}
 uint8_t data[CHAT_BYTES+10];unsigned n=7U+model.draft_length;
 memcpy(data,"STM32: ",7);memcpy(data+7,model.draft,model.draft_length);data[n++]='\r';data[n++]='\n';
 if(BLE_Send(data,(uint16_t)n)==HAL_OK){ChatModel_Sent(&model);notice="UART sent; phone receipt needs Notify";}
 else notice="Send failed: input kept";
 status();
}
static void tap(unsigned x,unsigned y)
{
 if(y>=8 && y<33){
  if(x>=342 && x<400){if(model.count>3 && model.offset<model.count-3){model.offset++;model.history_revision++;}}
  else if(x>=402){if(model.offset){model.offset--;model.history_revision++;}}
  return;
 }
 if(y>=538 && y<718){unsigned row=(y-538)/46,col=x>=10?(x-10)/46:10;
  if(row<4 && col<10 && (y-538)%46<42 && (x-10)%46<42)ChatModel_Key(&model,key_at(row,col));
  return;}
 if(y>=722 && y<764){
  if(x>=10&&x<76){upper=!upper;keyboard();}
  else if(x>=80&&x<146){symbols=!symbols;keyboard();}
  else if(x>=150&&x<286)ChatModel_Key(&model,' ');
  else if(x>=290&&x<356)ChatModel_Backspace(&model);
  else if(x>=360&&x<470)send_draft();
 }
}
void Chat_Init(uint8_t touch_ok)
{
 ChatModel_Init(&model);available=touch_ok;held=upper=symbols=0;last_link=255;drawn_revision=~model.revision;drawn_history=~model.history_revision;
 BLE_SetReceiver(receive);rect(0,0,480,800,BG);
 text(14,12,300,1,"STM32 / BLE CHAT",0x07FF,BG);rect(342,4,56,28,0x21AE);text(350,10,48,1,"OLDER",0xFFFF,0x21AE);rect(402,4,68,28,0x21AE);text(414,10,56,1,"NEWER",0xFFFF,0x21AE);
 if(!available)notice="Touch unavailable; phone RX still works";
 status();history();draft();keyboard();poll_at=status_at=HAL_GetTick();
 text(14,779,450,1,"PHONE left | STM32 right | last 8 messages",0xBDF7,BG);
}
void Chat_Update(void)
{
 uint32_t now=HAL_GetTick();ChatModel_Tick(&model,now);
 if(available && (uint32_t)(now-poll_at)>=SCREEN_POLL_MS){
  poll_at=now;ScreenTouchPoint p[5];uint8_t n=0;
  if(ScreenTouch_Read(p,&n)==HAL_OK){if(!n)held=0;else if(!held){held=1;tap(p[0].x,p[0].y);}}
 }
 if(drawn_history!=model.history_revision){history();drawn_history=model.history_revision;}
 if(drawn_revision!=model.revision){draft();drawn_revision=model.revision;}
 uint8_t link=BLE_IsConnected();
 if(link!=last_link || (uint32_t)(now-status_at)>=1000U){last_link=link;status_at=now;status();}
}
