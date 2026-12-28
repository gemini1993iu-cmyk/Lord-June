#include "grab.h"
#include <assert.h>
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void go(int z,int x,int y){zone(z,x,y,2);fade=headtime=notice=0;frame(-1);}
static void shot(int n){draw();grab(n);}
static void listen(int y,int river){
 go(10,485,y);
 memset(voices,0,sizeof voices);volume[0]=volume[2]=0;
 short pcm[800];int peak=0,jump=0,previous=0;
 for(int j=0;j<260;j++){
  frame(-1);audio(pcm,400);
  for(int k=0;k<800;k+=2){
   if(j>95){peak=hi(peak,abs(pcm[k]));jump=hi(jump,abs(pcm[k]-previous));}
   previous=pcm[k];
  }
 }
 fprintf(stderr,"Aster y=%d peak=%d jump=%d water=%.2f\n",y,peak,jump,voices[4].v);
 assert((voices[4].v>.4)==river&&peak<30000&&jump<11000);
 volume[0]=volume[2]=4;
}
int main(){
 init();dt=1.f/60;play(1);g.watch=1;g.guard=2;g.mission=2;g.toll=1;
 go(8,341,308);assert(solid(517,303)&&solid(133,219));shot(840);
 go(6,379,313);assert(solid(515,300)&&solid(555,290));shot(841);
 go(18,369,331);shot(842);
 go(13,247,249);shot(843);
 go(10,714,221);assert(nearest()==83);frame(ACT);assert(menu==4&&tending<0);
 int gold=g.copper;
 for(int k=0;k<3;k++){draw();assert(answerCount==4);pointControl(answers[k].x+44,answers[k].y+13,1);frame(-1);assert(g.feed[k]==1&&owns(APPLE+k));}
 assert(g.copper==gold-3);shot(844);draw();pointControl(answers[3].x+44,answers[3].y+13,1);frame(-1);assert(!menu);
 go(13,221,264);frame(ACT);assert(menu==4&&tending==0&&!strcmp(petTitle(0),"Thistle"));shot(845);
 frame(ACT);assert(!g.feed[0]&&g.meals[0]==1&&!menu);
 go(10,330,426);frame(ACT);assert(menu==4&&tending==5&&!g.petName[5][0]);
 frame(DOWN);frame(ACT);assert(naming);char *name="Pipz";
 while(*name)petType(*name++);frame(ERASE);frame(ACT);
 assert(!strcmp(petTitle(5),"Pip"));shot(846);frame(UP);frame(ACT);
 assert(!menu&&g.meals[5]==1&&g.feed[1]==0);
 assert(storeRecord(3,&g));Save record={0};
 assert(readRecord(3,&record)==1&&!strcmp(record.petName[5],"Pip")&&record.meals[5]==1&&record.feed[2]==1);
 assert(decodeRecord(&record,offsetof(Save,feed))&&!record.petName[5][0]&&!record.feed[2]);
 record.version=2110;assert(decodeRecord(&record,offsetof(Save,finds)));
 record.version=4100;assert(decodeRecord(&record,offsetof(Save,glyphs)));
 for(int version=5000;version<=5120;version+=120){
  record.version=version;
  assert(!decodeRecord(&record,543)&&!decodeRecord(&record,545));
  assert(decodeRecord(&record,544)&&!strcmp(record.petName[5],""));
 }
 record.version=5200;
 assert(!decodeRecord(&record,551)&&decodeRecord(&record,552));
 record.version=5400;assert(!decodeRecord(&record,579)&&decodeRecord(&record,580));record.version=5500;assert(!decodeRecord(&record,599)&&decodeRecord(&record,600));record.version=5600;assert(!decodeRecord(&record,603)&&decodeRecord(&record,604));record.version=5700;
 assert(!decodeRecord(&record,sizeof record-1)&&decodeRecord(&record,sizeof record));
 go(10,1015,324);shot(847);go(2,592,331);shot(848);
 go(10,483,793);shot(849);
 each(i,herd){
  settleAnimals();go(life[i][0],30,510);float start=herd[i].x,far=0;
  for(int f=0;f<840;f++){
   walkAnimals();float x=herd[i].x;int y=life[i][2];
   assert(animalBlocks(x,y));
   assert((masks[g.zone].p[y*maps[g.zone].w+(int)x]&255)!=255);
   assert(abs(obj[pens[i].id].x-(int)x)<=1);
   far=hi(far,fabsf(x-start));
  }
  if(far<=10)fprintf(stderr,"stuck %d\n",i);
  assert(far>10);
  int k=pens[i].food-APPLE;g.feed[k]=1;
  tendOpen(pens[i].id);assert(i==tending);frame(ACT);assert(!menu&&!g.feed[k]);
 }
 listen(316,0);listen(813,1);
 rect(0,0,W,H,0x6b5c4a);occlusion=(Img){0};camx=camy=0;
 int arms[]={0,SCIMITAR,AXE,GREAT};
 each(k,arms){g.fit[HAND]=arms[k];for(int j=0;j<10;j++)body(0,66+110*j,140+k*155,3,j,0);}
 grab(850);
 fprintf(stderr,"PASS Feed, purchases, naming, saves, moving contacts, supports and river.\n");
}
