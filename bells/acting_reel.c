// Record the shipped renderer at real game speed. No overlays or music.
#include "main.c"
static void take(int frames){
 fade=notice=headtime=0;
 for(int i=0;i<frames;i++){
  update();draw();
  if(fwrite(pix,sizeof *pix,W*H,stdout)!=W*H)exit(1);
 }
}
static void resident(int i,int first,int reply){
 zone(rounds[i].z,rounds[i].x,rounds[i].y,2);
 greetWard(i);
 if(first)take(first);
 key[ACT]=1;update();key[ACT]=0;
 take(reply);closeTalk();
}
int main(void){
 init();dt=1.f/30;play(1);g.watch=g.leave=1;g.jobs=15;
 zone(4,287,255,2);talk(90);take(120);
 next();take(90);closeTalk();
 zone(0,310,309,2);talk(KING);next();next();take(90);closeTalk();
 zone(2,306,287,2);talk(CHIEF);next();next();next();take(90);closeTalk();
 resident(9,0,90);
 resident(0,90,90);
 resident(19,0,90);
}
