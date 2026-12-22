#ifdef _WIN32
static HWND win;static int cw,ch,active=1;
static WINDOWPLACEMENT prior={sizeof(WINDOWPLACEMENT)};
static void redraw(HDC dc){
 BITMAPINFO b={0};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);b.bmiHeader.biWidth=W;b.bmiHeader.biHeight=-H;b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;b.bmiHeader.biCompression=BI_RGB;
 int w=lo(cw,ch*W/H),h=w*H/W,u=(cw-w)/2,v=(ch-h)/2;
 if(u>0){PatBlt(dc,0,0,u,ch,BLACKNESS);PatBlt(dc,u+w,0,cw-u-w,ch,BLACKNESS);}
 if(v>0){PatBlt(dc,0,0,cw,v,BLACKNESS);PatBlt(dc,0,v+h,cw,ch-v-h,BLACKNESS);}
 SetStretchBltMode(dc,COLORONCOLOR);
 StretchDIBits(dc,u,v,w,h,0,0,W,H,pix,&b,DIB_RGB_COLORS,SRCCOPY);
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM k,LPARAM l){
 switch(m){
 case WM_CHAR:
  if(mode==GAME&&menu==4&&naming&&k<128)petType((int)k);
  return 0;
 case WM_DESTROY:quit=1;return 0;
 case WM_CLOSE:quit=1;return 0;
 case WM_PAINT:{PAINTSTRUCT p;HDC dc=BeginPaint(w,&p);redraw(dc);EndPaint(w,&p);return 0;}
 case WM_ERASEBKGND:return 1;
 case WM_RBUTTONDOWN:if(mode==GAME&&(menu||dialog))key[ESC]=1;return 0;
 case WM_MOUSEMOVE:case WM_LBUTTONDOWN:{
  if(!active)return 0;
  int sw=lo(cw,ch*W/H),sh=sw*H/W,click=m==WM_LBUTTONDOWN;
  if(sw&&sh){
   int x=((short)LOWORD(l)-(cw-sw)/2)*W/sw,y=((short)HIWORD(l)-(ch-sh)/2)*H/sh;
   if(x<0||x>=W||y<0||y>=H)return 0;
   pointControl(x,y,click);
  }
  return 0;
 }
 case WM_SIZE:cw=LOWORD(l);ch=HIWORD(l);return 0;
 case WM_ACTIVATEAPP:active=!!k;clearControls();return 0;
 // Alt or F10 must not open the (absent) window menu and eat the next key.
 case WM_SYSCOMMAND:if((k&0xfff0)==SC_KEYMENU)return 0;break;
 // Windows reports releases made while Alt is down as system keys.
 // Without this the released direction stayed held and June kept walking.
 case WM_SYSKEYUP:case WM_KEYUP:case WM_KEYDOWN:{
 if(m==WM_KEYDOWN&&menu==4&&naming&&k!=VK_RETURN&&k!=VK_ESCAPE&&k!=VK_BACK)return 0;
 int j=-1;
 switch(k){
 case VK_UP:case 'W':j=UP;break;case VK_DOWN:case 'S':j=DOWN;break;
 case VK_LEFT:case 'A':j=LEFT;break;case VK_RIGHT:case 'D':j=RIGHT;break;
 case VK_RETURN:case 'E':case 'Z':j=ACT;break;case VK_SPACE:case 'X':j=HIT;break;
 case VK_SHIFT:j=DASH;break;case VK_ESCAPE:j=ESC;break;case VK_TAB:j=TAB;break;
 case 'J':j=JOURNAL;break;case 'I':j=PACK;break;case 'P':j=PLAY;break;case 'F':j=PARRY;break;
 case 'V':j=FOCUS;break;case 'C':j=AIM;break;case 'R':j=RECALL;break;case 'B':j=SHOOT;break;
 case VK_BACK:j=ERASE;break;
 case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
 j=NOTE+(k-'0'+9)%10;break;
 case VK_F6:j=TRACKS;break;case VK_F7:j=NATURE;break;case VK_F8:j=EFFECTS;break;case 'Q':j=SKIP;break;case 'M':j=MUTE;break;case VK_F11:j=FULL;break;}
 if(active)binding((int)k,j,m==WM_KEYDOWN,!!(l&(1L<<30)));
 return 0;}}
 return DefWindowProcW(w,m,k,l);}
