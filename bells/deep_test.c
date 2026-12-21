#include "grab.h"
#include <assert.h>
static FILE *music;
static int cutaway,recorded,keeps;
static void stillFrame(int id){if(music){draw();grab(id);}}
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 if(music&&cutaway!=0){if(cutaway>0)cutaway--;recorded++;short samples[2000];audio(samples,1000);draw();fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,music);}
}
static void hold(int n){while(n--)frame(-1);}
static void shot(int n){if(!music&&!getenv("NO_STILLS")){draw();grab(n);}}
static void at(int i,int j,int dx,int dy){
 g.x=deepSites[i][j][0]+dx;g.y=deepSites[i][j][1]+dy;g.face=0;
 if(solid(g.x,g.y))fprintf(stderr,"blocked %d %d %g %g\n",i,j,g.x,g.y);
 assert(!solid(g.x,g.y));notice=0;
}
static void flood(int i){
 // Test the actor's actual footprint every three world pixels.
 static byte seen[400*384];static int queue[400*384];int n=0,end=1;
 int start=(int)g.x/3+(int)g.y/3*400;memset(seen,0,sizeof seen);
 queue[0]=start;seen[start]=1;
 while(n<end){
  int c=queue[n++];
  for(int j=0;j<4;j++){
   int a=c+(int[]){-400,400,-1,1}[j];
   if((unsigned)a>=sizeof seen||seen[a])continue;
   int x=a%400*3,y=a/400*3;
   if(!solid(x,y)){queue[end++]=a;seen[a]=1;}
  }
 }
 for(int j=0;j<6;j++){
  int x=deepSites[i][j][0]/3,y=deepSites[i][j][1]/3;
  assert(seen[y*400+x]);
 }
 fprintf(stderr,"Depth %d   %d reachable cells, all six sites connected.\n",i+1,end);
}
static void walkkey(int dir,int n){down[dir]=1;hold(n);down[dir]=0;}
static void tactics(int i,int limit){
 int ticks=0,loss=0,phase=0,attacks=0;
 while(pit.fighting&&ticks++<limit){
  Trial *a=&fight;
  float x=a->bx-a->x,y=a->by-a->y,d=dist(x,y,0,0);
  phase|=a->phase;
  if(g.hp==1&&g.potion)key[SKIP]=1;
  down[LEFT]=down[RIGHT]=down[UP]=down[DOWN]=0;
  int danger=a->wind>0&&a->wind<.24&&threatened(a->x,a->y);
  int small=0;
  for(int j=0;j<packSize(i);j++){
   Minion p=pack[j];if(p.hp&&p.wind>0&&p.wind<.23&&dist(a->x,a->y,p.u,p.v)<34)small=1;
  }
  if(d>61&&a->clock>=0){
   if(fabsf(x)>15)down[x<0?LEFT:RIGHT]=1;
   if(fabsf(y)>15)down[y<0?UP:DOWN]=1;
  }
  int k=-1;
  if(a->focus==3&&a->phaseTime<=0)k=ACT;
  else if(danger&&a->heavy&&roll<=0&&a->wind<.16)k=DASH;
  else if(((danger&&!a->heavy)||small)&&lockout<=0&&parry<=0&&(!danger||a->wind<.16))k=PARRY;
  else if(a->clock>0&&a->phaseTime<=0&&post<=0&&blade<=0&&parry<=0&&
       (a->wind<=0||a->wind>.51)&&!small&&a->step<=0){
   if(d<68)k=HIT;else if(d>126)k=SHOOT;
  }
  if(k==HIT||k==SHOOT)attacks++;
  int hp=g.hp;
  frame(k);
  if(music&&i==5){
   if(ticks==5)stillFrame(1210);
   if(a->kind==BREATH&&a->wind>.2&&a->wind<.28&&!keeps){stillFrame(1211);keeps=1;}
   if(a->burst>.36&&a->burst<.4)stillFrame(1212);
   if(a->slash>0&&a->shock>.09&&a->shock<.13&&a->phase==2)stillFrame(1213);
   if(a->finish>.4&&a->finish<.46)stillFrame(1214);
  }
  if(hp>g.hp)loss+=hp-g.hp;
  if(!music&&ticks%12==0)draw();
 }
 memset(down,0,sizeof down);
 fprintf(stderr,"Depth %d, %.2fs, %d attacks, counters %d, evades %d, damage taken %d, hp left %d/%d, drops %d\n",i+1,ticks*dt,attacks,fight.counters,fight.evades,loss,g.hp,g.beastHP,g.spoils);
 assert(phase&&g.beastHP==0&&!pit.fighting&&g.spoils==i+1);
}
static void showcase(){
 startDeep();g.briefed=1;menu=0;g.guard=2;
 for(int i=0;i<6;i++){
  // Jump between rooms for the trailer. Combat and audio run at 24Hz.
  cutaway=-1;
  g.slain=g.solved=(1<<i)-1;g.bones=g.glyphs=g.hoard=(2<<i)-1;
  g.maxhp=g.hp=i==5?4:3;
  enterDeep(i,0);g.face=0;
  if(i==0||i==2||i==5){
   at(i,2,-62,36);hold(24);walkkey(RIGHT,7);hold(24);stillFrame(1160+i);hold(17);
  }
  at(i,4,0,61);fade=0;g.face=0;frame(-1);assert(pit.fighting);
  hold(32);stillFrame(1170+i);
  while(fight.wind<=0)frame(-1);
  hold(6);stillFrame(1180+i);
  if(i!=5)cutaway=65;
  tactics(i,2400);
  if(i==5){
   at(i,4,2,50);hold(47);stillFrame(1190);
   frame(ACT);hold(47);stillFrame(1191);
  }else takeSpoils(i);
 }
 fprintf(stderr,"Showcase frames %d, %.2f seconds\n",recorded,recorded/24.);
}
static void tour(){
 titlepage();hasSave=0;frame(DOWN);frame(ACT);assert(menu==CAVE_HELP);hold(22);shot(949);frame(ACT);hold(21);
 assert(g.zone==34&&g.briefed);walkkey(UP,11);
 frame(JOURNAL);shot(950);hold(25);frame(JOURNAL);
 for(int i=0;i<6;i++){
  assert(g.zone==i+34);hold(20);
  if(!music)flood(i);
  at(i,2,-60,34);walkkey(RIGHT,9);hold(15);shot(951+i);
  frame(ACT);assert(menu==EXAMINE&&pit.view==2);
  if(i==0||!music){shot(961+i);hold(54);}
  frame(ACT);
  at(i,1,47,24);walkkey(LEFT,8);g.face=0;hold(16);shot(971+i);
  frame(ACT);assert(menu==EXAMINE&&pit.view==1);shot(981+i);
  if(i==1)hold(55);frame(ESC);
  at(i,3,-38,18);hold(5);frame(ACT);assert(menu==EXAMINE&&pit.view==3);
  int old=g.gold;shot(991+i);frame(ACT);frame(ACT);frame(ACT);assert(g.gold==old);
  if(!music){
   assert(storeRecord(1,&g));Save rec;
   assert(readRecord(1,&rec)==1&&rec.hoard==g.hoard&&rec.zone==g.zone);
   frame(TAB);frame(TAB);assert(!menu);frame(PACK);draw();frame(ESC);assert(!menu);
  }
  at(i,4,0,61);hold(15);shot(1001+i);assert(pit.fighting&&pack[0].hp>0);
  for(int wait=0;fight.wind<=0&&wait<96;wait++)frame(-1);assert(fight.wind>0);
  hold(6);shot(1011+i);
  frame(TAB);assert(menu==1);float t=fight.wind;hold(3);assert(fight.wind==t);frame(ESC);
  frame(PACK);assert(menu==2);frame(ESC);
  tactics(i,2400);hold(45);shot(1061+i);
  assert(validRecord(&g));int cash=g.gold;assert(deepNear(i)==4);
  frame(ACT);assert(!g.spoils&&g.gold>cash&&owns(spoilsAt(i)));cash=g.gold;
  takeSpoils(i);assert(cash==g.gold);
  at(i,5,0,i==5?3:40);hold(i==5?39:9);shot(1021+i);
  frame(ACT);assert(menu==DECIPHER);
  if(!music){
   choice=(below[i].answer+1)%3;frame(ACT);assert(pit.reply==1);frame(ACT);assert(!pit.reply);
  }
  while(choice!=below[i].answer)frame(DOWN);
  shot(1031+i);if(i==1)hold(62);
  pointControl(550,359+choice*49,1);frame(-1);
  assert(pit.reply==2);shot(1041+i);if(i==1)hold(60);frame(ACT);
 }
 assert(g.finished&&g.slain==63&&g.solved==63&&g.hoard==63&&caveXP()==720&&menu==LAST_DOOR);
 shot(1051);hold(84);frame(ACT);frame(JOURNAL);shot(1052);frame(ESC);assert(!menu);
 if(music)return;
 titlepage();assert(save(0));frame(ACT);hold(24);assert(g.finished&&g.zone==39);
 for(int i=5;i>=0;i--){
  at(i,0,0,-16);frame(ACT);hold(21);assert(g.zone==(i?33+i:3));
 }
 assert(!solid(g.x,g.y));frame(ACT);assert(dialog==CAVE);hold(4);frame(ACT);assert(g.zone==34&&g.beastHP==below[0].hp);
 fprintf(stderr,"PASS clues, wrong readings, parries, kills, rewards, journal, menu, final reveal, Continue and six ascents.\n");
}
static void encounterCheck(){
 int cleared=g.slain;int xp=caveXP();
 at(0,4,0,76);hold(8);assert(!pit.fighting&&g.beastHP);
 frame(ACT);assert(pit.fighting&&levelAt(0)==2);
 tactics(0,2400);assert(caveXP()==xp&&g.slain==cleared&&g.spoils==1);
 assert(save(1));titlepage();assert(save(0));frame(ACT);hold(18);assert(g.spoils==1&&!g.beastHP);
 frame(ACT);assert(!g.spoils&&caveXP()==xp);
 Save temp=g;temp.zone=39;temp.version=5000;temp.beastHP=14;temp.slain=temp.finished=temp.solved=0;
 assert(decodeRecord(&temp,544)&&temp.beastHP==60&&validRecord(&temp));
 startDeep();g.briefed=1;menu=0;
 for(int i=0;i<6;i++){
  enterDeep(i,0);hold(21);at(i,4,0,60);frame(-1);assert(pit.fighting);
  if(i){assert(levelAt(i)>levelAt(i-1)&&below[i].hp>below[i-1].hp&&guardHP(i)>guardHP(i-1));}
  down[RECALL]=1;hold(51);down[RECALL]=0;assert(!pit.fighting&&landmark(i,0)<40);
 }
 enterDeep(5,0);hold(20);at(5,4,0,61);frame(-1);assert(pit.fighting);
 for(int n=0;n<950&&pit.fighting;n++)frame(HIT);
 assert(landmark(5,0)<50&&!g.slain);
 fprintf(stderr,"PASS rematch, first XP only, loot recovery, health conversion, retreat, level scaling and attack spam defeat.\n");
}
static void edgeCases(){
 titlepage();assert(save(0));frame(DOWN);frame(DOWN);frame(ACT);assert(confirmDeep);frame(ESC);assert(!confirmDeep&&mode==TALE);
 frame(ACT);frame(ACT);assert(menu==CAVE_HELP);frame(ACT);hold(20);
 Save prior=g;prior.version=4100;prior.zone=3;prior.x=401;prior.y=265;prior.hoard=999;
 assert(decodeRecord(&prior,offsetof(Save,glyphs))&&validRecord(&prior)&&!prior.hoard);
 confirmDeep=1;mode=TALE;pointControl(5,539,1);assert(!key[ACT]);pointControl(700,539,1);assert(key[ESC]);clearControls();confirmDeep=0;mode=GAME;
 at(0,5,0,24);frame(ACT);assert(g.zone==34&&!menu);
 at(0,4,0,89);hold(24);frame(SHOOT);hold(6);assert(g.beastHP<below[0].hp);
 int hp=g.beastHP;assert(save(1));titlepage();assert(save(0));frame(ACT);assert(g.beastHP==hp);
 hold(20);at(0,4,0,36);g.hp=1;frame(SKIP);assert(g.hp==3);g.hp=1;hold(147);
 fprintf(stderr,"Defeat check %d hp enemy %d zone %d d %.2f wind %.2f menu %d\n",g.hp,g.beastHP,g.zone,landmark(0,0),fight.wind,menu);
 assert(g.hp==g.maxhp&&g.beastHP==below[0].hp&&landmark(0,0)<50);
 fprintf(stderr,"PASS shortcut confirmation, 4.1 save migration, locks, bow, wounded save, potion, defeat and restart.\n");
}
int main(int argc,char **argv){
 init();dt=1.f/24;
 if(argc>1&&!strcmp(argv[1],"preview")){
  music=fopen("vigil.pcm","wb");assert(music);showcase();fclose(music);return 0;
 }
 if(argc>1){cutaway=-1;music=fopen("deep.pcm","wb");}
 tour();if(music)fclose(music);else {encounterCheck();edgeCases();}
}
