#include "grab.h"
#include <assert.h>
FILE *aud;
static int record,frames,highlight;
void info(const char *s){fprintf(stderr,"%5.1f %s m%d d%d c%d n%d z%d (%d,%d) hp%d t%d d%d\n",now,s,mode,dialog,choice,nearest(),g.zone,(int)g.x,(int)g.y,g.hp,g.toll,duel);}
void tick(){
 dt=1.f/30;update();memset(key,0,sizeof key);
 if(record){
 draw();short s[800];audio(s,800);
 fwrite(s,2,800,aud);fwrite(pix,4,W*H,stdout);}
 frames++;
}
void waitfor(float t){for(int i=0;i<round(t*30);i++)tick();}
void press(int i,float sec){key[i]=down[i]=1;tick();down[i]=0;waitfor(sec);}
void answer(float sec){press(ACT,sec);info("talk");}
void go(int dir,int n,int run){
 down[DASH]=run;down[dir]=1;
 for(int j=0;j<n;j++)tick();
 down[DASH]=down[dir]=0;info("walk");
}
void until(int d,int val,int run){
 down[DASH]=run;down[d]=1;
 for(int i=0;i<270;i++){
 if((d==RIGHT&&g.x>=val)||(d==LEFT&&g.x<=val)||(d==UP&&g.y<=val)||(d==DOWN&&g.y>=val)||dialog)break;
 tick();}
 down[DASH]=down[d]=0;info("target");
}
void door(int d,int run){
 int z=g.zone;down[DASH]=run;down[d]=1;
 for(int i=0;i<245&&z==g.zone&&!dialog;i++)tick();
 down[DASH]=down[d]=0;waitfor(1.25);info("door");}
