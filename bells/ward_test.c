#include "grab.h"
#include <assert.h>
static void frame(int e){
 if(e>=0)key[e]=1;
 update();memset(key,0,sizeof key);
}
static void shot(int n){
 if(getenv("NO_STILLS"))return;
 fade=notice=headtime=0;draw();grab(n);
}
static void walkChecks(){
 int count=0;
 each(i,rounds){
  Walk a=rounds[i];zone(a.z,40,40,0);fade=0;
  int length=a.dx+a.dy,found=0;
  for(int u=0;u<=length;u++){
   float x=a.x+(a.dx?u:0),y=a.y+(a.dy?u:0);
   if(solid(x,y))fprintf(stderr,"Blocked %d at %.0f %.0f\n",i,x,y);
   assert(!solid(x,y));
   for(int k=0;k<12&&!found;k++){
    float rad=k*PI/6;
    g.x=x+29*cosf(rad);g.y=y+29*sinf(rad);
    if(solid(g.x,g.y)||nearest()||gateNear()!=-1||nearestTrace()>=0)continue;
    townsfolk[i]=(struct Walker){u,x,y,3};
    if(nearWard(0)!=i)continue;
    frame(ACT);assert(dialog==WARD_TALK&&visitor==i);
    if(i==35)shot(2203);
    frame(ACT);assert(answering&&dialog==WARD_TALK);frame(ACT);assert(!dialog);
    count++;found=1;
   }
  }
  if(!found)fprintf(stderr,"Cannot talk to %d %s\n",i,ward[i].name);
 }
 printf("Reachable %d of %d\n",count,(int)countof(ward));fflush(stdout);
 assert(count==countof(ward));
}
static void fitChecks(){
 play(1);g.watch=1;g.copper=100;
 int cargo=0;
 each(i,goods){
  int id=refit(i);
  if(!id)continue;
  Save original=g;
  g.cargo[0]=i+1;toPack(0);frame(PLAY);assert(viewCargo());
  frame(ACT);assert(confirmLot&&g.cargo[0]);frame(ESC);assert(!confirmLot&&g.cargo[0]);
  frame(ACT);frame(ACT);assert(readyItem(id)&&!g.cargo[0]&&owns(id)&&validRecord(&g));
  g.cargo[0]=i+1;frame(ACT);frame(ACT);assert(g.cargo[0]);
  frame(PLAY);frame(ESC);g=original;cargo++;
 }
 printf("PASS %d trade fittings, cancellation, duplicate protection\n",cargo);
 equipItem(-1);equipItem(PLATE);equipItem(CORDIAL);assert(!g.fit[COAT]);
 grantKit(GREAT,1);grantKit(KITE,1);
 talk(201);next();assert(owns(OLDSTEEL)&&readyItem(GREAT));g.guard=2;
 talk(103);next();assert(owns(OAK)&&readyItem(KITE));closeTalk();
 grantKit(MANTLE,1);grantKit(PLATE,1);grantKit(LONGBOW,1);grantKit(RUBY,1);
 toPack(0);int list[32],n=getList(list);for(int j=0;j<n;j++)if(list[j]==GREAT)sel=j;shot(2201);
 for(int i=0;i<6;i++){
  int id=fitted(i);assert(id&&readyItem(id));
  packClick(75+114*(i%3),i<3?161:516);frame(-1);
  assert(!readyItem(id)&&owns(id));frame(ACT);assert(readyItem(id)&&validRecord(&g));
 }
 frame(AIM);assert(previewDir==3);frame(AIM);assert(previewDir==0);shot(2210);
 Save disk;assert(readRecord(0,&disk)==1&&!memcmp(disk.fit,g.fit,sizeof g.fit));
 frame(ESC);
}
static void insights(){
 play(1);g.watch=1;
 zone(8,145,357,0);fade=0;assert(useTrace()&&readingId==4);shot(2204);
 frame(ACT);assert(menu==REFLECT);shot(2205);frame(ACT);
 int copper=g.copper;
 frame(JOURNAL);frame(ACT);assert(menu==REFLECT);
 frame(ACT);assert(menu==6&&g.copper==copper);frame(JOURNAL);
 zone(10,902,360,1);walkWard(.69);shot(2200);
 zone(13,418,321,0);shot(2202);
 g.mission=3;g.guard=2;zone(3,402,258,0);fade=0;assert(!solid(g.x,g.y));shot(2211);
 frame(ACT);assert(dialog==CAVE);frame(ACT);assert(g.zone==34);
 for(int i=0;i<6;i++){
  enterDeep(i,0);menu=0;g.briefed=1;fade=0;
  for(int j=1;j<4;j++){
   deepInspect(i,j);frame(ACT);assert(menu==REFLECT&&thought==deepThought[i][j-1]);frame(ACT);
  }
  for(int j=0;j<2;j++){
   searchStore(i,j);frame(ACT);assert(menu==REFLECT&&thought==scrapThought[2*i+j]);frame(ACT);
  }
 }
 g.x=409;g.y=387;assert(deepNear(5)!=5);
 g.x=600;g.y=358;g.slain=g.solved=g.bones=g.glyphs=63;g.beastHP=0;
 assert(deepNear(5)==5);shot(2206);frame(ACT);assert(menu==LAST_DOOR);shot(2207);
 frame(DOWN);frame(ACT);shot(2208);frame(ACT);
 for(int i=0;i<44;i++)frame(-1);
 shot(2209);assert(g.finished==2);
}
int main(){
 init();dt=1.f/24;play(1);g.watch=g.toll=1;g.mission=3;g.guard=2;
 walkChecks();fitChecks();insights();
 puts("PASS ward walks, conversations, all gear slots, story gifts, refits, reading and cave endings");
}
