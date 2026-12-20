#include "grab.h"
#include <assert.h>
int main(){init();dt=.04;play(1);g.watch=1;
for(int i=37;i<=51;i++){
 NPC a=obj[i];zone(a.z,a.x,a.y+45,0);fade=0;
 if(i<=46){assert(!solid(g.x,g.y));assert(nearest()==i);}
 dialog=0;draw();if(i==37||i==43)grab(600+i);
 talk(i);draw();if(i==37)grab(600);if(i==50)grab(601);
 if(i<=46){g.hp=1;g.gold=40;g.gear=0;g.potion=0;key[ACT]=1;update();key[ACT]=0;assert(g.gold==40-cost[(i-37)%5]);}
}
zone(6,320,300,0);fade=0;talk(31);draw();grab(602);talk(ROAD);draw();grab(603);
mode=TALE;page=1;age=2;draw();grab(604);
}
