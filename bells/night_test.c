#include "grab.h"
#include <assert.h>

static FILE *music;
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 short samples[2000];audio(samples,1000);
 if(music){
  draw();fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,music);
 }
}
static void hold(int n){while(n--)frame(-1);}
static void shot(int n){if(!music){draw();grab(n);}}
static void go(int z,int x,int y,int face){
 zone(z,x,y,face);headtime=notice=fade=0;dialog=menu=walking=0;
 assert(!solid(x,y));frame(-1);
}
static int activeClip(int first,int last){
 for(int j=5;j<countof(voices);j++)
  if(voices[j].id>=first&&voices[j].id<=last&&voices[j].v>0)return 1;
 return 0;
}
static void animalsTest(){
 each(i,herd){
  settleAnimals();g.zone=life[i][0];g.x=herd[i].x;g.y=life[i][2]+51;
  int food=pens[i].food-APPLE;
  memset(voices,0,sizeof voices);
  animalStep(i,1);assert(activeClip(75,98)||activeClip(121,124));
  memset(voices,0,sizeof voices);
  tendOpen(pens[i].id);choice=2;frame(ACT);
  assert(!menu&&activeClip(100+i,100+i));
  g.feed[food]=1;memset(voices,0,sizeof voices);
  tendOpen(pens[i].id);frame(ACT);assert(!menu&&activeClip(114,117)&&herd[i].eating==3);
  unsigned count=herd[i].contact;
  walkAnimals();assert(herd[i].contact==count);
  memset(voices,0,sizeof voices);g.x+=400;
  animalCall(i,GREET);assert(!activeClip(100,125));
 }
}
static unsigned model(int d,int index){
 memset(pix,0,sizeof pix);body(0,140,162,d,index,0);
 unsigned h=5381;
 for(int i=0;i<W*253;i++)h=(h*33)^pix[i];
 return h;
}
static void gearTest(){
 unsigned a[8]={0};
 for(int j=0;j<8;j++){
  g.fit[COAT]=(int[]){0,HIDE,MAIL,PLATE}[j%4];g.gear=j>=4?8:0;
  a[j]=model(2,0);
  for(int k=0;k<j;k++)assert(a[j]!=a[k]);
 }
 g.gear=g.fit[COAT]=0;
 for(int d=0;d<4;d++){
  g.fit[BOW]=0;unsigned bare=model(d,1);
  g.fit[BOW]=SHORTBOW;if(model(d,1)==bare)fprintf(stderr,"Shortbow hidden in direction %d\n",d);assert(model(d,1)!=bare);g.fit[BOW]=LONGBOW;assert(model(d,1)!=bare);g.fit[BOW]=0;
  for(int f=0;f<16;f++){
   g.fit[HAND]=AXE;unsigned axe=model(d,f);
   g.fit[HAND]=GREAT;
   if(axe==model(d,f))fprintf(stderr,"same weapon d=%d f=%d\n",d,f);
   assert(axe!=model(d,f));
  }
 }
}
static void tour(){
 g.owned=0x1ffffe;g.stowed=14;g.gear=0;g.mission=g.guard=2;g.watch=g.toll=1;
 g.feed[0]=g.feed[1]=3;
 go(13,516,277,2);hold(34);shot(880);
 equipItem(HIDE);equipItem(AXE);hold(35);shot(881);
 equipItem(MAIL);equipItem(KITE);equipItem(SCIMITAR);hold(35);shot(882);
 equipItem(PLATE);equipItem(LONGBOW);equipItem(GREAT);equipItem(MANTLE);
 hold(33);shot(883);
 frame(PACK);hold(47);shot(884);frame(ESC);hold(10);
 down[LEFT]=1;hold(51);down[LEFT]=0;hold(18);
 frame(TAB);hold(14);showPanel(P_SETTINGS,5);hold(49);shot(885);frame(ESC);frame(ESC);
 settleAnimals();go(13,221,259,0);hold(22);tendOpen(73);frame(DOWN);frame(DOWN);hold(12);frame(ACT);
 hold(57);tendOpen(73);hold(10);frame(ACT);shot(886);hold(72);
 settleAnimals();go(10,334,415,2);hold(20);tendOpen(69);frame(DOWN);frame(DOWN);hold(23);shot(887);frame(ACT);
 hold(85);tendOpen(69);hold(13);frame(ACT);hold(60);
 go(10,1194,331,0);hold(43);shot(888);
 go(10,567,373,2);hold(34);shot(889);
 go(10,206,363,2);hold(16);shot(890);talk(34);hold(51);shot(891);
 go(1,794,298,0);hold(43);shot(892);
 go(2,341,302,0);hold(55);shot(893);
 go(6,509,384,0);talk(33);hold(74);shot(894);
 go(5,276,161,0);openRelic(1);hold(98);shot(895);
 go(8,372,283,0);talk(19);hold(85);shot(896);
 go(0,156,456,0);openRelic(DEATH_ROLL);hold(71);shot(897);
}
int main(int argc,char**argv){
 init();dt=1.f/24;play(1);
 if(argc==1){animalsTest();gearTest();play(1);}
 else {music=fopen("night.pcm","wb");assert(music);}
 tour();
 if(music)fclose(music);
 fprintf(stderr,"PASS Build 3 tour. 14 animal profiles, eight suits, four facings and all attack frames checked in test mode.\n");
}
