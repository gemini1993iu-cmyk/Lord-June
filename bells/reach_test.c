#include "grab.h"
#include <assert.h>
static void step(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void shot(int n){
 if(getenv("NO_STILLS"))return;
 draw();grab(n);
}
static void arrive(int z,int x,int y){
 zone(z,x,y,3);fade=headtime=menu=dialog=0;assert(!solid(x,y));
}
static int tally(void){int n=0;each(j,g.trophies)n+=g.trophies[j];return n;}
static void checkDrops(void){
 const int weight[4][5]={{830000,152000,17500,499,1},{752000,215000,31500,1495,5},
 {690000,254000,52000,3980,20},{300000,422000,260000,17500,500}};
 for(int j=0;j<4;j++){
  int actual[5]={0};
  for(int n=0;n<1000000;n++)actual[trophyBand(1+j*3,j==3,n)]++;
  for(int t=0;t<5;t++)assert(actual[t]==weight[j][t]);
 }
}
static void gearSheet(void){
 if(getenv("NO_STILLS"))return;
 Save state=g;
 rect(0,0,W,H,0x192331);
 for(int k=0;k<4;k++){
  int a=(int[]){STAFF,AXE,GLAIVE,GREAT}[k],s=(int[]){OAK,BUCKLER,KITE,KITE}[k];
  if(!owns(a))grantKit(a,0);if(!readyItem(a))equipItem(a);
  if(!owns(s))grantKit(s,0);if(!readyItem(s))equipItem(s);
  g.fit[COAT]=(int[]){0,HIDE,MAIL,PLATE}[k];g.fit[BOW]=k&1?LONGBOW:SHORTBOW;
  for(int j=0;j<8;j++)body(0,74+143*j,141+k*154,j%4,j>=4?5:1,0);
 }
 grab(2310);g=state;
}
static void exercise(void){
 Save before=g,old=g;
 old.version=5700;old.huntXP=99;old.trophies[1]=8;
 assert(!decodeRecord(&old,609)&&decodeRecord(&old,608)&&validRecord(&old)&&!old.huntXP&&!old.trophies[1]);
 old=g;old.version=6100;assert(!decodeRecord(&old,sizeof old-1)&&decodeRecord(&old,sizeof old));
 arrive(1,160,281);
 int count=tally();unsigned xp=caveXP();
 step(HIT);assert(blade>0);
 for(int k=0;k<16;k++)step(-1);
 assert(scouts[0].hp==0&&g.huntXP==5&&caveXP()==xp+5&&tally()==count+1);
 assert(g.practice[EDGES]>0);
 Save rec;assert(readRecord(0,&rec)==1&&rec.returnAt[0]&&rec.fortune&&rec.huntXP==5);
 arrive(1,160,281);assert(!scouts[0].hp);
 g.huntClock=g.returnAt[0];step(-1);assert(!scouts[0].hp);
 g.x=450;step(-1);assert(scouts[0].hp>0);
 arrive(REACH,306,308);step(SHOOT);assert(shooting&&fieldArm==LONGBOW);
 for(int k=0;k<17;k++)step(-1);
 assert(scouts[0].hp<scouts[0].max);
 step(PACK);step(FOCUS);assert(menu==TROPHY_BAG);step(ACT);assert(tally()==count+1);
 draw();step(ESC);assert(menu==2);step(ESC);
 arrive(HALL,317,272);g.copper=9999;g.trophies[4]=1;step(ACT);guildRow=4;step(ACT);
 assert(!confirmTrophy&&g.trophies[4]==1&&g.copper==9999);step(ESC);
 g.copper=32;grantKit(AXE,0);step(PACK);int list[32];int n=getList(list);
 for(int j=0;j<n;j++)if(list[j]==AXE)sel=j;
 rec=g;down[DASH]=1;draw();down[DASH]=0;assert(!memcmp(&g,&rec,sizeof g));
 step(ACT);assert(readyItem(AXE)&&owns(GREAT));step(ACT);assert(readyItem(STAFF));
 step(ESC);g=before;
}
int main(){
 init();dt=1.f/30;play(1);now=4.2;
 g.watch=g.toll=1;g.mission=3;g.guard=2;g.copper=28;
 grantKit(GREAT,1);grantKit(KITE,1);grantKit(MANTLE,1);
 grantKit(PLATE,1);grantKit(LONGBOW,1);grantKit(RUBY,1);
 checkDrops();exercise();gearSheet();
 for(int i=0;i<3;i++){
  int z=(int[]){1,REACH,3}[i];arrive(z,i==2?400:90,i==2?642:304);
  for(int j=0;j<4;j++){
   Scout *p=&scouts[j];
   if(solid(p->x,p->y))fprintf(stderr,"den %d %d blocked\n",z,j);
   assert(p->hp==2+denLevel(j)&&!solid(p->x,p->y));
  }
 }
 arrive(REACH,286,305);shot(2301);
 arrive(REACH,709,305);shot(2302);
 arrive(HALL,318,274);g.face=0;shot(2303);
 assert(byBroker());g.trophies[0]=6;g.trophies[1]=2;g.trophies[2]=1;
 step(ACT);assert(menu==GUILD_TRADE);step(DOWN);step(HIT);shot(2304);
 step(ACT);assert(confirmTrophy);step(ESC);assert(menu==GUILD_TRADE&&g.copper==28);
 step(ACT);step(ACT);assert(g.trophies[1]==0&&g.copper==34);step(ESC);
 arrive(1,362,289);shot(2305);
 step(PACK);for(int i=0;i<3;i++)step(RIGHT);shot(2306);step(ESC);
 arrive(39,600,358);g.face=0;g.slain=g.solved=g.bones=g.glyphs=63;g.beastHP=0;
 shot(2307);step(ACT);assert(menu==LAST_DOOR);shot(2308);step(DOWN);step(ACT);step(ACT);
 for(int j=0;j<37;j++)step(-1);
 shot(2309);
 puts("PASS dens, guild, gate");
}
