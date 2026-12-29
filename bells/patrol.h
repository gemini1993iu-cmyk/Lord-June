// The approach belongs to the expedition map. A patrol never teleports June to a battle.
typedef struct {
 float x,y,hx,hy,u,v,angle,gait,wind,span,cool,dead,hurt,release,turn,memory;
 int art,hp,max,moving;
} Scout;
#include "routes.h"
static Scout scouts[32];
static int arrowMark=-1,bowLock=-1;
static int patrolCount(int i){return i==6?4:17+3*i;}
static int cacheNear(int i){
 for(int j=0;j<2;j++)
  if(dist(g.x,g.y,stores[i][j][0],stores[i][j][1])<65&&clearShot(g.x,g.y,stores[i][j][0],stores[i][j][1]))return j;
 return -1;
}
static const char *records[]={
 "He paid us to steal the byre keys. I kept one.",
 "A child drew the cattle. Each beast has a man's face.",
 "We tied the red thread to the way home. It moved.",
 "A spool of gut. The last length is tied about a finger.",
 "I stopped the mill. The wheel turned against the water.",
 "Two wages sealed in pitch. One man made the mark of both.",
 "The abbess planted these roots on her son's grave.",
 "I heard him beg her to let the garden die.",
 "The miners took turns sleeping. In their dreams they dug.",
 "Six lamps. Seven shadows on the wall.",
 "When the watch changed, Father gave me his name.",
 "I shut the gate on him. He thanked me through the door."
};
// Chapter II can also be entered without visiting a smith in Aster.
static int cacheArm(int n){return (int[]){AXE,0,0,SCIMITAR,ESTOC,0,0,GREAT,0,0,0,0}[n];}
static void searchStore(int i,int j){
 int n=2*i+j;
 if(!(g.coffers>>n&1)){
  g.coffers|=1u<<n;
  if(cacheArm(n))g.owned|=1u<<cacheArm(n);
  g.copper=lo(9999,g.copper+7+i);g.potion=lo(3,g.potion+1);g.hp=lo(g.maxhp,g.hp+1);
  sound(39,.34);save(1);
 }
 pit.view=n;menu=RECORD;
}
static float patrolTime;
static void scatterScouts(int i){
 patrolTime=0;
 memset(scouts,0,sizeof scouts);arrowMark=bowLock=-1;
 const int stock[6][6]={{0,2,1,0,2,0},{2,0,3,4,2,1},{1,2,4,1,3,0},{3,5,1,2,4,0},{4,3,5,0,3,1},{5,4,3,2,1,0}};
 for(int j=0;j<patrolCount(i);j++){
  Scout *p=scouts+j;int kind=stock[i][(j+j/6)%6];
  if(j>=11)kind=(int[]){0,8,1,9,4,0,10,8,11,2,9,3,0,11,8,1,10,5,9,11,8}[(j-11+i*2)%21];
  p->hx=routes[i][j][0];p->hy=routes[i][j][1];
  p->x=p->hx+(j>=11?0:-18);p->y=p->hy;
  if(solid(p->x,p->y)){p->x=p->hx;p->y=p->hy;}
  p->angle=j*2.4;p->max=3+i+(kind==3||kind==1||kind==8||kind==9);p->art=kind;
  p->hp=(g.hunted>>j&1)?0:p->max;p->cool=.65+.17*(j%3);p->turn=.7+(j%7)*.24;
 }
}
#include "hunts.h"
static void harmScout(int i,int j,int damage){
 Scout *p=scouts+j;
 if(!p->hp)return;
 p->hp=hi(0,p->hp-damage);p->hurt=.22;p->wind=0;p->cool=.72;p->memory=2;
 hit(p->x,p->y-22);
 if(!p->hp){
  p->dead=.88;
  if(i==6){huntReward(j);return;}
  int t=takeTrophy(levelAt(i)-1,0);
  if(t>=0){char s[108];sprintf(s,"%s    /    %s",lot[t].grade,lot[t].name);say(s);}
  g.hunted|=1u<<j;g.cleared[i]=g.hunted;g.copper=lo(9999,g.copper+2+i/2);
  if((j+2*i)%4==1&&g.potion<3)g.potion++;
  soundAt(39,.18,clamp((p->x-g.x)/200,-.6,.6));
 }
}
static int canAim(int i,int j){
 if(j<0||j>=patrolCount(i)||!fitted(BOW)||!scouts[j].hp)return 0;
 Scout *p=scouts+j;
 return dist(g.x,g.y,p->x,p->y)<item(fitted(BOW)).reach*64&&clearShot(g.x,g.y,p->x,p->y);
}
static void patrolStep(int i){
 patrolTime+=dt;
 if(!canAim(i,bowLock))bowLock=-1;
 if(key[AIM]&&fitted(BOW)){
  int count=patrolCount(i);
  for(int n=1;n<=count;n++){
   int j=(bowLock+n)%count;
   if(canAim(i,j)){bowLock=j;break;}
  }
 }
 // Attack only visible actors. Lock a bow shot when the string is drawn.
 if(key[PARRY]&&lockout<=0&&blade<=0){parry=.235+wardBonus();lockout=.6;sound(13,.23);}
 if((key[SHOOT]||key[HIT])&&post<=0&&blade<=0&&stun<=0){
  shooting=!!key[SHOOT]&&fitted(BOW);struck=0;arrowMark=-1;
  if(!key[SHOOT]||shooting){
   fieldArm=fitted(shooting?BOW:HAND);fieldPower=attackPower(fieldArm);
   float nearest=shooting?item(fieldArm).reach*64:50+item(fieldArm).reach*6;
   for(int j=0;j<patrolCount(i);j++){
    Scout *p=scouts+j;float d=dist(g.x,g.y,p->x,p->y);
    if(p->hp&&d<nearest&&clearShot(g.x,g.y,p->x,p->y)){arrowMark=j;nearest=d;}
   }
   if(shooting&&bowLock>=0)arrowMark=bowLock;
   if(arrowMark>=0&&fitted(BOW))bowLock=arrowMark;
   if(arrowMark>=0){Scout *p=scouts+arrowMark;g.face=direction(p->x-g.x,p->y-g.y);}
   blade=.39;post=recovery(fieldArm)*(shooting?1.09-.062*item(fieldArm).speed:.65-.045*item(fieldArm).speed);sound(shooting?22:21,.32);
  }
 }
 if(blade>0){
  blade-=dt;
  if(!struck&&blade<=.2){
   struck=1;int id=fieldArm,landed=0;
   for(int j=0;j<patrolCount(i);j++){
    Scout *p=scouts+j;if(!p->hp||(shooting&&j!=arrowMark))continue;
    if(dist(g.x,g.y,p->x,p->y)<(shooting?item(id).reach*64:50+item(id).reach*6)&&clearShot(g.x,g.y,p->x,p->y))
     {harmScout(i,j,fieldPower+(!shooting&&p->memory<=0?1:0));landed=1;}
   }
   if(landed)practice(school(id),2);
  }
  if(blade<=0)shooting=0;
 }
 for(int j=0;j<patrolCount(i);j++){
  Scout *p=scouts+j;p->dead-=dt;if(!p->hp)continue;
  int level=i==6?denLevel(j)-1:i;
  p->release-=dt;p->hurt-=dt;p->cool-=dt;p->memory-=dt;p->moving=0;
  float d=dist(g.x,g.y,p->x,p->y);
  if(d>480){p->wind=0;continue;}
  if(p->wind>0){
   p->wind-=dt;
   if(p->wind<=0){
    p->release=.26;
    if(dist(g.x,g.y,p->u,p->v)<(p->art==5?46:32)&&inv<=0&&clearShot(p->x,p->y,g.x,g.y)){
     if(parry>0){practice(WARD,2);harmScout(i,j,4);sound(13,.47);}
     else if(!(down[PARRY]&&fitted(GUARDIAN)&&p->art!=5)){
      g.hp--;inv=1;stun=fitted(COAT)==HIDE||fitted(COAT)==PLATE?.06:.12;sound(11,.43);
      if(g.hp<=0){g.hp=g.maxhp;if(i==6){
       int z=g.zone;zone(z,z==3?400:78,z==3?642:304,z==3?0:3);inv=2;
       say("You wake beside the road. Something has licked the blood away.");return;
      }
      enterDeep(i,0);say("You wake at the landing.");return;}
     }else sound(13,.26);
    }
   }
   continue;
  }
  if(p->hurt>0||p->release>0)continue;
  int ranged=missiles(p->art);
  int seen=d<(down[DASH]?226:ranged?186:142)&&clearShot(p->x,p->y,g.x,g.y);
  if(i==6){
   // These are hunts. Monsters track a runner or a drawn blade, but
   // allow an unhurried traveller to reach the guild and the next chapter.
   seen=seen&&(p->memory>0||d<34||(down[DASH]&&d<72));
   if(g.zone==1&&!g.toll&&(j==3||g.x>878))seen=0;
  }
  if(seen)p->memory=1.55;
  int chase=p->memory>0&&dist(g.x,g.y,p->hx,p->hy)<264;
  if(chase&&seen&&d<(ranged?173:43)&&p->cool<=0){
   p->u=g.x;p->v=g.y;p->angle=atan2f(g.y-p->y,g.x-p->x);
   p->span=p->wind=(ranged?1.05:.80)-level*.036;
   p->cool=2.36-.13*level;
   soundAt(p->art==5?45:ranged?22:21,.22,(p->x-g.x)/355)->speed=.86;
   continue;
  }
  p->turn-=dt;
  if(p->turn<=0){p->turn=1.4+rng(j*23+(int)patrolTime)*1.8;p->u=p->hx+cosf(j+patrolTime)*54;p->v=p->hy+sinf(2*j+patrolTime)*48;}
  float dx=(chase?g.x:p->u?p->u:p->hx)-p->x,dy=(chase?g.y:p->v?p->v:p->hy)-p->y;
  if(chase&&d<(ranged?111:29)){dx*=-.55;dy*=-.55;}
  float r=hi(1,dist(0,0,dx,dy));
  float step=lo(r,(chase?54+level*5+gaitBonus(p->art):24)*dt);
  float u=p->x+step*dx/r,v=p->y+step*dy/r;
  for(int t=0;t<patrolCount(i);t++)if(t!=j&&scouts[t].hp){
   float l=dist(u,v,scouts[t].x,scouts[t].y);
   if(l<33){u+=(u-scouts[t].x)*(33-l)/hi(1,l)*.35;v+=(v-scouts[t].y)*(33-l)/hi(1,l)*.35;}
  }
  if(i==6&&g.zone==1){
   // Keep creatures clear of Harl, Sela and their walking lanes.
   each(n,rounds)if(rounds[n].z==1&&dist(u,v,townsfolk[n].x,townsfolk[n].y)<40){
    u=p->x;v=p->y;p->turn=0;
   }
  }
  float ox=p->x,oy=p->y;
  if(!solid(u,p->y))p->x=u;
  if(!solid(p->x,v))p->y=v;
  float len=dist(ox,oy,p->x,p->y);
  if(len>.08){p->angle=atan2f(p->y-oy,p->x-ox);p->moving=1;p->gait+=len/6;}
 }
}
