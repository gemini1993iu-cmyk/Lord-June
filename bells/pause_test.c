#include "grab.h"
#include <assert.h>
static int filmMode;
static FILE *stream;
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 if(filmMode){
  short samples[2000];audio(samples,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,stream);
 }
}
static void waitframes(int n){while(n-->0)frame(-1);}
static void point(int r){
 pausePoint(pauseEnd(r)-30,pauseY(r),1);frame(-1);
}
static void setup(){
 play(1);g.watch=1;g.gear=4;g.guard=2;g.mission=1;g.warningSent=2;g.pin=2;g.page=3;g.potion=2;
 zone(1,481,301,2);fade=0;headtime=0;
}
static void capture(int n){if(!filmMode){draw();grab(n);}}
static void demo(){
 setup();waitframes(22);frame(TAB);waitframes(34);capture(821);
 frame(DOWN);waitframes(15);frame(DOWN);waitframes(21);capture(822);
 frame(ACT);waitframes(23);frame(DOWN);waitframes(32);capture(823);
 frame(ESC);waitframes(11);frame(DOWN);waitframes(21);frame(ACT);waitframes(19);
 frame(ACT);waitframes(29);capture(824);frame(ESC);waitframes(14);
 frame(DOWN);waitframes(13);frame(DOWN);waitframes(15);frame(ACT);waitframes(13);
 frame(LEFT);waitframes(9);frame(DOWN);waitframes(16);frame(LEFT);waitframes(24);capture(825);
 frame(ESC);waitframes(19);frame(TAB);waitframes(8);down[RIGHT]=1;waitframes(25);down[RIGHT]=0;
}
static void checkPause(){
 each(i,volume)volume[i]=4;
 memset(testRecords,0,sizeof testRecords);
 setup();float oldTime=clockgame;down[UP]=1;frame(TAB);
 assert(menu==1);waitframes(24);assert(g.x==481&&g.y==301&&clockgame==oldTime);down[UP]=0;
 frame(UP);assert(pm.row==EXIT_GAME);frame(DOWN);assert(pm.row==GO_ON);frame(ACT);assert(!menu);
 frame(ESC);point(BAG);assert(menu==2);frame(TAB);assert(tabFilter==1);
 frame(ESC);assert(menu==1&&pm.row==BAG);point(BOOK);assert(pm.panel==P_BOOK);
 frame(DOWN);frame(DOWN);assert(pm.row==2);draw();frame(ESC);assert(pm.panel==P_HOME&&pm.row==BOOK);
 frame(TAB);frame(PACK);frame(NOTE+6);frame(ACT);assert(menu==1&&pm.panel==P_BOOK);
 frame(ESC);assert(menu==2);frame(PACK);assert(!menu);
 frame(TAB);point(SETTINGS);frame(LEFT);assert(volume[0]==3);
 point(3);assert(muted);point(3);point(4);assert(!muted&&requestScreen);requestScreen=0;
 point(6);assert(pm.panel==P_HOME);point(WRITE);
 for(int i=0;i<3;i++){g.copper=23+i;point(i);assert(pm.status[i+1]==1&&pm.record[i+1].copper==23+i);}
 g.copper=87;point(0);assert(pm.panel==P_CONFIRM);frame(ACT);assert(pm.panel==P_WRITE&&pm.record[1].copper==23);
 point(0);point(1);assert(pm.record[1].copper==87);
 frame(ESC);point(READ);point(2);assert(pm.panel==P_CONFIRM);frame(ESC);assert(pm.panel==P_READ&&g.copper==87);
 point(2);point(1);assert(!menu&&g.copper==24&&g.zone==1);
 Save check;assert(readRecord(0,&check)==1&&check.copper==24);
 testRecords[3].zone=400;frame(TAB);point(READ);point(3);assert(pm.panel==P_READ&&pm.status[3]<0&&g.copper==24);
 frame(ESC);point(TITLE_SCREEN);assert(pm.panel==P_CONFIRM);frame(ACT);assert(mode==GAME&&menu==1);
 point(TITLE_SCREEN);point(1);assert(mode==TALE&&hasSave);frame(ACT);assert(mode==GAME);
 zone(1,936,305,3);fade=0;talk(701);choice=2;next();assert(duel==18);
 warning=.42f;blade=.18f;int hp=g.hp;frame(TAB);waitframes(90);
 assert(duel==18&&g.hp==hp&&warning==.42f&&blade==.18f&&danger());
 assert(!strcmp(pauseLabel(WRITE),"Retry"));point(WRITE);point(0);assert(duel==18);
 point(WRITE);point(1);assert(!menu&&!duel&&g.hp==hp);
 g.briefed=1;
 for(int i=0;i<countof(maps);i++){
  zone(i,maps[i].w/2,maps[i].h/2,2);
  frame(TAB);draw();assert(menu==1&&pm.backdrop&&rw==W&&rh==H);
  assert(len(14,areaName(i))<440);
  frame(TAB);assert(!menu);
 }
 zone(0,351,267,0);fade=0;world();grab(828);frame(TAB);frame(DOWN);waitframes(16);capture(826);
 point(EXIT_GAME);waitframes(16);capture(827);point(0);assert(!quit);point(EXIT_GAME);point(1);assert(quit);
 fprintf(stderr,"PASS menu navigation, 40 backdrops, inventory, journal, settings, 3 manual saves, overwrite, autosave, invalid save rejection, frozen duel, retry, title and quit.\n");
}
int main(int argc,char **argv){
 init();dt=1.f/24;filmMode=argc>1;
 if(filmMode){stream=fopen("pause.pcm","wb");assert(stream);}
 demo();
 if(filmMode)fclose(stream);
 else checkPause();
}
