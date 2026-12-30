#include "grab.h"
#include <assert.h>
static void still(int number){
 fade=notice=headtime=0;draw();grab(number);
}
static unsigned faceSample(int f,int mood,float t,int speaks){
 memset(pix,0,sizeof pix);
 perform(f,432,237,2,0,1.04f,cueActor(mood,t,speaks));
 unsigned hash=7;
 for(int y=151;y<370;y++)for(int x=339;x<531;x++)
  hash=hash*31+pix[y*W+x];
 return hash;
}
// Once the reaction has settled the hood and eyes hold their mark,
// even several seconds into a reading. Sample both sides of a blink.
static unsigned eyePrint(Pose p,int reverse){
 memset(pix,0,sizeof pix);
 perform(0,576,264,3,reverse,1,p);
 unsigned hash=17;
 for(int y=217;y<299;y++)for(int x=481;x<671;x++)hash=hash*31+pix[y*W+x];
 return hash;
}
static void checkJune(void){
 int seen=0;
 for(int m=0;m<FEELINGS;m++)seen|=1<<stanceFor(cueActor(m,1,1));
 assert(seen==(1<<STANCES)-1);
 for(int k=1;k<STANCES;k++)assert(memcmp(junePlate[0].p,junePlate[k].p,410*410*sizeof(U)));
 assert(lids[0][0].rx&&lids[0][1].rx);
 for(int mirror=0;mirror<2;mirror++)for(int talker=0;talker<2;talker++){
  Pose p=cueActor(LISTEN,1,talker);
  float start=firstBlink(0,p);
  p.time=start;unsigned open=eyePrint(p,mirror);
  p.time=start+.081f;assert(open!=eyePrint(p,mirror));
  p.time=start+.31f;assert(open==eyePrint(p,mirror));
  p.time=start+1.4f;assert(open==eyePrint(p,mirror));
 }
}
static void checkStories(void){
 Save orig=g;
 g.clue=1;
 for(int mode=0;mode<9;mode++){
  g.witness=mode==1;g.tracks=mode==2;g.page=mode==3?3:0;
  g.vigil=mode==4?2:0;g.toll=mode==5?1:mode==6||mode==8?3:0;
  g.judgment=mode==6?1:mode==8?2:0;g.byreKey=mode==7;
  talk(CHIEF);dialog=603;
  assert((!!strstr(lines(603).a,"cart"))==(mode==5||mode==6));
  next();int expected[]={607,604,606,605,604,605,605,605,607};
  assert(dialog==expected[mode]);next();assert(dialog==610);
  closeTalk();
 }
 g=orig;g.byreKey=g.witness=1;
 talk(MARA);choice=1;next();assert(!dialog&&g.byreKey==1);
 talk(MARA);next();assert(dialog==401);next();assert(!dialog&&g.byreKey==2&&g.witness);
 g=orig;
}
static void registerCast(int *seen, int costume, int face){
 Img painting=faces[face],walk=folk[costume];
 assert(face>0&&face<countof(faces)&&painting.p&&!seen[face]++);
 assert(walk.p&&walk.w==(costume<FIRST_WALKER?64:576)&&walk.h==256);
 for(int d=0;d<4;d++)for(int step=0;step<walk.w/64;step++){
  int body=0;
  for(int y=0;y<64;y++)for(int x=0;x<64;x++)body+=(walk.p[(d*64+y)*walk.w+step*64+x]>>24)>128;
  assert(body>=320);
 }
 for(int i=1;i<countof(faces);i++)if(seen[i]&&i!=face){
  Img other=faces[i];
  assert(other.w!=painting.w||other.h!=painting.h||memcmp(other.p,painting.p,4*painting.w*painting.h));
 }
}
int main(void){
 init();dt=1.f/24;play(1);g.watch=1;
 checkJune();checkStories();
 int seen[countof(faces)]={0};
 // A new wardrobe cannot accidentally give two people the same map
 // silhouette and colours, even if the two use different portrait IDs.
 each(i,folk)if(folk[i].p)for(int j=1;j<i;j++)if(folk[j].p){
  int different=0;
  for(int y=128;y<192;y++)
   if(memcmp(folk[i].p+y*folk[i].w,folk[j].p+y*folk[j].w,64*sizeof(U)))different=1;
  assert(different);
 }
 each(i,obj)if(human(i))registerCast(seen,obj[i].who,actorFace(i));
 each(i,stands){
  assert(stallOf(stands[i].id)==i);
  registerCast(seen,FIRST_VENDOR+i,likeness[FIRST_VENDOR+i]);
 }
 each(i,keepers){
  greet(37+i);assert(storeId==i);
  registerCast(seen,FIRST_SHOP+i,merchantFace());
 }
 greet(0);
 each(i,ward){
  registerCast(seen,FIRST_WALKER+i,likeness[FIRST_WALKER+i]);
  assert(villagers[i][0]<FEELINGS&&villagers[i][1]<FEELINGS);
  for(int j=0;j<i;j++)assert(strcmp(ward[i].name,ward[j].name));
 }
 int n=0;
 each(i,faces)if(faces[i].p){
  assert(i==0||seen[i]);n++;
  assert(anchor[i].x>0&&anchor[i].x<faces[i].w&&anchor[i].y>0&&anchor[i].y<faces[i].h);
  // A held reading breathes, an eyelid always opens again, and reverse
  // shots give listeners their own cue. Check both the data and pixels.
  // Helmeted figures have no moving eyes. Their neutral face must stay
  // registered, even if the collar below the sampling window rises.
  if(!lids[i][0].rx){
   Pose p=cueActor(LISTEN,1,0);assert(!blinkAt(i,p));
  }
  assert(faceSample(i,PLEA,.16f,1)!=faceSample(i,PLEA,.68f,1));
  for(int voice=0;voice<2;voice++){
   Pose p=cueActor(STEEL,0,voice);
   float start=firstBlink(i,p);
   for(int frame=0;frame<=10;frame++){
    p.time=start+frame*.025f;
    float cover=blinkAt(i,p);
    assert(cover>=0&&cover<=1);
    if(!lids[i][0].rx||frame==0||frame==10)assert(cover<.001f);
    else if(frame==3)assert(cover>.99f);
   }
  }
  for(int j=0;j<2;j++){
   Lid l=lids[i][j];if(!l.rx)continue;
   int x=anchor[i].x+(l.x-100)/2,y=anchor[i].y+(l.y-60)/2;
   assert(x>l.rx&&x+l.rx<faces[i].w&&y>l.ry&&y+l.ry<faces[i].h);
   assert((faces[i].p[y*faces[i].w+x]>>24)>190);
  }
 }
 assert(n==86);
 unsigned samples[FEELINGS];
 for(int j=0;j<FEELINGS;j++){
  samples[j]=faceSample(0,j,1,1);
  for(int k=0;k<j;k++)assert(samples[k]!=samples[j]);
 }
 assert(faceSample(0,LOSS,0,1)!=faceSample(0,LOSS,1,1));
 g.leave=1;g.jobs=15;
 each(i,stands){
  int id=stands[i].id;NPC a=obj[id];
  int end=i==2||i==5;
  zone(a.z,id==65?538:a.x,a.y+(end?-24:id==65?-54:38),end||id==65?2:0);
  assert(solid(stands[i].x,stands[i].y));
  still(2850+2*i);
  if(i>=3){tendOpen(id);assert(feedStand==i);}else talk(id);
  still(2851+2*i);menu=0;closeTalk();
 }
 zone(5,266,237,1);still(2862);courtTalk(FREE_TALK,104);still(2863);closeTalk();
 zone(8,259,347,0);still(2864);courtTalk(FREE_TALK,99);still(2865);closeTalk();
 zone(13,370,291,0);still(2866);courtTalk(FREE_TALK,97);still(2867);closeTalk();
 zone(0,310,309,2);greetWard(0);still(2868);closeTalk();
 zone(17,320,237,0);talk(40);still(2869);closeTalk();
 play(1);g.watch=1;
 zone(4,287,255,2);talk(90);since=.63;still(2550);
 next();since=1.1;still(2551);next();next();assert(!dialog);
 zone(0,310,309,2);talk(KING);dialog=102;since=.68f;still(2870);closeTalk();
 zone(4,287,255,2);talk(90);since=firstBlink(0,cueActor(DOUBT,0,0))+.08f;still(2871);
 choice=1;next();since=1.62f;still(2872);closeTalk();
 Save before=g;
 each(i,traces){
  recallTrace(i,6);now+=1.8;
  assert(recall==i&&directionFor(1,1)==thoughts[i]&&thoughts[i]<FEELINGS);
  int view=memoryView();assert(view>=-1&&view<(int)countof(mindscapes));
  if(i==0)still(2552);
  if(i==36)still(2553);
  if(i==32)still(2554);
  if(i==25)still(2555);
  if(i==47)still(2556);
  key[ACT]=1;finishThought();key[ACT]=0;assert(menu==6);
 }
 assert(!memcmp(&before,&g,sizeof g));menu=5;phase=MEMORY;
 readingId=46;still(2557);
 g.moth=1;readingId=0;visionStart=now;now+=1.28;still(2558);
 recallTrace(0,0);now+=1.1;still(2559);
 assert(directionFor(1,1)==PLEA);
 for(int law=1;law<=3;law++){
  g.soulLaw=law;recallTrace(47,0);assert(directionFor(1,1)==(law==2?FEAR:law==3?RELIEF:TENDER));
 }
 reflect(stoneThought[1],0);assert(recall==-1&&memoryView()==-1);
 g=before;menu=0;
 zone(2,306,287,2);talk(CHIEF);since=.8;still(2560);
 for(int i=0;i<3;i++)next();
 assert(dialog==603);since=.72;still(2561);closeTalk();
 for(int i=0;i<countof(ward);i++){
  zone(rounds[i].z,rounds[i].x,rounds[i].y,2);
  greetWard(i);since=.81;still(2600+i);
  key[ACT]=1;update();key[ACT]=0;assert(answering&&!since);
  since=1.2;draw();grab(2700+i);if(i==19)grab(2562);
  closeTalk();
 }
 puts("PASS 85 distinct NPCs, timed blinks and reactions, 42 residents and replies, 48 journal reactions, 11 poses, 3 ford decisions, recollection and speaker changes");
}
