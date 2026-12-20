#include "grab.h"
#include <assert.h>
FILE *aud;
static int record,frames,highlight;
void info(const char *s){fprintf(stderr,"%5.1f %s m%d d%d c%d n%d z%d (%d,%d) hp%d t%d d%d\n",now,s,mode,dialog,choice,nearest(),g.zone,(int)g.x,(int)g.y,g.hp,g.toll,duel);}
void tick(){
 dt=1.f/24;update();memset(key,0,sizeof key);
 if(record){
 short s[2000];audio(s,1000);
 float duration[][2]={{0,6.1},{8.3,14.8},{16,25.2},{28.1,32.5},{37.6,39.9},{42.2,45.4},{48,62.6},{68,72.7},{79,85.3},{89,93.7},{96,102.5},{107.3,112.9},{114.4,120.45},{125.8,129.7},{137.5,144.8},{152.61,156.79}};
 float f=0;each(t,duration){float l=duration[t][0],r=duration[t][1];if(now>=l&&now<=r){f=lo(1,lo(now-l,r-now)*5);break;}}
 if(f<=0)return;
 draw();if(f<1){box(0,0,W,H,INK,255*(1-f));for(int j=0;j<2000;j++)s[j]*=f;}
 
 fwrite(s,2,2000,aud);fwrite(pix,4,W*H,stdout);}
 frames++;
}
void waitfor(float t){for(int i=0;i<round(t*24);i++)tick();}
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
 down[DASH]=down[d]=0;waitfor(.64);info("door");}
void ss(int n){if(!highlight)return;draw();grab(n);}

void use(float t){answer(t);}
void reach(int x){
 until(DOWN,343,1);
 if(g.x<x)until(RIGHT,x,1);else until(LEFT,x,1);
 until(UP,204,1);waitfor(.2);use(.75);}
void startGame(){
 play(1);waitfor(3.62);ss(200);assert(dialog==90);press(DOWN,.49);answer(1.93);assert(dialog==91);answer(2.17);answer(.34);ss(201);
 door(DOWN,0);assert(g.zone==5);
}
void story(){
 startGame();until(DOWN,332,0);until(RIGHT,556,0);until(UP,222,0);waitfor(.65);ss(202);
 until(UP,198,0);use(.85);assert(g.zone==0);
 until(UP,222,1);waitfor(.75);use(3.55);assert(dialog==KING);ss(203);
 use(2.95);use(1.55);ss(204);press(DOWN,.52);use(2.38);assert(dialog==104);use(1.64);use(1.93);use(.24);
 assert(g.guard==0&&g.mission==1);until(DOWN,419,1);waitfor(.27);
 use(1.87);assert(dialog==GUARD);use(2.2);use(.56);press(HIT,.165);ss(205);waitfor(.56);assert(practiced==1);
 press(HIT,1.71);assert(dialog==202);use(1.91);use(.34);assert(g.guard==2);door(DOWN,1);assert(g.zone==5);
 reach(782);assert(g.zone==7);until(UP,253,1);use(2.2);assert(dialog==18);use(3.61);assert(dialog==819);ss(206);
 press(UP,.52);press(LEFT,.54);press(RIGHT,.51);press(DOWN,2.55);assert(dialog==820);use(.53);assert(g.song==2);
 door(DOWN,1);reach(1002);assert(g.zone==8);until(RIGHT,378,1);until(UP,293,1);use(2.11);assert(dialog==19);use(.51);assert(g.loaf);door(DOWN,1);
 until(DOWN,333,1);until(LEFT,562,1);door(DOWN,1);assert(g.zone==10);
 until(RIGHT,650,1);waitfor(.62);ss(207);use(1.57);assert(dialog==24);press(DOWN,.43);use(2.3);use(.35);
 until(RIGHT,1148,1);waitfor(.49);ss(208);door(RIGHT,1);assert(g.zone==11);
 until(RIGHT,340,1);waitfor(.3);use(2.2);assert(dialog==22);use(1.8);ss(209);press(DOWN,.4);use(1.97);use(1.6);use(.25);assert(g.pass==1&&g.loaf==2);
 until(RIGHT,677,1);use(2.28);assert(dialog==23);use(1.7);use(.37);assert(g.pass==3);door(RIGHT,0);assert(g.zone==1);
 until(RIGHT,468,1);waitfor(.73);ss(210);
 until(RIGHT,797,1);waitfor(.28);use(2.17);assert(dialog==CART);use(1.51);use(.4);assert(g.bell==1);
 until(RIGHT,923,0);assert(dialog==TOLL);waitfor(1.94);use(1.84);ss(211);use(1.71);use(1.5);use(1.5);use(.28);assert(g.toll==1);
 door(RIGHT,1);assert(g.zone==2);until(RIGHT,582,1);until(UP,340,0);waitfor(.69);ss(212);use(2.57);assert(dialog==CHIEF);ss(213);
 use(2);use(2.4);use(1);press(DOWN,.32);press(DOWN,.62);assert(dialog==603);
}
void quests(){
 startGame();reach(342);assert(g.zone==6);until(UP,268,1);use(.31);assert(dialog==17);use(.3);assert(g.page==1);
 door(DOWN,1);reach(1002);assert(g.zone==8);until(LEFT,163,1);until(UP,286,1);use(.4);assert(dialog==28);use(.3);assert(g.page==2);
 door(DOWN,1);reach(342);assert(g.zone==6);until(UP,268,1);use(.33);use(.33);assert(g.page==3);door(DOWN,1);
 reach(1222);assert(g.zone==9);until(UP,295,1);use(.3);assert(dialog==20);use(.33);assert(g.pin==1);door(DOWN,1);
 until(DOWN,345,1);until(LEFT,565,1);door(DOWN,1);assert(g.zone==10);until(RIGHT,1156,1);use(.32);assert(dialog==21);use(.32);assert(g.pin==2&&g.potion==1);
 door(RIGHT,1);assert(g.zone==11);go(RIGHT,130,1);assert(g.zone==11&&g.pass==0);door(LEFT,1);assert(g.zone==10);door(LEFT,1);assert(g.zone==5);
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
 zone(0,355,522,2);waitfor(.8);go(DOWN,35,1);assert(g.zone==5);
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

int main(int argc,char**argv){init();record=argc>1;highlight=!record;
 if(record)aud=fopen("game.pcm","wb");
 story();
 if(record){use(1.31);use(.56);until(RIGHT,860,1);use(2.6);use(1.64);use(2.83);use(.66);waitfor(.66);fclose(aud);return 0;}
 path2();quests();paths();
 zone(1,903,303,3);g.toll=0;talk(TOLL);next();choice=2;next();until(RIGHT,925,0);waitfor(1.09);press(HIT,.22);waitfor(.46);press(HIT,.66);press(HIT,.87);assert(dialog==706);next();assert(g.toll==3);info("Duel passed");return 0;}
