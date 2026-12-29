#include "battle_light.h"
static void beastArt(int i,int x,int y,int size,float t,float rad,int moving,float gait,float wind,float fx,int hurt){
 int face=direction(cosf(rad),sinf(rad));
 int f=i==0?(int[]){0,1,2,1}[(int)(t*11)%4]:moving?((int)gait%4):(int[]){0,1,2,3,2,1}[(int)(t*5)%6];
 if(i&&wind>0)f=4;
 if(i&&fx>0)f=i==1?7+((int)clamp((.34-fx)*9,0,2)):5;
 int u=x-size/2,v=y-size*116/128;
 actorImage(fiends,u,v,size,128*f,(4*i+face)*128,128,hurt);
}
// Flare facings run W, NW, N, NE, E, SE, S, SW. Gameplay and atlas share a foot pivot.
static int clipFrame(float gait,int moving,float wind,float span,float release,float dead,float idle){
 if(dead>0)return 18+(int)clamp(8*(1-dead/.88f),0,7);
 if(wind>0)return 12+(int)clamp(3.9*(1-wind/span),0,3);
 if(release>0)return 16+(release<.13);
 if(moving)return 4+((int)gait&7);
 return (int[]){0,1,2,3,2,1}[(int)(idle*6)%6];
}
static void hunter(int art,int x,int y,int size,int frame,float rad,int hurt){
 int row=((int)roundf(rad*4/PI)+4)&7;
 // Clamp the apparent ground contact of the running poses. Keep
 // aerial clips, dying poses and authored horizontal pivots intact.
 int pivot=137;
 if(art!=6&&frame<18){
  Img im=hunters[art];
  int bottom=0;
  for(int k=174;k>106&&!bottom;k-=2){
   U *pixels=im.p+(192*row+k)*im.w+192*frame;
   for(int j=56;j<136;j+=2)if((pixels[j]>>24)>142){bottom=k;break;}
  }
  if(bottom)pivot=clamp(137,bottom-12,bottom-4);
 }
 actorImage(hunters[art],x-size/2,y-size*pivot/192,size,192*frame,192*row,192,hurt);
}
// The actor pivots are those of a centred hex, including oversize attack frames.
// Never use a battle escort's Flare animation or its index for a cave scout.
static int cavePose(const Scout *p,float t){
 Denizen d=kin[p->kind];
 if(!p->hp)return d.fall?d.rest+d.attack+(int)clamp((1-p->dead/.88f)*d.fall,0,d.fall-1):0;
 if(p->wind>0||p->release>0){
  float u=p->wind>0?.45f*(1-p->wind/p->span):1-.55f*p->release/.26f;
  return d.rest+(int)clamp(u*d.attack,0,d.attack-1);
 }
 if(p->hurt>0&&d.rest>1)return 1;
 if(p->kind==HUSH||p->kind==REAPER)return (int[]){0,1,2,1}[(int)(t*6)&3];
 if(p->moving&&d.rest>1)return (int[]){0,1,0,d.rest-1}[(int)(p->gait*.46f)&3];
 return 0;
}
static void caveCreature(const Scout *p,int x,int y,float t){
 int k=p->kind;
 Denizen d=kin[k];Img a=tracks[k][cavePose(p,t)];
 int flying=k==GAUNT||k==HUSH||k==REAPER||k==CINDER;
 float fade=p->hp?1:smooth(p->dead/(d.fall?.24f:.82f));
 float lift=flying?17+6*sinf(t*3):p->moving?5*fabsf(sinf(p->gait*.7f)):0;
 float scale=d.scale*.01f*fade;
 int w=hi(1,roundf(a.w*scale)),h=hi(1,roundf(a.h*scale));
 int pivot=(int[]){18,29,27,26,29,27,30,28,36,30}[k];
 int top=y-h/2-roundf((pivot+lift/d.scale*100)*scale);
 int stride=p->release>0?14*sinf(PI*p->release/.26f):0;
 int left=x-w/2+roundf(stride*cosf(p->angle));
 int flip=cosf(p->angle)<0;
 if(k==EEL&&a.w==132)left+=flip?48:-48;
 sprite(a,left,top,w,h,0,0,a.w,a.h,flip,p->hurt>.17?0xffdbc0:0);
}
static void patrolArt(int i,int pass){
 int n=patrolCount(i),idx[32];
 int closest=-1;float best=220;
 for(int k=0;k<n;k++)if(scouts[k].hp){
  float d=dist(scouts[k].x,scouts[k].y,g.x,g.y);
  if(d<best&&clearShot(g.x,g.y,scouts[k].x,scouts[k].y)){best=d;closest=k;}
 }
 if(canAim(i,bowLock))closest=bowLock;
 for(int j=0;j<n;j++){
  idx[j]=j;
  for(int k=j;k>0&&scouts[idx[k-1]].y>scouts[idx[k]].y;k--){
   int a=idx[k-1];idx[k-1]=idx[k];idx[k]=a;
  }
 }
 for(int b=0;b<n;b++){
  int j=idx[b];Scout *p=scouts+j;
  if((p->y>g.y)!=pass||(!p->hp&&p->dead<=0))continue;
  int x=X(p->x),y=Y(p->y);
  if(x< -99||x>rw+99||y< -40||y>rh+166)continue;
  if(dist(g.x,g.y,p->x,p->y)>95&&!clearShot(g.x,g.y,p->x,p->y))continue;
  Denizen d=kin[p->kind];
  if(i==6){d.name=species[p->art];d.ranged=missiles(p->art);d.light=0xdba655;}
  if(p->hp)glow(x,y-47,78,d.light,p->wind>0?63:22);
  oval(x,y,37,12,0x120b15,147);
  if(p->wind>0){
   float q=1-p->wind/p->span;
   int u=X(p->u),v=Y(p->v);
   glow(x,y-54,46,0xdba655,62*q);
   if(d.ranged){float f=smooth((q-.55)/.45);glow(x+(u-x)*f,y-66+(v-y+66)*f,27,d.light,208);}
  }
  foot=p->y;
  if(i==6)hunter(p->art,x,y,fieldSize(p->art),clipFrame(p->gait,p->moving,p->wind,p->span,p->release,p->dead,clockgame+j),p->angle,p->hurt>.17);
  else caveCreature(p,x,y,clockgame+j);
  foot=0;
  if(!p->hp&&p->dead>.09){
   int v=y-65-46*(.88-p->dead);
   char msg[32];if(i==6){sprintf(msg,"+%d XP",outdoorXP(denLevel(j)));title(0,x,v,msg,GOLD);continue;}
   sprintf(msg,"+%d",2+i/2);
   icon(6,x-15,v,28);title(0,x+15,v,msg,GOLD);
  }
  if(j==closest&&p->hp&&(i==6||j==bowLock||p->memory>0||p->hp<p->max||p->wind>0)){
   char s[48];sprintf(s,"%s   Lv %d",d.name,i==6?denLevel(j):levelAt(i)-1);
   int v=y-(i==6?117:135),w=len(0,s)+17;
   box(x-w/2,v-12,w,26,0x120a10,215);center(0,x,v,s,CREAM);
   rect(x-w/2,v+13,w,5,INK);rect(x-w/2,v+13,w*p->hp/p->max,4,0xf1603b);
  }
 }
 if(!pass&&arrowMark>=0&&shooting&&blade>.2){
  float q=(.39-blade)/.19;int x=X(g.x),y=Y(g.y)-50;
  int dx=X(scouts[arrowMark].x)-x,dy=Y(scouts[arrowMark].y)-49-y;
  line(x+dx*q,y+dy*q,x+dx*(q-.13),y+dy*(q-.13),GOLD,3);
 }
 if(!pass&&i!=6)for(int k=0;k<2;k++){
  int x=X(stores[i][k][0]),y=Y(stores[i][k][1]);
  if(!(g.coffers>>(2*i+k)&1)&&x>0&&y>0&&x<rw&&y<rh){glow(x,y-32,89,GOLD,63);sparkle(x,y-66,6,GOLD);}
 }
}
