import ctypes as c,sys,time
from ctypes import c_void_p as P,c_int as I, c_ulong as U,c_char_p as B
x=c.CDLL('libX11.so.6')
t=c.CDLL('libXtst.so.6')
x.XOpenDisplay.argtypes=[B]
x.XOpenDisplay.restype=P
d=x.XOpenDisplay(b':88')
x.XStringToKeysym.argtypes=[B]
x.XKeysymToKeycode.argtypes=[P,U]
x.XFlush.argtypes=[P]
t.XTestFakeKeyEvent.argtypes=[P,I,I,U]
for s in sys.argv[1:]:
 a=s.split(',')
 if a[0]=='wait':time.sleep(float(a[1]));continue
 keys=[x.XKeysymToKeycode(d,x.XStringToKeysym(j.encode())) for j in a[0].split('+')]
 for ev in [1,0]:
  for k in keys:
   t.XTestFakeKeyEvent(d,k,ev,0)
  x.XFlush(d)
  time.sleep((float(a[1]) if len(a)>1 else .07) if ev else .14)
