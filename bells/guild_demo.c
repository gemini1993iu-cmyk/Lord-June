// A guided recording. Cuts reposition June between shops. Prices, transfers,
// interactions and movement use the actual game input, renderer and mixer.
#include "grab.h"
#include <assert.h>
static FILE *track;
static void frameAt(int code,int n){
 for(int k=0;k<n;k++){
  if(!k&&code>=0)key[code]=1;
  update();memset(key,0,sizeof key);
  short samples[2000];audio(samples,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,track);
 }
}
static void walkFor(int dir,int n){down[dir]=1;frameAt(-1,n);down[dir]=0;}
static void visit(int shop){
 NPC a=obj[shop+37];zone(a.z,a.x,329,0);frameAt(-1,20);walkFor(UP,15);frameAt(-1,14);
 frameAt(ACT,46);assert(sheet==HELLO&&storeId==shop&&atCounter());
}
int main(){
 init();dt=1.f/24;track=fopen("out/guild.pcm","wb");assert(track);
 play(1);frameAt(-1,94);frameAt(ACT,65);frameAt(ACT,18);assert(!dialog);
 zone(4,445,166,3);frameAt(-1,19);frameAt(ACT,64);assert(dialog==47);frameAt(ACT,8);
 zone(10,1370,781,0);frameAt(-1,22);walkFor(UP,12);frameAt(ACT,69);assert(sheet==OUTSIDE);
 frameAt(ACT,35);assert(g.zone==17&&g.copper==28);walkFor(UP,16);frameAt(ACT,48);
 frameAt(DOWN,12);frameAt(ACT,26);frameAt(RIGHT,15);frameAt(DOWN,18);
 frameAt(ACT,18);frameAt(ACT,28);assert(g.cargo[0]);frameAt(TAB,37);frameAt(ESC,12);
 frameAt(UP,10);frameAt(UP,10);frameAt(ACT,47);assert(sheet==JOB);
 frameAt(ACT,32);assert(g.parcel);visit(0);frameAt(UP,9);frameAt(UP,9);frameAt(ACT,39);frameAt(ACT,39);
 assert(!g.parcel);frameAt(ACT,19);frameAt(DOWN,10);frameAt(ACT,17);frameAt(NOTE+1,35);frameAt(NOTE+2,32);frameAt(ESC,6);frameAt(ESC,6);
 visit(1);frameAt(ACT,16);frameAt(RIGHT,20);frameAt(DOWN,8);frameAt(RIGHT,32);frameAt(ESC,6);
 visit(9);frameAt(DOWN,9);frameAt(ACT,26);frameAt(NOTE+1,22);frameAt(NOTE+2,26);frameAt(NOTE+3,35);
 fclose(track);return 0;
}
