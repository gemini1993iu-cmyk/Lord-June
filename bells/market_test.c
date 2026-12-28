#include "grab.h"
#include <assert.h>
int main(){
 init();dt=.04;play(1);g.watch=1;
 for(int i=37;i<=46;i++){
  NPC a=obj[i];int k=(i-37)%5;
  zone(a.z,a.x,a.y+45,0);fade=0;
  assert(!solid(g.x,g.y));assert(nearest()==i);
  received=0;g.hp=3;g.copper=36;g.potion=0;g.gear=4;dialog=0;draw();grab(600+i);
  talk(i);draw();assert(atCounter());key[ACT]=1;update();key[ACT]=0;draw();if(i==37)grab(600);
  g.hp=1;g.copper=40;g.gear=0;g.potion=g.owned=0;memset(g.fit,0,sizeof g.fit);
  if(k==1||k==4){
   assert(trading());key[ACT]=1;update();key[ACT]=0;
   if(k==1)assert(!dialog&&g.copper==40-customItem(0).cost&&readyItem(CUSTOM));
   else{
    int v=i==41?SCIMITAR:ESTOC;assert(readyItem(v)&&g.copper==40-stock[v].cost);
    int money=g.copper;key[ACT]=1;update();key[ACT]=0;assert(g.copper==money);closeTalk();
   }
   talk(52+i-37);draw();closeTalk();continue;
  }
  int quoted=retailPrice(k);key[ACT]=1;update();key[ACT]=0;assert(g.copper==40-quoted);
  assert(!dialog&&(k==0?g.potion==1:k==3?g.hp==g.maxhp:g.gear&(1<<ware[k])));
  int money=g.copper;talk(i);choice=4;key[ACT]=1;update();key[ACT]=0;assert(g.copper==money&&!dialog);
  talk(52+i-37);draw();closeTalk();
 }
 g.hp=3;g.copper=36;g.gear=4;received=0;
 int ids[]={31,27,47,ROAD,30,303,SHRINE,28,36,48};
 each(i,ids){zone(4,320,299,0);fade=0;talk(ids[i]);draw();grab(602+i);closeTalk();}
 zone(10,529,760,0);fade=0;draw();grab(612);
 zone(2,640,763,0);fade=0;draw();grab(613);
 zone(0,80,320,0);fade=0;draw();grab(614);
 zone(1,800,296,0);fade=0;draw();grab(615);
 rect(0,0,W,H,0x817679);camx=camy=0;occlusion=(Img){0};
 int ids2[]={0,1,2,3,5,7,8,17,18,22,23};
 each(i,ids2)for(int j=0;j<4;j++)figure(ids2[i],54+104*i,142+153*j,j,0,0);
 grab(616);
 // Only June gets a translucent silhouette behind a foreground column.
 zone(0,73,320,0);g.gear=4;
 camx=depthX=0;camy=depthY=160;occlusion=depth[0];
 for(int face=0;face<4;face++){
  sprite(maps[0],0,0,W,H,camx,camy,W/2,H/2,0,0);
  figure(6,X(g.x),Y(g.y),face,4,0);int checked=0;
  for(int y=Y(269);y<Y(312);y++)for(int x=X(48);x<X(98);x++){
   int p=(y/2+camy)*occlusion.w+x/2;
   if((occlusion.p[p]&65535)>320){assert(pix[y*W+x]==maps[0].p[p]);checked++;}
  }
  assert(checked>2000);
  figure(0,X(g.x),Y(g.y),face,4,0);
  int revealed=0;
  for(int y=Y(269);y<Y(312);y++)for(int x=X(48);x<X(98);x++){
   int p=(y/2+camy)*occlusion.w+x/2;
   if((occlusion.p[p]&65535)>320&&pix[y*W+x]!=maps[0].p[p])revealed++;
  }
  assert(revealed>100&&revealed<checked);
 }
 zone(10,874,633,0);play(0);assert(!solid(g.x,g.y));
 g.face=3;for(int j=0;j<17;j++)update();
 assert(fabsf(cosf(bearing))<.01&&sinf(bearing)<-.99);
 assert(clips[58].n>3*24000&&clips[58].ch==2);
 assert(countof(doors)==54&&countof(obj)==105);
 fprintf(stderr,"Ten trades, ten room inspections and gate cue passed.\n");
}
