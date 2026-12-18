"""Generate BLE Chat Bitmap tables from the bundled OFL-1.1 hex subset."""
from pathlib import Path
root=Path(__file__).resolve().parents[1]
lookup={int(cp,16):data for cp,data in (line.split(':') for line in (root/'third_party/unifont/chat_subset.hex').read_text().splitlines())}
codes=sorted(cp for cp in lookup if cp>=128)
header='/* BLE Chat Bitmap, derived from GNU Unifont 17.0.03. Font data: OFL-1.1.\n * See third_party/unifont/ for copyright, license and editable hex source. */\n'
rows=[]
for cp in codes:
 data=lookup[cp];step=len(data)//16
 values=[int(data[j:j+step],16)<<(4 if step==2 else 0) for j in range(0,len(data),step)]
 rows.append('{'+','.join(hex(x) for x in values)+'}')
s=header+'#include "chat_font.h"\nstatic const uint16_t codes[]={' + ','.join(hex(cp) for cp in codes)+'};\n'
s+='static const uint16_t glyphs[][16]={\n'+',\n'.join(rows)+'\n};\n'
s+='const uint16_t *ChatFont_Glyph(uint32_t cp)\n{\n unsigned lo=0,hi=sizeof(codes)/sizeof(codes[0]);\n while(lo<hi){unsigned mid=lo+(hi-lo)/2;if(codes[mid]<cp)lo=mid+1;else hi=mid;}\n return lo<sizeof(codes)/sizeof(codes[0]) && codes[lo]==cp?glyphs[lo]:0;\n}\n'
(root/'Core/Src/Chat/chat_font.c').write_text(s)
rows=[]
for cp in range(32,127):
 data=lookup[cp];assert len(data)==32
 pixels=[int(data[j:j+2],16) for j in range(0,32,2)]
 cols=[sum(((pixels[y]>>(7-x))&1)<<(7-y%8) for y in range(block*8,block*8+8)) for x in range(8) for block in range(2)]
 rows.append('{'+','.join(hex(x) for x in cols)+'}')
s=header+'#ifndef BLE_CHAT_ASCII_FONT_H\n#define BLE_CHAT_ASCII_FONT_H\n#include <stdint.h>\n#define ATK_MD0430_FONT_16_CHAR_WIDTH 8\n#define ATK_MD0430_FONT_16_CHAR_HEIGHT 16\n#define ATK_MD0430_FONT_16_CHAR_SIZE 16\nconst uint8_t atk_md0430_font_1608[95][16]={\n'+',\n'.join(rows)+'\n};\n#endif\n'
(root/'Core/Src/Screen/atk_md0430_font.h').write_text(s)
print('Generated',len(codes),'non-ASCII glyphs and 95 ASCII glyphs')
