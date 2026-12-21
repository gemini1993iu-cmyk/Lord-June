#include "grab.h"
#include <assert.h>
static FILE *music;
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 if(music){short samples[2000];audio(samples,1000);draw();fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,music);}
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
  at(i,4,0,61);hold(14);shot(1001+i);
  int n=0;
  while(pit.wind<=0&&n++<75)frame(-1);
  assert(pit.wind>0);while(pit.wind>.23)frame(-1);
  shot(1011+i);
  frame(PARRY);hold(8);assert(pit.open>0&&g.hp==g.maxhp);
  for(n=0;g.beastHP&&n<280;n++){
   if(pit.wind>0&&pit.wind<.29&&lockout<=0&&blade<=0)frame(PARRY);
   else if(post<=0&&blade<=0)frame(HIT);
   else frame(-1);
  }
  if(g.beastHP)fprintf(stderr,"left hp %d, dir %d zone %d, d=%g\n",g.beastHP,g.face,g.zone,dist(pit.x,pit.y,g.x,g.y));
  assert(!g.beastHP);hold(17);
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
 assert(!solid(g.x,g.y));frame(ACT);assert(dialog==CAVE);hold(4);frame(ACT);assert(g.zone==34&&!g.beastHP);
 fprintf(stderr,"PASS clues, wrong readings, parries, kills, rewards, journal, menu, final reveal, Continue and six ascents.\n");
}
static void edgeCases(){
 titlepage();assert(save(0));frame(DOWN);frame(DOWN);frame(ACT);assert(confirmDeep);frame(ESC);assert(!confirmDeep&&mode==TALE);
 frame(ACT);frame(ACT);assert(menu==CAVE_HELP);frame(ACT);hold(20);
 Save prior=g;prior.version=4100;prior.zone=3;prior.x=401;prior.y=265;prior.hoard=999;
 assert(decodeRecord(&prior,offsetof(Save,glyphs))&&validRecord(&prior)&&!prior.hoard);
 at(0,5,0,24);frame(ACT);assert(g.zone==34&&!menu);
 at(0,4,0,89);frame(SHOOT);hold(6);assert(g.beastHP<below[0].hp);
 int hp=g.beastHP;assert(save(1));titlepage();assert(save(0));frame(ACT);assert(g.beastHP==hp);
 hold(20);at(0,4,0,36);g.hp=1;frame(SKIP);assert(g.hp==3);g.hp=1;hold(112);
 fprintf(stderr,"Defeat check %d hp enemy %d zone %d d %.2f wind %.2f menu %d\n",g.hp,g.beastHP,g.zone,landmark(0,0),pit.wind,menu);
 assert(g.hp==g.maxhp&&g.beastHP==below[0].hp&&landmark(0,0)<50);
 fprintf(stderr,"PASS shortcut confirmation, 4.1 save migration, locks, bow, wounded save, potion, defeat and restart.\n");
}
int main(int argc,char **argv){
 init();dt=1.f/24;
 if(argc>1)music=fopen("deep.pcm","wb");
 tour();if(music)fclose(music);else edgeCases();
}
