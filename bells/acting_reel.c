// Record the shipped renderer at real game speed. No overlays or music.
#include "main.c"
static void take(int frames){
 fade=notice=headtime=0;
 for(int i=0;i<frames;i++){
  update();draw();
  if(fwrite(pix,sizeof *pix,W*H,stdout)!=W*H)exit(1);
 }
}
static void staff(int id,int x,int y,int face){
 zone(obj[id].z,x,y,face);
 courtTalk(FREE_TALK,id);take(90);closeTalk();
}
int main(void){
 init();dt=1.f/30;play(1);g.watch=g.leave=1;g.jobs=15;
 zone(4,287,255,2);talk(90);take(120);closeTalk();
 staff(99,259,347,0);
 staff(104,266,237,1);
 staff(97,370,291,0);
 zone(0,310,309,2);greetWard(0);take(90);closeTalk();
 zone(2,306,287,2);talk(CHIEF);take(90);closeTalk();
 zone(rounds[19].z,rounds[19].x,rounds[19].y,2);
 greetWard(19);take(90);
 key[ACT]=1;update();key[ACT]=0;take(90);
}