void ss(int n){if(!highlight)return;draw();grab(n);}
void path1(){
 answer(4.32);assert(dialog==90);ss(33);answer(2.17);answer(1.4);ss(34);until(UP,220,0);waitfor(.48);
 answer(5.2);assert(dialog==KING);answer(5.35);answer(2.5);ss(35);press(DOWN,1.48);answer(4.67);assert(dialog==104);answer(3.6);answer(4.52);answer(.75);
 assert(g.oath==2&&g.mission==1);
 until(DOWN,419,0);waitfor(.56);answer(4.38);assert(dialog==GUARD);answer(4.61);answer(1.48);
 assert(g.guard==1);press(HIT,.221);ss(36);waitfor(.74);assert(practiced==1);
 press(HIT,.682);assert(dialog==202);waitfor(4.58);answer(4.4);answer(1.02);assert(g.guard==2);
 door(DOWN,0);assert(g.zone==1);until(RIGHT,468,1);until(UP,301,0);waitfor(1.27);ss(37);
 until(UP,282,0);answer(2.2);assert(dialog==SHRINE);press(DOWN,.54);answer(3.3);assert(dialog==302);answer(.35);
 until(DOWN,304,0);until(RIGHT,797,1);waitfor(.38);answer(4.35);assert(dialog==CART);answer(3.1);answer(.66);assert(g.bell==1);
 until(RIGHT,923,0);assert(dialog==TOLL);waitfor(4);answer(2.1);press(DOWN,.55);press(DOWN,.93);ss(38);answer(.58);assert(duel);
 until(RIGHT,925,0);waitfor(1.09);info("duel");press(HIT,.22);ss(39);waitfor(.46);press(HIT,.66);press(HIT,.87);
 info("end");assert(dialog==706);waitfor(2.74);answer(.8);
 door(RIGHT,1);assert(g.zone==2);until(RIGHT,312,1);waitfor(.44);until(RIGHT,582,0);until(UP,340,0);waitfor(1.2);ss(40);answer(4.6);assert(dialog==CHIEF);ss(41);
 answer(5.5);answer(5.61);answer(1.4);press(DOWN,.9);press(DOWN,1.2);assert(dialog==603);
}
void path2(){
 answer(.42);answer(.44);assert(g.news);until(RIGHT,860,1);answer(.4);assert(dialog==MARA);answer(.3);answer(.3);answer(.3);assert(g.witness&&g.bell==2);
 until(RIGHT,953,0);until(UP,298,0);answer(.32);assert(dialog==TRACE);answer(.4);assert(g.tracks);
 until(DOWN,348,0);until(LEFT,582,1);answer(.43);answer(.35);assert(dialog==603);answer(.41);assert(dialog==604);answer(.36);answer(.35);answer(.6);assert(g.mission==3);
 door(RIGHT,1);assert(g.zone==3);until(UP,309,1);waitfor(.88);ss(42);until(UP,267,0);answer(.45);assert(dialog==CAVE);
 press(DOWN,.32);answer(.27);assert(mode==GAME&&!dialog);
 door(DOWN,1);assert(g.zone==2);door(RIGHT,0);assert(g.zone==3);
 until(UP,266,1);answer(.5);answer(4);assert(mode==ENDING);ss(43);press(ESC,.31);assert(mode==GAME);
}
void paths(){
 play(1);dialog=0;talk(KING);next();next();next();next();next();assert(g.maxhp==4&&g.mission==1);
 zone(0,355,522,2);waitfor(.8);go(DOWN,35,1);assert(!g.zone);
 g.guard=2;zone(1,469,267,0);talk(SHRINE);next();next();assert(g.shrine&&g.maxhp==5);
 zone(1,900,334,3);talk(TOLL);next();next();next();next();next();assert(g.toll==1&&g.clue);
 zone(2,568,343,0);talk(CHIEF);next();next();next();next();assert(dialog==605);next();next();next();assert(g.mission==3);
 play(1);talk(KING);next();next();choice=2;next();next();next();assert(g.potion==2);g.guard=2;
 zone(1,898,303,3);talk(TOLL);next();choice=1;next();next();assert(g.potion==1&&g.toll==2);
 g.toll=0;talk(TOLL);next();choice=2;next();g.hp=1;waitfor(6);assert(g.hp==g.maxhp&&g.x==467&&dialog==707);next();
 g.hp=1;press(SKIP,.5);assert(g.hp==3&&g.potion==0);
 zone(2,181,347,0);waitfor(.8);answer(.4);assert(dialog==ELSA);next();next();assert(g.thanks&&g.potion==1);
 zone(2,566,344,0);waitfor(.8);talk(CHIEF);next();next();next();choice=1;next();assert(dialog==608);next();next();next();assert(g.mission==3&&g.outcome==2);
 for(int i=0;i<6;i++){
 zone(2,1134,277+24*i,3);waitfor(.8);door(RIGHT,1);assert(g.zone==3);
 until(UP,246,1);assert(nearest()==CAVE);
 door(DOWN,1);assert(g.zone==2);}
 info("PASS");
}
int main(int argc,char**argv){
 init();int intro=argc>1&&!strcmp(argv[1],"intro");record=intro||(argc>1&&!strcmp(argv[1],"game"));highlight=!record;
 if(record)aud=fopen(intro?"intro.pcm":"game.pcm","wb");
 if(intro||!record){
 waitfor(3.27);ss(30);
 for(int i=1;i<=12;i++){answer(i==1?8.85:i==6?9.35:i==10?8.9:8.31);assert(page==i);if(i==6)ss(31);if(i==2)ss(32);}
 }else{age=3;page=12;}
 if(!intro)path1();
 if(record&&!intro){
 answer(4.2);answer(1.08);assert(g.news);until(RIGHT,860,1);waitfor(.64);answer(3.48);assert(dialog==MARA);answer(4.25);answer(5.38);answer(.74);assert(g.witness&&g.bell==2);
 until(RIGHT,953,0);until(UP,298,0);answer(5.02);assert(dialog==TRACE);answer(.72);assert(g.tracks);
 until(DOWN,348,0);until(LEFT,582,1);waitfor(.54);answer(4.38);answer(2.55);assert(dialog==603);answer(5.28);assert(dialog==604);answer(5.52);answer(3.43);answer(.91);assert(g.mission==3);
 door(RIGHT,1);assert(g.zone==3);until(UP,353,1);until(UP,302,0);waitfor(3.41);}
 if(record){fclose(aud);fprintf(stderr,"frames %d  %f\n",frames,frames/30.0);return 0;}
 path2();paths();return 0;}

