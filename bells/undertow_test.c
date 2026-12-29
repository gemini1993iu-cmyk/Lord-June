#include "grab.h"
#include <assert.h>
static void press(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void shot(int n){
 fade=notice=headtime=0;draw();grab(n);
}
int main(void){
 init();dt=1.f/24;play(1);g.watch=1;g.guard=2;g.mission=3;g.toll=1;
 for(int reply=0;reply<2;reply++){
  talk(90);if(!reply)shot(2316);
  choice=reply;next();assert(dialog==91+reply);
  assert(!strstr(lines(dialog).s,"father")&&!strstr(lines(dialog).s,"pulled you out"));
  assert(!since);
  for(int n=0;n<(reply?54:25);n++)press(-1);
  assert(dialog==91+reply);
  shot(reply?2312:2300);next();assert(dialog==93);shot(2301);
  next();assert(!dialog);
 }
 zone(0,188,517,0);fade=0;
 assert(!solid(g.x,g.y)&&nearestTrace()==3);
 shot(2302);press(ACT);assert(menu==5&&phase==LIFT&&!foundTrace(3));shot(2303);
 int coinsBefore=g.copper;
 press(ESC);assert(!menu&&!foundTrace(3)&&g.copper==coinsBefore);
 press(ACT);traceClick(615,402);update();memset(key,0,sizeof key);
 assert(phase==MEMORY&&foundTrace(3));now+=1;shot(2304);
 press(ACT);assert(menu==REFLECT&&thought==answerTrace(3));press(ACT);
 press(JOURNAL);assert(menu==6&&indexInBook(leaf,row)==3);shot(2305);press(ESC);
 press(ACT);press(ACT);assert(g.copper==coinsBefore);press(ESC);
 for(int i=0;i<48;i++){
  menu=5;readingId=i;phase=MEMORY;whisper[0]=0;
  if(i==47){g.finds[1]|=1u<<15;g.soulLaw=3;}
  visionStart=now;if(i==16)now+=3;draw();
  if(i==16)grab(2306);
  if(i==32)grab(2307);
  if(i==2)grab(2308);
  if(i==47)grab(2309);
 }
 assert(strstr(answerTrace(0),"coffin")&&!strstr(memoryText(0),"register"));
 g.moth=1;readingId=0;
 assert(strstr(memoryText(0),"paid")&&!strstr(memoryText(0),"letter"));
 shot(2314);menu=0;
 each(j,warrants)if(warrants[j].proof){
  g.jobs=j;dialog=READ_PROOF;draw();if(j==4)grab(2315);
 }
 closeTalk();startDeep();g.briefed=1;
 int present=0;
 for(int i=0;i<6;i++){
  enterDeep(i,0);menu=0;fade=0;
  press(JOURNAL);assert(menu==CHART);deepClick(652,607);update();memset(key,0,sizeof key);
  assert(menu==BESTIARY);
  for(int j=0;j<4;j++){
   assert(pit.specimen==j);int k=habitat[i][j];present|=1<<k;
   draw();if(k==REAPER)grab(2310);if(k==MIRE)grab(2311);
   press(RIGHT);
  }
  assert(!pit.specimen);press(LEFT);assert(pit.specimen==3);
  deepClick(600,471);assert(!pit.specimen);
  press(AIM);assert(menu==CHART);press(JOURNAL);assert(!menu);
  searchStore(i,0);draw();if(!i)grab(2313);press(ESC);
 }
 assert(present==(1<<KINDS)-1);
 puts("PASS both quay accounts, writ, bench, lift, cancellation, seal, recall, 48 readings, 8 warrants, six bestiary pages and all ten species");
}
