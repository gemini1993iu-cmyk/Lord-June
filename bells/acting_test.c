#include "grab.h"
#include <assert.h>
static void still(int number){
 fade=notice=headtime=0;draw();grab(number);
}
static unsigned faceSample(int mood,float t){
 memset(pix,0,sizeof pix);
 perform(0,430,-117,824,0,1.04f,cueActor(0,mood,t,1));
 unsigned hash=7;
 for(int y=142;y<370;y++)for(int x=382;x<572;x++)
  hash=hash*31+pix[y*W+x];
 return hash;
}
int main(void){
 init();dt=1.f/24;play(1);g.watch=1;
 int seen[countof(faces)]={0};
 each(i,ward){
  int n=ward[i].face;
  assert(n>0&&n<countof(faces)&&faces[n].p&&!seen[n]);seen[n]++;
  assert(villagers[i][0]<FEELINGS&&villagers[i][1]<FEELINGS);
 }
 each(i,landmarks){
  Features a=landmarks[i];
  if(a.x)assert(a.x<faces[i].w&&a.y<faces[i].h);
  if(a.r)assert(a.r<faces[i].w&&a.s<faces[i].h&&a.r>a.x);
  if(a.w)assert(a.m+a.w<faces[i].w&&a.n<faces[i].h);
 }
 unsigned samples[FEELINGS];
 for(int j=0;j<FEELINGS;j++){
  samples[j]=faceSample(j,1);
  for(int k=0;k<j;k++)assert(samples[k]!=samples[j]);
 }
 assert(faceSample(LISTEN,3.34f)!=faceSample(LISTEN,3.75f));
 zone(4,287,255,2);talk(90);since=.63;still(2550);
 next();since=1.1;still(2551);next();next();assert(!dialog);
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
  since=1.2;draw();if(i==19)grab(2562);
  closeTalk();
 }
 puts("PASS 42 distinct residents and replies, 48 journal reactions, 11 expressions, 3 ford decisions, recollection and speaker changes");
}
