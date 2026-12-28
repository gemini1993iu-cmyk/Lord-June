#include "grab.h"
#include <assert.h>
static void strikeKey(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void dealer(int n){
 NPC a=obj[37+n];closeTalk();zone(a.z,a.x,a.y+45,0);fade=0;
 strikeKey(ACT);assert(atCounter()&&sheet==HELLO&&storeId==n);
}
int main(){
 init();play(1);g.watch=1;dt=1.f/24;
 g.hp=1;zone(4,204,188,1);fade=0;assert(!solid(g.x,g.y));strikeKey(ACT);assert(dialog==895);strikeKey(ACT);assert(!dialog&&g.hp==g.maxhp);
 assert(g.zone==4&&g.copper==32&&!strcmp(money(0),"0c"));
 assert(!strcmp(money(239),"19s 11c")&&!strcmp(money(240),"1g")&&!strcmp(money(253),"1g 1s 1c"));
 each(i,doors){
  Passage a=doors[i];if(a.to==4)assert(a.from==17);
  if(a.from==5)assert(a.to!=4&&a.to!=17);
  if(a.from!=10&&a.from!=2)continue;
  if(a.to!=17&&a.to!=22)continue;
  zone(a.from,a.x,a.y+41,0);fade=0;g.copper=240;
  strikeKey(ACT);assert(g.zone==a.from&&sheet==OUTSIDE&&g.copper==240);draw();
  strikeKey(ESC);assert(!dialog&&g.zone==a.from&&g.copper==240);
  g.copper=0;strikeKey(ACT);strikeKey(ACT);assert(g.zone==a.from&&g.copper==0&&dialog);strikeKey(ESC);
  g.copper=240;strikeKey(ACT);int fee=rent();
  strikeKey(ACT);assert(g.zone==a.to&&g.copper==240-fee&&!dialog);
  Save s;assert(readRecord(0,&s)==1&&s.zone==a.to&&s.copper==g.copper);
  for(int k=0;k<25;k++)strikeKey(-1);
  assert(g.copper==240-fee);
 }
 for(int j=0;j<10;j++){
  dealer(j);g.copper=0;
  assert(wrap(12,441,197,keepers[j].greeting,551,34,MILK,0)<=4);
  draw();choice=3;strikeKey(ACT);draw();strikeKey(ACT);
  assert(g.parcel&&g.drop&&g.copper==0&&destination()!=3&&destination()!=8);
  int to=destination();Save s;assert(readRecord(0,&s)==1&&s.drop==g.drop&&s.parcel==g.parcel);
  dealer(to);choice=3;strikeKey(ACT);strikeKey(ACT);
  assert(!dialog&&!g.drop&&!g.parcel&&g.copper==DAY_PAY);
 }
 for(int id=0;id<640;id++){
  int origin=id/64,cost=goods[id].price;
  assert(len(12,goods[id].name)<390&&lots[id].w>4&&lots[id].h>4);
  dealer(origin);g.copper=cost-1;choice=1;strikeKey(ACT);
  assert(sheet==STOCK);
  strikeKey(NOTE+(id/16)%4);int k=id%16;
  pointControl(196+k%4*96,197+k/4*96,1);assert(cursorLot==id%64);
  if(!(id%16))draw();
  strikeKey(ACT);assert(!confirmLot&&g.copper==cost-1&&!g.cargo[0]);
  g.copper=cost;strikeKey(ACT);assert(confirmLot&&g.copper==cost);strikeKey(ESC);assert(!confirmLot&&g.copper==cost);
  strikeKey(ACT);strikeKey(ACT);assert(g.copper==0&&g.cargo[0]==id+1);
  Save s;assert(readRecord(0,&s)==1&&s.cargo[0]==id+1);
  dealer(paired(origin));choice=2;strikeKey(ACT);
  assert(sheet==TRADE_BAG);strikeKey(ACT);strikeKey(ACT);
  assert(!g.cargo[0]&&g.copper==cost+freight(id));
 }
 closeTalk();g.hp=1;g.cargo[0]=193;strikeKey(PACK);strikeKey(PLAY);assert(viewCargo());
 draw();strikeKey(ACT);strikeKey(ACT);assert(!g.cargo[0]&&g.hp==2);strikeKey(ESC);strikeKey(ESC);
 assert(!menu);Save old=g;old.version=5400;old.cargo[0]=650;
 assert(decodeRecord(&old,580)&&!old.cargo[0]&&validRecord(&old)&&old.copper==g.copper);
 old.cargo[0]=641;assert(!validRecord(&old));old.cargo[0]=0;old.drop=4;assert(!validRecord(&old));
 fprintf(stderr,"PASS both tolls, all 10 contracts, 640 purchases and sales, legacy purse, parcel saves, field use and cancellation.\n");
 return 0;
}
