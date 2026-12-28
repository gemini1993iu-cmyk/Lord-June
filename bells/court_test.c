#include "grab.h"
#include <assert.h>
static void keyframe(int code){
 if(code>=0)key[code]=1;
 update();memset(key,0,sizeof key);draw();
}
static void clickRow(int i){
 assert(answerCount>i);
 AnswerRect a=answers[i];
 pointControl(a.x+12,a.y+13,0);assert(!key[ACT]&&choice==i);
 pointControl(a.x+12,a.y+13,1);assert(key[ACT]);keyframe(-1);
}
static void layout(){
 int end=0;
 for(int i=0;i<answerCount;i++){
  AnswerRect a=answers[i];
  assert(a.x>=0&&a.x+a.w<=W&&a.y>=end&&a.y+a.h<=H);
  end=a.y+a.h;
 }
 assert(end<480);
}
int main(){
 init();dt=1.f/24;play(1);g.watch=1;
 g.leave=1;Save clean=g;
 // Every threshold. Refusals are reversible and must not move June.
 each(i,doors){
  Passage p=doors[i];int rank=needSeal(p.to);if(!rank)continue;
  g=clean;g.jobs=rank-1;zone(p.from,p.x,p.y,0);fade=0;
  keyframe(ACT);assert(dialog==CHECK_SEAL&&g.zone==p.from&&g.jobs==rank-1);
  keyframe(ESC);assert(!dialog&&!g.mission);
  g.jobs=rank;keyframe(ACT);
  assert(!dialog&&g.zone==p.to&&!solid(g.x,g.y));
 }
 g=clean;g.zone=0;g.x=352;g.y=509;g.version=5500;
 assert(decodeRecord(&g,600));play(0);assert(g.zone==10&&!g.jobs&&!g.leave);
 g=clean;g.zone=0;g.mission=1;g.x=352;g.y=509;g.version=5500;
 assert(decodeRecord(&g,600));play(0);assert(g.zone==0&&g.mission==1&&rankOf(&g)==15);
 g=clean;g.jobs=16;assert(!validRecord(&g));g.jobs=15;g.duty=2;assert(!validRecord(&g));
 g=clean;g.judgements=32;assert(!validRecord(&g));g=clean;
 // Decline, resume, inspect, and defer a report. Reload at each stage.
 each(i,warrants){
  Warrant w=warrants[i];
  assert(g.jobs==i&&!g.mission);
  zone(13,364,290,0);fade=0;
  keyframe(ACT);assert(dialog==OFFER_WORK);layout();clickRow(1);
  assert(!dialog&&!g.duty);
  keyframe(ACT);clickRow(0);
  assert(!dialog&&g.duty==1&&validRecord(&g));assert(save(0));
  keyframe(ACT);assert(dialog==REMIND_WORK);keyframe(ACT);
  if(w.proof){
   NPC a=obj[w.proof];zone(a.z,a.x,a.y,2);fade=0;
   assert(serve(w.proof)&&dialog==READ_PROOF);
   keyframe(ESC);assert(g.duty==1);assert(serve(w.proof));
   keyframe(ACT);assert(save(0)&&g.duty==3);
  }
  NPC a=obj[w.witness];zone(a.z,a.x,a.y+32,0);fade=0;
  assert(serve(w.witness)&&dialog==WEIGH_PROOF);draw();layout();clickRow(1);
  assert(!dialog&&save(0)&&g.duty==2);
  zone(13,364,290,0);fade=0;int before=g.copper;
  keyframe(ACT);assert(dialog==REPORT_WORK);clickRow(1);
  assert(g.copper==before&&g.jobs==i&&g.duty==2);
  keyframe(ACT);clickRow(0);
  assert(dialog==NEXT_WORK&&save(0)&&g.jobs==i+1&&g.copper==before+4+i/5&&!g.duty);
  keyframe(ESC);assert(!dialog);
 }
 assert(g.judgements==32767);
 assert(!g.mission);zone(0,352,210,0);fade=0;
 keyframe(ACT);assert(dialog==KING);keyframe(ACT);keyframe(ACT);layout();assert(dialog==102);
 clickRow(0);keyframe(ACT);keyframe(ACT);assert(g.mission==1);
 // Sale and parcel paths use the same five-row mouse regions as the renderer.
 zone(14,320,265,0);fade=0;keyframe(ACT);assert(sheet==HELLO&&answerCount==5);layout();
 clickRow(3);assert(sheet==JOB&&answerCount==2);clickRow(1);assert(sheet==HELLO);
 clickRow(4);assert(!dialog);
 // UI surfaces, guard garments and gate labels at native resolution.
 for(int z=0;z<34;z++){
  zone(z,maps[z].w/2,maps[z].h/2,2);fade=0;draw();
  assert(targetPixels==pix&&rw==W&&rh==H);grab(1700+z);
 }
 for(int i=1;i<countof(obj);i++)if(human(i)){
  NPC a=obj[i];zone(a.z,a.x,a.y+35,0);fade=0;
  if(!serve(i))talk(i);
  draw();layout();closeTalk();
 }
 assert(speechTop>=65);
 fprintf(stderr,"PASS court locks, declined work, proof, reloads, all second choices, pay, audience, conversation hitboxes and room render.\n");
}
