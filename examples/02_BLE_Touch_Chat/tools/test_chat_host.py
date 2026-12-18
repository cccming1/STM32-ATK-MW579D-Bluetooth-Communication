from pathlib import Path
import subprocess,tempfile
root=Path(__file__).resolve().parents[1]
mock=root/'tools/tests_chat';model=root/'Core/Src/Chat';screen=root/'Core/Src/Screen'
out=Path(tempfile.mkdtemp(prefix='atk-chat-tests-'))
base=['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=address,undefined','-I'+str(mock),'-I'+str(model),'-I'+str(screen)]
subprocess.run(base+[str(mock/'test_chat_model.c'),str(model/'chat_model.c'),'-o',str(out/'model')],check=True)
subprocess.run([str(out/'model')],check=True)
subprocess.run(base+[str(mock/'test_chat_ui.c'),str(mock/'ascii_font.c'),str(model/'chat.c'),str(model/'chat_model.c'),str(model/'chat_draw.c'),str(model/'chat_font.c'),'-o',str(out/'ui')],check=True)
subprocess.run([str(out/'ui'),str(out/'preview.ppm')],check=True)
print('PREVIEW',out/'preview.ppm')
