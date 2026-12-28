#include "grab.h"
#include <assert.h>
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void shot(int n){fade=0;draw();grab(n);}
static void challenge(int move){
 zone(1,950,303,3);g.hp=g.maxhp=4;g.toll=0;fade=0;
 talk(701);choice=2;next();assert(duel==18);
 attack=move;warning=.05;cooldown=0;botx=990;boty=303;
}
int main(){
 init();dt=1.f/60;play(1);g.watch=1;fade=0;g.gear=14;g.potion=2;
 frame(PACK);assert(menu==2);frame(ACT);assert(g.stowed==4&&g.gear==10);
 shot(710);frame(PACK);assert(menu==0);
 zone(7,320,310,0);frame(PLAY);assert(menu==3);
 const int hymn[]={0,2,4,1,5,4,3,1,0,10,2,5,9,8,7,4,6,5,7,10,4,3,2,0};
 each(i,hymn)frame(hymn[i]==10?ACT:NOTE+hymn[i]);
 frame(ERASE);frame(NOTE);frame(RIGHT);frame(HIT);
 assert(g.notes==24&&g.tempo==102&&replay);short pcm[800];
 for(int j=0;j<920;j++){frame(-1);audio(pcm,400);if(j==387)shot(711);}
 assert(!replay&&beat==24);frame(ESC);frame(PLAY);assert(!memcmp(g.score,(byte[]){0,2,4,1},4)&&g.notes==24);frame(PLAY);
 for(int z=24;z<=27;z++){
  zone(z,z%2?127:500,262,0);fade=0;g.hp=1;
  assert(!solid(g.x,g.y));shot(712+z-24);frame(ACT);assert(dialog);since=.24;frame(ACT);assert(!dialog&&g.hp==g.maxhp);
 }
 challenge(0);down[PARRY]=1;for(int i=0;i<22;i++)frame(-1);assert(g.hp==3);
 down[PARRY]=0;frame(PACK);frame(ACT);frame(ESC);assert(!g.stowed&&(g.gear&4));
 challenge(0);down[PARRY]=1;for(int i=0;i<22;i++)frame(-1);assert(g.hp==4&&stagger>0);
 challenge(1);for(int i=0;i<22;i++)frame(-1);assert(g.hp==2);
 down[PARRY]=0;challenge(1);frame(DASH);for(int i=0;i<22;i++)frame(-1);assert(g.hp==4&&g.x<920);
 for(int i=0;i<3;i++){talk(706);next();choice=i;next();shot(743+i);next();assert(g.judgment==i+1&&g.toll==3);}
 zone(4,270,244,2);g.gear=0;
 rect(0,0,W,H,0x786759);camx=camy=0;occlusion=(Img){0};
 for(int j=0;j<4;j++)for(int i=0;i<10;i++)figure(0,64+i*113,139+j*152,j,i,0);
 grab(716);
 fprintf(stderr,"PASS inventory, shield mitigation, dodge, heavy attack, all three judgments, organ score, four guest beds.\n");
}
