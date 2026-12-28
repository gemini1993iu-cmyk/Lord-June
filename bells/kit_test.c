#include "grab.h"
#include <assert.h>
static void tap(int code){if(code>=0)key[code]=1;update();memset(key,0,sizeof key);}
static void show(int n){fade=0;draw();grab(n);}
int main(){
 init();play(1);dt=1.f/60;g.watch=1;g.mission=1;
 zone(15,320,263,0);
 int l[32];g.copper=0;talk(38);tap(ACT);tap(ACT);assert(!g.owned&&dialog==38);tap(ESC);
 for(int j=0;j<27;j++){
  talk(38);tap(ACT);g.copper=100;int cost=customItem(j).cost;
  for(int k=0,v=j;k<3;k++,v/=3)packClick(440+112*(v%3),180+140*k);
  assert(design()==j);
  tap(ACT);
  if(j){assert(g.copper==100&&replaceAsk);tap(ACT);}
  assert(!dialog&&g.copper==100-cost&&g.pattern==j&&readyItem(CUSTOM));
 }
 g.copper=300;
 for(int k=0;k<2;k++){
  zone(k?23:18,k?287:320,262,0);talk(k?46:41);tap(ACT);int n=getList(l);
  assert(n==(k?7:9));
  for(int j=0;j<n;j++){
   assert(!owns(l[j]));int old=g.copper;sel=j;tap(ACT);
   assert(readyItem(l[j])&&g.copper==old-item(l[j]).cost);
   tap(ACT);assert(g.copper==old-item(l[j]).cost);
  }
  tap(ESC);
 }
 zone(10,459,227,0);fade=0;assert(nearest()==64);
 int gold=g.copper;
 for(int j=0;j<4;j++){tap(ACT);assert(dialog==64);tap(ACT);}tap(ESC);
 assert(g.snacks[0]==3&&g.copper==gold-3);
 g.hp=1;tap(PACK);tap(NOTE+5);assert(getList(l)==1&&l[0]==PEAR);
 tap(ACT);assert(g.hp==2&&g.snacks[0]==2);tap(ESC);
 g.gear|=8;g.potion=2;
 equipItem(CUSTOM);equipItem(KITE);equipItem(MAIL);equipItem(RUBY);
 tap(PACK);tap(RIGHT);assert(getList(l)>12);if(l[sel]!=CUSTOM)tap(RIGHT);
 assert(l[sel]==CUSTOM);int damage=powerOf(CUSTOM);gold=g.copper;
 tap(HIT);tap(HIT);assert(powerOf(CUSTOM)==damage+1&&g.copper==gold-6);
 show(730);
 for(int j=0;j<10;j++)tap(DOWN);assert(topRow>0);
 for(int j=0;j<7;j++){tap(TAB);draw();}
 tap(ESC);zone(10,472,806,2);notice=headtime=0;show(731);
 zone(2,224,371,2);headtime=0;show(732);
 zone(1,942,302,3);fade=0;g.toll=0;talk(701);choice=2;next();assert(duel==18);
 botx=1065;boty=302;opening(1.4,"Test");tap(SHOOT);assert(shooting);
 for(int j=0;j<15;j++)tap(-1);
 assert(duel==18-powerOf(fitted(BOW)));
 fprintf(stderr,"PASS 27 recipes, reforge confirmation, 16 stock lines, payment, stacking, healing, rune, filters, scroll and bow hit.\n");
}
