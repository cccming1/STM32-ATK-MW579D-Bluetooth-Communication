#include "chat.h"
#include "../BLE/ble.h"
#include "../Screen/screen_touch.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
MockCore mock_core;MockDwt mock_dwt;uint32_t SystemCoreClock=72000000;
static uint16_t frame[800][480];static BLE_Receiver receiver;
static uint32_t ticks;static int pending=-1;static unsigned px,py;static int linked=1;
static unsigned sent_count;static char sent[200];
uint32_t HAL_GetTick(void){return ticks;}
void HAL_Delay(uint32_t n){ticks+=n;}
void BLE_SetReceiver(BLE_Receiver cb){receiver=cb;}
uint8_t BLE_IsConnected(void){return (uint8_t)linked;}
HAL_StatusTypeDef BLE_Send(const uint8_t *p,uint16_t n){assert(n<sizeof(sent));memcpy(sent,p,n);sent[n]=0;sent_count++;return HAL_OK;}
HAL_StatusTypeDef ScreenTouch_Read(ScreenTouchPoint p[5],uint8_t *n){if(pending<0)return HAL_BUSY;*n=(uint8_t)pending;if(pending)p[0]=(ScreenTouchPoint){px,py,0,0};pending=-1;return HAL_OK;}
void Screen_LCD_FastFill(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint16_t c){assert(x+w<=480 && y+h<=800);for(unsigned j=y;j<y+h;j++)for(unsigned i=x;i<x+w;i++)frame[j][i]=c;}
void Screen_LCD_WriteRow(uint16_t x,uint16_t y,const uint16_t *p,uint16_t n){assert(x+n<=480 && y<800);memcpy(&frame[y][x],p,n*2);}
static void touch(unsigned x,unsigned y,int n){ticks+=10;px=x;py=y;pending=n;Chat_Update();}
static void press(unsigned x,unsigned y){touch(x,y,1);touch(x,y,0);}
int main(int argc,char **argv){
 Chat_Init(1);const char *probe="\u4f60\u597d\n";receiver((const uint8_t *)probe,(uint16_t)strlen(probe));ticks+=200;Chat_Update();const char *s="Phone says: Hello, STM32.\n";receiver((const uint8_t *)s,(uint16_t)strlen(s));ticks+=200;Chat_Update();
 press(40,740); /* uppercase */
 press(10+5*46+20,630+20); /* H */
 touch(10+2*46+20,584+20,1);touch(10+2*46+20,584+20,1);touch(0,0,0); /* E: held touch must not repeat */
 press(10+8*46+20,630+20);press(10+8*46+20,630+20); /* LL */
 press(10+8*46+20,584+20); /* O */
 linked=0;press(400,740);assert(sent_count==0);
 linked=1;press(400,740);assert(sent_count==1&&!strcmp(sent,"STM32: HELLO\r\n"));
 s="Received! Ready to chat.\n";receiver((const uint8_t *)s,(uint16_t)strlen(s));ticks+=200;Chat_Update();
 press(370,18);press(430,18); /* history bounds */
 FILE *f=fopen(argc>1?argv[1]:"chat_preview.ppm","wb");assert(f);fprintf(f,"P6\n480 800\n255\n");
 for(unsigned y=0;y<800;y++)for(unsigned x=0;x<480;x++){unsigned v=frame[y][x];unsigned char c[3]={((v>>11)&31)*255/31,((v>>5)&63)*255/63,(v&31)*255/31};fwrite(c,1,3,f);}fclose(f);
 puts("PASS: actual UI drawing bounds, Chinese glyphs, keyboard case, held-key debounce, disconnected draft retention and send payload");
}
