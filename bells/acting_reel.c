// Silent, real-time performance sampler. Each frame comes from draw().
// Capture command in notes/BUILD620.md. Do not use a player's saves.
#include "main.c"
static void take(int frames){
 fade=notice=headtime=0;
 for(int i=0;i<frames;i++){
  now+=dt;update();draw();
  if(fwrite(pix,sizeof *pix,W*H,stdout)!=W*H)exit(1);
 }
}
int main(void){
 init();dt=1.f/20;play(1);g.watch=1;
 zone(4,287,255,2);
 talk(90);take(83);
 next();take(117);next();next();
 recallTrace(0,0);take(104);menu=0;
 zone(30,135,310,2);
 recallTrace(32,0);take(103);menu=0;
 zone(31,160,282,2);
 recallTrace(36,0);take(93);
}
