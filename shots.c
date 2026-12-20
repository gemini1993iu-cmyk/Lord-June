#include "main.c"
static void capture(int id){char n[80];sprintf(n,"shot%02d.raw",id);draw();FILE*f=fopen(n,"wb");fwrite(pix,4,W*H,f);fclose(f);}
int main(){init();age=3;now=11;
 for(page=0;page<6;page++)capture(page);
 play(1);capture(6);zoneTime=3;capture(7);age=5;startup=0;capture(8);
 g.y=158;nearby=nearest();capture(9);dialog=101;capture(10);dialog=102;capture(11);
 g.mission=1;dialog=0;zone(1,395,228,1);zoneTime=3;capture(12);
 g.x=734;hitTime=.22;attackFace=1;capture(13);hitTime=0;g.x=811;g.y=299;capture(14);
 zone(2,355,309,1);zoneTime=3;capture(15);g.x=415;g.y=252;nearby=nearest();capture(16);
 dialog=2;capture(17);g.witness=1;dialog=603;capture(18);dialog=0;
 menu=1;capture(19);g.outcome=3;end();age=5;capture(20);return 0;}
