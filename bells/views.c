#include "grab.h"
void snap(int i){draw();grab(i);}
int main(){init();now=3;age=3;
 for(page=0;page<13;page++)snap(page);
 play(1);fade=0;clockgame=1.9;snap(13);
 dialog=0;snap(14);g.y=218;snap(15);talk(102);snap(16);dialog=0;g.mission=1;g.guard=1;g.y=389;blade=.179;flash=.2;fx=350;fy=386;snap(17);
 g.guard=2;zone(1,464,296,0);fade=headtime=0;snap(18);g.x=900;g.face=3;talk(701);snap(19);g.x=960;dialog=0;duel=2;botx=1007;boty=302;botdir=1;warning=.59;snap(20);
 zone(2,567,350,0);fade=headtime=0;snap(21);talk(601);snap(22);talk(603);snap(23);dialog=0;g.x=864;snap(24);
 zone(3,399,302,0);fade=headtime=0;snap(25);menu=1;snap(26);
 mode=ENDING;snap(27);
}
