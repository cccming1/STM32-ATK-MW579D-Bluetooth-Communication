#include "chat_draw.h"
#include "chat_font.h"
#include "chat_model.h"
#include "../Screen/atk_md0430.h"
extern const uint8_t atk_md0430_font_1608[95][16];
void ChatDraw_Text(unsigned x,unsigned y,unsigned width,unsigned lines,const char *s,uint16_t fg,uint16_t bg)
{
 unsigned start=x,line=0;
 while(*s && line<lines){uint32_t cp=Chat_Decode(&s);unsigned w=cp<128?8:16;
  if(cp=='\n'||x+w>start+width){x=start;y+=18;if(++line>=lines)break;if(cp=='\n')continue;}
  if(x+w>480 || y+16>800)break;
  const uint16_t *glyph=cp>=128?ChatFont_Glyph(cp):0;uint16_t row[16];
  for(unsigned j=0;j<16;j++){
   for(unsigned i=0;i<w;i++){
    unsigned on;
    if(cp>=32 && cp<=126)on=atk_md0430_font_1608[cp-32][i*2+j/8]&(128U>>(j%8));
    else if(glyph)on=glyph[j]&(0x8000U>>i);
    else on=j==0||j==15||i==0||i==15||i==j;
    row[i]=on?fg:bg;
   }
   Screen_LCD_WriteRow((uint16_t)x,(uint16_t)(y+j),row,(uint16_t)w);
  }
  x+=w;
 }
}
