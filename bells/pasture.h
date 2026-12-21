// Stable order matches the generated strips and the saved names.
typedef struct {int id,left,right,food,facesRight;const char *kind,*name,*reaction;} Pasture;
static const Pasture pens[]={
 {73,206,337,APPLE,0,"Grey mare","Thistle","She nudges your elbow for another slice."},
 {78,263,367,GRAIN,1,"Robin",0,"A bright eye watches for fallen seed."},
 {79,437,487,GRAIN,1,"Crow",0,"The crow takes a grain and bows."},
 {67,1025,1093,APPLE,0,"Bay gelding","Bracken","The bay breathes softly into your palm."},
 {68,1490,1687,FISH,0,"Mill hound",0,"The hound licks salt from your fingers."},
 {69,304,351,FISH,1,"Stray cat",0,"A low purr stirs beneath the fur."},
 {80,152,225,GRAIN,1,"Dove",0,"The dove pecks at your boot."},
 {81,1032,1180,GRAIN,1,"Jay",0,"The jay carries a grain away."},
 {70,862,944,APPLE,0,"Ewe",0,"A soft bleat answers you."},
 {71,53,159,APPLE,1,"Pig",0,"A muddy snout noses your sleeve."},
 {75,195,265,GRAIN,0,"Speckled hen",0,"She scratches at the dirt for more."},
 {74,554,657,APPLE,0,"Milk cow",0,"A rough tongue brushes your hand."},
 {76,971,1016,GRAIN,1,"White hen",0,"She pecks up the last grain."},
 {77,1046,1100,GRAIN,0,"Brown hen",0,"A pleased cluck breaks the quiet."}
};
_Static_assert(countof(pens)==countof(life),"animal catalogue");
typedef struct {float x,beat,rest,eating;int dir;float stride,call;double hello;unsigned contact;} Animal;
static Animal herd[countof(life)];
#include "animal_audio.h"
static int petAt(int id){if(id>=67&&id<82)each(i,pens)if(pens[i].id==id)return i;return -1;}
static const char *petTitle(int i){
 return *g.petName[i]?g.petName[i]:pens[i].name?pens[i].name:pens[i].kind;
}
static int petFlip(int i){return (herd[i].dir>0)!=pens[i].facesRight;}
static int petFrame(int i){
 Animal a=herd[i];int n=life[i][3],rest=a.eating>0||a.rest>0;
 if(n==8)return rest?4+(int)(a.beat*3)%4:(int)(a.beat*6)%4;
 if(i==4||i==5)return rest?3:(int)(a.beat*7)%3;
 if(i>=8)return rest?(int)(a.beat*3)%4:(int)(a.beat*5)%2;
 return (int)(a.beat*(rest?2:6))%n;
}
static void settleAnimals(){
 each(i,pens){
  herd[i]=(Animal){life[i][1],.3f*i,0,0,(i%2)?1:-1};
  herd[i].call=5+14*rng(33*i+9);
  NPC *a=obj+pens[i].id;a->x=life[i][1];a->y=life[i][2];a->z=life[i][0];
 }
}
static int animalBlocks(float x,float y){
 each(i,herd)if(g.zone==life[i][0]){
  float w=life[i][4];
  if(sq((x-herd[i].x)/(.36f*w+7))+sq((y-life[i][2]+3)/(.115f*w+5))<1)return 1;
 }
 return 0;
}
static void walkAnimals(){
 each(i,herd)if(g.zone==life[i][0]){
  Animal *a=herd+i;Pasture p=pens[i];
  a->beat+=dt;
  if((a->call-=dt)<=0){
   a->call=5+5*rng(i+(int)a->beat);
   if(animalRange(i)>.14&&a->eating<=0)animalCall(i,DISTANT);
  }
  if(a->eating>0){a->eating-=dt;continue;}
  if(a->rest>0){a->rest-=dt;continue;}
  int y=life[i][2],r=life[i][4]*.36f;
  float nx=a->x+dt*a->dir*(i==4?36:i==5?24:i>=8?10:21);
  // Stop at a hand's reach, before touching a boot or a locked threshold.
  if(dist(nx,y,g.x,g.y)<r+32){a->rest=.55;continue;}
  Img m=masks[g.zone];
  int edge=roundf(nx)+a->dir*r;
  if(nx<p.left||nx>p.right||(m.p[y*m.w+edge]&255)==255){
   a->dir=-a->dir;a->rest=.8f+1.8f*rng(i+(int)a->beat);continue;
  }
  animalStep(i,fabsf(nx-a->x));
  a->x=nx;obj[p.id].x=roundf(nx);
 }
}
