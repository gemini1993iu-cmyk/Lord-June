#include "grab.h"
#include <assert.h>
static void step(int k){if(k>=0)key[k]=1;update();memset(key,0,sizeof key);}
int main(void){
 init();dt=1.f/24;step(ACT);assert(page==1);
 for(int i=1;i<countof(cuts);i++){assert(len(6,cuts[i].top)<W-64);assert(len(6,cuts[i].bottom)<W-64);}
 for(int i=0;i<30;i++)step(-1);
 step(HIT);draw();static U before[W*H];memcpy(before,pix,sizeof pix);
 for(int i=0;i<60;i++)step(-1);
 draw();assert(!memcmp(before,pix,sizeof pix));
 step(HIT);step(RIGHT);assert(page==2);step(LEFT);assert(page==1);
 step(TAB);assert(mode==GAME&&g.zone==4);
 titlepage();cutTo(1);
 for(int i=0;i<1700&&mode==TALE;i++)step(-1);
 assert(mode==GAME&&g.zone==4);
 fprintf(stderr,"PASS prologue, pause, page controls, skip and natural finish.\n");
}