static void fullscreen(){
 fs=!fs;
 if(fs){
 // Placement remembers a maximized window, not just its rectangle.
 GetWindowPlacement(win,&prior);MONITORINFO info={sizeof(MONITORINFO)};
 GetMonitorInfoW(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&info);
 RECT r=info.rcMonitor;SetWindowLongW(win,GWL_STYLE,WS_POPUP|WS_VISIBLE);
 SetWindowPos(win,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
 }else{
 SetWindowLongW(win,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
 SetWindowPlacement(win,&prior);
 SetWindowPos(win,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);}
}
static HWAVEOUT device;
#define BS 576
#define QUEUE_DEPTH 6
static short samples[QUEUE_DEPTH][BS*2];
static WAVEHDR blocks[QUEUE_DEPTH];
static void pump(){
 static int pos=0;
 if(!device)return;
 for(int i=0;i<QUEUE_DEPTH;i++){
 WAVEHDR *b=blocks+pos;if(b->dwFlags&WHDR_INQUEUE)break;
 if(active)audio(samples[pos],BS);else memset(samples[pos],0,sizeof samples[pos]);
 waveOutWrite(device,b,sizeof *b);pos=(pos+1)%QUEUE_DEPTH;
 }}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){
 SetProcessDPIAware();
 init();save(0);
 WNDCLASSW wc={0};wc.style=CS_OWNDC;wc.hInstance=inst;wc.lpfnWndProc=proc;wc.lpszClassName=L"LordJune";wc.hIcon=LoadIconW(inst,MAKEINTRESOURCEW(1));wc.hCursor=LoadCursorW(NULL,MAKEINTRESOURCEW(32512));
 RegisterClassW(&wc);
 int sx=GetSystemMetrics(SM_CXSCREEN),sy=GetSystemMetrics(SM_CYSCREEN);
 float sc=lo(1.5f,lo((sx-36)/1152.f,(sy-100)/648.f));if(sc>=1&&sc<1.5)sc=1;
 RECT r={0,0,(int)(W*sc),(int)(H*sc)};AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
 int w=r.right-r.left,h=r.bottom-r.top;
 win=CreateWindowExW(0,wc.lpszClassName,L"The Legend of Lord June",WS_OVERLAPPEDWINDOW,(sx-w)/2,(sy-h)/2,w,h,NULL,NULL,inst,NULL);
 if(!win)return 1;
 draw();ShowWindow(win,SW_SHOW);UpdateWindow(win);
 WAVEFORMATEX format={WAVE_FORMAT_PCM,2,24000,96000,4,16,0};
 if(waveOutOpen(&device,WAVE_MAPPER,&format,0,0,CALLBACK_NULL)==MMSYSERR_NOERROR){
 each(i,blocks){blocks[i].lpData=(char*)samples[i];blocks[i].dwBufferLength=sizeof samples[i];waveOutPrepareHeader(device,&blocks[i],sizeof(WAVEHDR));}
 }else device=NULL;
 timeBeginPeriod(1);
 LARGE_INTEGER f,last,t;QueryPerformanceFrequency(&f);QueryPerformanceCounter(&last);
 while(!quit){
 MSG m;while(PeekMessageW(&m,NULL,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}
 if(quit)break;
 QueryPerformanceCounter(&t);dt=lo(.045f,(double)(t.QuadPart-last.QuadPart)/f.QuadPart);
 if(!active||IsIconic(win)){pump();Sleep(24);last=t;continue;}
 if(dt<.0162f){pump();Sleep(1);continue;}
 last=t;pump();
 if(key[FULL])fullscreen();
 update();if(requestScreen){requestScreen=0;fullscreen();}memset(key,0,sizeof key);draw();
 HDC dc=GetDC(win);redraw(dc);ReleaseDC(win,dc);pump();
 }
 if(mode==GAME&&!dialog&&!duel&&g.hp>0)save(1);
 if(device){waveOutReset(device);each(i,blocks)waveOutUnprepareHeader(device,&blocks[i],sizeof(WAVEHDR));waveOutClose(device);}
 timeEndPeriod(1);DestroyWindow(win);return 0;
}
#endif
