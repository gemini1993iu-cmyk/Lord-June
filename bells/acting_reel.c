// Silent real-time sampler, in-game models first, then the conversation.
// Capture with tools/reel621.sh. Linux tests use a separate save folder.
#include "main.c"
static void take(int frames){
 fade=notice=headtime=0;
 for(int i=0;i<frames;i++){
  now+=dt;update();draw();
  if(fwrite(pix,sizeof *pix,W*H,stdout)!=W*H)exit(1);
 }
}
static void staff(int id,int x,int y,int face){
 zone(obj[id].z,x,y,face);
 take(34);
 courtTalk(FREE_TALK,id);take(91);closeTalk();
}
int main(void){
 init();dt=1.f/20;play(1);g.watch=g.leave=1;g.jobs=15;
 staff(104,266,237,1);
 staff(99,259,347,0);
 staff(98,557,215,3);
 staff(97,370,291,0);
}
