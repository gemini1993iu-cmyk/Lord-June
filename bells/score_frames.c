// WEBP_STILLS=1 ./out/score_frames. Generate a location preview per music cue.
#include "grab.h"
int main(){
 init();dt=1.f/24;
 titlepage();age=4;draw();grab(1940);
 cutTo(7);age=2;draw();grab(1941);
 play(1);g.watch=1;age=5;
 for(int i=0;i<34;i++){
  int x=maps[i].w/2,y=maps[i].h/2;
  if(i==4){x=287;y=255;}
  if(i==1)y=302;
  if(i==10){x=767;y=417;}
  zone(i,x,y,2);
  for(int r=0;r<360&&solid(g.x,g.y);r+=6)
   for(int j=0;j<30&&solid(g.x,g.y);j++){
    g.x=x+cosf(j*.21f)*r;g.y=y+sinf(j*.21f)*r;
   }
  fade=notice=headtime=0;world();grab(1900+i);
 }
 zone(1,910,299,3);botx=990;boty=303;botdir=1;duel=18;
 world();grab(1942);
 startDeep();
 for(int i=0;i<6;i++){
  enterDeep(i,0);fade=headtime=0;
  g.x=deepSites[i][1][0];g.y=deepSites[i][1][1];
  world();grab(1934+i);
  engage(i);fight.clock=1;drawTrial(i);grab(1943+i);
 }
}
