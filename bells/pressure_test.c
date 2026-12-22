#define main old_main
#include "deep_test.c"
#undef main
int main(void){
 init();dt=1.f/24;
 for(int i=0;i<6;i++){
  int wins=0,count=0;
  for(int r=0;r<6;r++){
   startDeep();menu=0;g.briefed=1;g.hoard=g.solved=g.slain=(1<<i)-1;
   enterDeep(i,0);engage(i);int t=0;
   while(pit.fighting&&t++<24*65){
    Trial *a=&fight;float dx=a->bx-a->x,dy=a->by-a->y;
    float d=dist(dx,dy,0,0);
    down[LEFT]=d>61&&dx< -15;down[RIGHT]=d>61&&dx>15;
    down[UP]=d>61&&dy< -15;down[DOWN]=d>61&&dy>15;
    if(g.hp<=1&&g.potion)key[SKIP]=1;
    int k=t%(4+r)?-1:d<82?HIT:SHOOT;
    if(a->focus==3)k=ACT;
    frame(k);
   }
   if(!g.beastHP)wins++;
   count+=t;clearControls();
  }
  fprintf(stderr,"Floor %d rushing wins %d of 6, avg time %.1fs\n",i+1,wins,count/144.);
 }
}
