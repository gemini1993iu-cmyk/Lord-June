#include <windows.h>
#include <stdio.h>
static DWORD child;
static HWND game;
BOOL CALLBACK findGame(HWND w,LPARAM l){
 DWORD p;GetWindowThreadProcessId(w,&p);
 if(p==child&&IsWindowVisible(w)){
  char n[90];GetClassNameA(w,n,89);
  if(!strcmp(n,"LordJune")){game=w;return FALSE;}
 }
 return TRUE;
}
static void press(int k){
 PostMessageA(game,WM_KEYDOWN,k,1);Sleep(220);PostMessageA(game,WM_KEYUP,k,1);Sleep(395);
}
static void choose(int row){
 RECT r;GetClientRect(game,&r);
 int x=r.right*281/1152,y=r.bottom*(177+57*row)/648;
 PostMessageA(game,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(x,y));
 PostMessageA(game,WM_LBUTTONUP,0,MAKELPARAM(x,y));Sleep(270);
}
static int exists(char *path){
 WIN32_FILE_ATTRIBUTE_DATA d={0};
 return GetFileAttributesExA(path,GetFileExInfoStandard,&d)&&d.nFileSizeLow>200;
}
int main(){
 char dir[512],cmd[]="out\\Lord-June-Build-5.6.0.exe";
 GetFullPathNameA("out\\smoke-saves",395,dir,NULL);sprintf(dir+strlen(dir),"-%lu",GetTickCount());
 if(!CreateDirectoryA(dir,NULL)||!SetEnvironmentVariableA("LOCALAPPDATA",dir))return 3;
 char automatic[700],manual[700];
 sprintf(automatic,"%s\\The Legend of Lord June\\chapter1-bells28.sav",dir);
 sprintf(manual,"%s\\The Legend of Lord June\\chapter1-book1.sav",dir);
 STARTUPINFOA si={sizeof si};PROCESS_INFORMATION pi;
 if(!CreateProcessA(NULL,cmd,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi))return 4;
 child=pi.dwProcessId;
 for(int i=0;i<900&&!game;i++){EnumWindows(findGame,0);Sleep(125);}
 int code=5;
 if(game){
  SetForegroundWindow(game);Sleep(1700);press(VK_DOWN);press(VK_RETURN);Sleep(1250);press(VK_RETURN);Sleep(420);press(74);press(74);press(VK_TAB);Sleep(380);
  printf("Game launched. Separate test profile. Auto %d\n",exists(automatic));fflush(stdout);
  if(exists(automatic)){
   press(VK_DOWN);press(VK_DOWN);press(VK_DOWN);press(VK_RETURN);press(VK_RETURN);Sleep(1400);
   printf("Manual slot I written by game = %d\n",exists(manual));
   if(exists(manual)){
    press(VK_ESCAPE);press(VK_DOWN);press(VK_RETURN);press(VK_DOWN);press(VK_RETURN);press(VK_DOWN);press(VK_RETURN);Sleep(1100);
    code=IsWindow(game)&&exists(automatic)?0:6;
   }
  }
  PostMessageA(game,WM_CLOSE,0,0);
 }
 if(WaitForSingleObject(pi.hProcess,4800)==WAIT_TIMEOUT)TerminateProcess(pi.hProcess,1);
 CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
 return code;
}
