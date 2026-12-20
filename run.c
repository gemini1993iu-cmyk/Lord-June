#include "main.c"
#include <assert.h>
FILE *aud;
static int record,frames;
void info(char*s){
 fprintf(stderr,"%5.1f  %s  mode%d pg%d dlg%d choice%d near%d map%d (%d,%d) hp%d cut%d foes%d\n",now,s,mode,page,dialog,choice,nearby,g.zone,(int)g.x,(int)g.y,g.hp,g.cut,g.fallen);
}
void tick(){
 dt=1.f/30;update();memset(key,0,sizeof key);
 if(record){
 draw();short s[800];audio(s,800);
 fwrite(s,2,800,aud);fwrite(pix,4,W*H,stdout);
 }frames++;
}
void waitfor(float t){for(int i=0;i<round(t*30);i++)tick();}
void press(int i,float sec){key[i]=down[i]=1;tick();down[i]=0;waitfor(sec);}
void answer(float sec){press(ACT,sec);info("talk");}
void go(int dir,int n,int run,int attack){
 down[DASH]=run;down[dir]=1;down[HIT]=attack;
 for(int j=0;j<n;j++)tick();
 down[DASH]=down[dir]=down[HIT]=0;info("walk");
}
void until(int d,int val,int run,int attack){
 down[DASH]=run;down[d]=1;down[HIT]=attack;
 for(int i=0;i<150;i++){
 if((d==RIGHT&&g.x>=val)||(d==LEFT&&g.x<=val)||(d==UP&&g.y<=val)||(d==DOWN&&g.y>=val))break;
 tick();}
 down[DASH]=down[d]=down[HIT]=0;info("target");
}
int main(int argc,char**argv){
 init();record=argc>1;
 if(record)aud=fopen("movie.pcm","wb");
 waitfor(2.5);for(int i=1;i<=5;i++){answer(6.6);assert(page==i);}
 answer(6);assert(dialog==90);answer(2.65);answer(.48);until(UP,161,0,0);waitfor(.67);assert(nearby==KING);
 answer(3.5);answer(4.35);answer(1.75);press(DOWN,1.08);press(UP,1.13);answer(3.72);assert(g.maxhp==4);
 answer(3.4);answer(.52);until(DOWN,395,1,0);answer(.65);assert(g.zone==1);
 until(RIGHT,269,1,0);until(DOWN,221,0,0);until(RIGHT,435,1,0);waitfor(.72);press(HIT,.28);assert(g.cut);until(RIGHT,650,0,0);
 until(RIGHT,693,0,1);go(RIGHT,0,0,0);down[HIT]=1;waitfor(.76);down[HIT]=0;
 until(RIGHT,879,1,1);down[HIT]=1;waitfor(.54);down[HIT]=0;
 until(RIGHT,1058,1,0);go(RIGHT,17,1,0);assert(g.zone==2);
 until(RIGHT,289,0,0);waitfor(.45);until(RIGHT,411,0,0);until(UP,255,0,0);waitfor(.6);
 assert(nearby==CHIEF);answer(4.15);answer(4.15);answer(4.2);answer(1.35);press(DOWN,1.2);assert(dialog==603);
 if(record){fclose(aud);fprintf(stderr,"frames: %d\n",frames);return 0;}
 answer(0);assert(dialog==608);answer(0);answer(0);answer(0);assert(mode==ENDING&&g.outcome==2);waitfor(4.2);answer(0);
 assert(g.zone==2);play(1);startup=0;talk(KING);next();next();choice=2;next();assert(g.potion==1&&g.mission==3);
 next();next();zone(1,50,210,1);until(RIGHT,258,1,0);until(UP,151,0,0);assert(nearby==HERB);answer(0);answer(0);assert(g.herb);
 until(RIGHT,308,0,0);assert(nearby==SHRINE);answer(0);answer(0);answer(0);assert(g.shrine);
 until(LEFT,261,0,0);until(DOWN,223,0,0);until(RIGHT,442,1,0);press(HIT,.4);until(RIGHT,740,1,1);until(DOWN,300,0,1);until(RIGHT,813,0,1);assert(nearby==LOST);answer(0);answer(0);answer(0);
 assert(g.bell==1);zone(2,45,300,1);until(RIGHT,220,0,0);assert(nearby==MARA);answer(0);answer(0);answer(0);answer(0);
 assert(g.witness&&g.bell==2);until(RIGHT,250,0,0);until(DOWN,385,0,0);assert(nearby==TRACE);answer(0);answer(0);assert(g.tracks);
 until(UP,300,1,0);until(RIGHT,610,1,0);until(UP,285,0,0);assert(nearby==ELSA);answer(0);answer(0);answer(0);assert(g.thanks&&g.potion==3);
 talk(CHIEF);next();next();next();choice=2;next();next();assert(!dialog&&mode==GAME);
 talk(CHIEF);next();next();next();next();assert(dialog==604);next();next();next();assert(mode==ENDING&&g.outcome==3);
 play(1);startup=0;talk(KING);next();next();choice=1;next();next();next();next();assert(g.mission==2);
 zone(1,683,216,1);g.hp=1;waitfor(3.1);assert(g.hp>0&&g.x<500);
 talk(CHIEF);next();next();next();next();assert(dialog==607);next();next();next();assert(g.outcome==1&&mode==ENDING);
 info("PASS");return 0;
}
