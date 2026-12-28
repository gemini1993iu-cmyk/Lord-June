// A cut reel recorded in-engine. The final audience uses a completed
// household checkpoint. run.c walks all fifteen assignments without cuts.
#include "grab.h"
#include <assert.h>
static FILE *track;
static int frames;
static void record(int code,int count){
 for(int i=0;i<count;i++){
  if(!i&&code>=0)key[code]=1;
  update();memset(key,0,sizeof key);
  short samples[2000];audio(samples,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,track);frames++;
 }
}
static void walkIn(int direction,int ticks){
 down[direction]=1;record(-1,ticks);down[direction]=0;record(-1,6);
}
static void view(int z,int x,int y,int d,int ticks){
 assert(!dialog);zone(z,x,y,d);record(-1,ticks);
}
int main(){
 init();dt=1.f/24;track=fopen("service.pcm","wb");assert(track);
 play(1);record(-1,23);grab(1800);record(-1,88);assert(dialog==90);grab(1801);
 record(DOWN,15);record(ACT,80);record(ACT,98);record(ACT,11);
 walkIn(DOWN,28);record(ACT,25);assert(g.zone==17);grab(1802);
 view(10,830,339,1,22);walkIn(LEFT,42);grab(1803);
 view(13,448,359,0,26);grab(1804);walkIn(UP,33);record(ACT,22);assert(g.zone==12);
 walkIn(LEFT,62);walkIn(UP,34);record(ACT,73);assert(dialog==CHECK_SEAL);grab(1805);record(ACT,7);
 view(13,364,347,0,19);walkIn(UP,12);record(ACT,87);assert(dialog==OFFER_WORK);grab(1806);record(ACT,8);
 view(8,354,340,0,30);grab(1807);walkIn(UP,13);
 record(ACT,74);assert(dialog==WEIGH_PROOF);record(DOWN,32);grab(1808);record(ACT,9);
 view(13,364,289,0,19);record(ACT,81);assert(dialog==REPORT_WORK);grab(1809);record(ACT,90);assert(g.jobs==1);grab(1810);record(ACT,7);
 view(8,344,192,0,23);record(ACT,87);assert(dialog==READ_PROOF);grab(1811);record(ACT,6);
 view(8,245,352,0,24);record(ACT,88);assert(dialog==WEIGH_PROOF);grab(1812);record(ACT,7);
 view(13,364,294,0,22);record(ACT,58);record(ACT,56);assert(g.jobs==2);record(ESC,7);
 view(13,720,165,0,21);record(ACT,29);assert(g.zone==9);
 g.jobs=15;g.judgements=0x2aaa;view(12,176,187,0,30);grab(1813);record(ACT,33);assert(g.zone==0);
 view(0,352,315,0,20);walkIn(UP,23);record(ACT,80);grab(1814);record(ACT,81);record(ACT,53);assert(dialog==102);record(DOWN,31);grab(1815);
 fprintf(stderr,"Frames %d at 24 FPS\n",frames);
 fclose(track);
}
