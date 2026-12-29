#include "grab.h"
#include <assert.h>
static void act(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
}
static void position(int z,int x,int y){
 zone(z,x,y,0);fade=dialog=menu=notice=headtime=0;assert(!solid(g.x,g.y));
}
static void show(int n){fade=headtime=notice=0;draw();grab(1800+n);}
static void option(int i){
 draw();assert(i<answerCount);
 AnswerRect a=answers[i];pointControl(a.x+16,a.y+8,1);assert(key[ACT]);act(-1);
}
static void reloadHere(){
 Save state;
 assert(storeRecord(1,&g)&&readRecord(1,&state)==1);
 state.version=6100;assert(decodeRecord(&state,sizeof state)&&validRecord(&state));g=state;play(0);fade=0;
}
int main(){
 init();dt=1.f/24;play(1);g.watch=1;
 assert(g.roomKey==4&&g.copper==32&&!g.leave);
 show(0);talk(90);show(1);closeTalk();
 act(JOURNAL);assert(menu==6);show(2);act(ESC);
 remember(1);remember(12);remember(24);act(JOURNAL);
 assert(menu==6&&entryAt(0,0)==1&&entryAt(0,1)==4&&entryAt(0,2)==-1);
 act(DOWN);assert(row==4);show(3);act(RIGHT);assert(leaf==3&&row==0);act(LEFT);assert(leaf==0);act(ESC);
 Save prior=g;
 memset(g.finds,0,sizeof g.finds);
 remember(0);remember(12);remember(32);assert(!pipTrail(&g));remember(46);assert(pipTrail(&g)&&!fullBook());
 position(4,151,347);act(ACT);assert(menu==5&&phase==KNOCK);
 act(ACT);act(ACT);for(int tick=0;tick<18;tick++)act(-1);act(ACT);assert(g.moth&&validRecord(&g));
 act(ESC);reloadHere();assert(g.moth&&g.roomKey==4);
 g=prior;
 position(4,320,395);act(ACT);assert(g.zone==17);
 position(17,515,166);act(ACT);assert(g.zone==17);
 position(17,320,395);act(ACT);assert(g.zone==10&&!g.roomKey);
 for(int place=0;place<2;place++)for(int j=0;j<2;j++){
  int town=place?2:10,x=place?902:1370,z=place?22:17;
  int room=place?26+j:j?25:4,price=place?2+j:4+j*2;
  position(town,x,746);g.copper=price-1;act(ACT);assert(sheet==OUTSIDE);show(4+place);
  option(j);assert(g.copper==price-1&&!g.roomKey&&g.zone==town&&dialog);
  option(2);assert(!dialog&&g.zone==town&&!g.roomKey);
  g.copper=price;act(ACT);option(j);assert(g.zone==z&&g.roomKey==room&&!g.copper&&!dialog);
  reloadHere();assert(g.zone==z&&g.roomKey==room);
  position(z,j?123:515,168);act(ACT);assert(g.zone==z); // wrong door
  position(z,j?515:123,168);act(ACT);assert(g.zone==room);
  reloadHere();assert(g.zone==room);position(room,320,396);act(ACT);assert(g.zone==z);
  position(z,320,396);act(ACT);assert(g.zone==town&&!g.roomKey);
  g.zone=room;g.x=320;g.y=331;reloadHere();assert(g.zone==town&&!g.roomKey);
 }
 g.zone=32;g.x=320;g.y=330;reloadHere();assert(g.zone==2&&!g.roomKey);
 position(10,44,326);g.watch=0;act(ACT);assert(dialog==AT_PORTCULLIS);act(ACT);
 assert(!dialog&&!g.leave&&g.zone==10);
 g.watch=1;show(6);act(ACT);assert(dialog==AT_PORTCULLIS);show(7);option(1);
 assert(g.zone==10&&!g.leave);act(ACT);option(0);assert(g.zone==13&&g.leave);
 reloadHere();assert(g.zone==13&&g.leave&&!g.jobs);
 assert(!palaceAllowed(&g,12)&&!palaceAllowed(&g,8)&&!palaceAllowed(&g,9));
 position(13,176,166);act(ACT);assert(dialog==CHECK_SEAL&&g.zone==13);show(8);act(ESC);
 assert(serve(CHAMBERLAIN));option(0);assert(g.duty==1&&palaceAllowed(&g,12)&&palaceAllowed(&g,8));
 act(ACT);assert(g.zone==8);fade=0;
 // A saved position never grants new authority.
 g.zone=28;g.x=320;g.y=330;reloadHere();assert(g.zone==13);
 g.zone=13;g.leave=0;reloadHere();assert(g.zone==10);
 g.duty=0;g.jobs=0;g.mission=0;
 Save legacy=g;legacy.zone=27;legacy.x=320;legacy.y=330;legacy.version=5600;
 assert(decodeRecord(&legacy,604)&&validRecord(&legacy)&&legacy.roomKey==27&&!legacy.leave);
 legacy.zone=13;legacy.version=5600;legacy.jobs=2;
 assert(decodeRecord(&legacy,604)&&!legacy.roomKey&&legacy.leave);
 assert(palaceAllowed(&legacy,9)&&!palaceAllowed(&legacy,7));
 legacy.roomKey=18;assert(!validRecord(&legacy));
 // Compare an unobscured patch of live scenery against the blurred and tinted world.
 int placesToCheck[]={4,17,22,13,7,0,1,10,2,14,20,24,27};
 each(t,placesToCheck){
  int z=placesToCheck[t];zone(z,maps[z].w/2,maps[z].h/2,0);fade=dialog=0;
  world();int checked=0;
  U sharp[72*72];for(int x=0;x<72;x++)for(int y=0;y<72;y++)sharp[x+72*y]=pix[x+685+(y+146)*W];
  defocus();
  U crop[72*72];for(int x=0;x<72;x++)for(int y=0;y<72;y++)crop[x+72*y]=pix[x+685+(y+146)*W];
  // Perrin stands in the warm key and June in blue spill. Rebuild
  // those two light passes on the independently blurred crop.
  for(int x=685;x<757;x++)for(int y=146;y<218;y++){
   int f=clamp(232-72*(sq((x-W*.50f)/(W*.5f))+sq((y-H*.33f)/(H*.6f))),100,230);
   pix[x+y*W]=mix(0x060a10,crop[x-685+(y-146)*72],f);
  }
  glow(399,193,355,0xf08c52,49);glow(753,207,393,0x3977ac,39);
  U lit[72*72];
  for(int x=0;x<72;x++)for(int y=0;y<72;y++)lit[x+72*y]=pix[x+685+(y+146)*W];
  int cx=camx,cy=camy;
  talk(90);draw();assert(camx==cx&&camy==cy);
  for(int x=685;x<757;x++)for(int y=146;y<218;y++){
   if(pix[x+y*W]==lit[x-685+(y-146)*72])checked++;
  }
  assert(checked>4700);assert(memcmp(sharp,crop,sizeof crop));closeTalk();
 }
 for(int i=0;i<48;i++){
  assert(len(0,traces[i].title)<326);assert(len(2,traces[i].title)<500);
  assert(wrap(1,0,0,traces[i].story,584,32,CREAM,0)<=5);
  assert(wrap(1,0,0,traces[i].story,501,30,CREAM,0)<=6);
 }
 for(int j=0;j<countof(cuts);j++){assert(len(6,cuts[j].top)<1110&&len(6,cuts[j].bottom)<1110);}
 fprintf(stderr,"PASS fees, four keys, refusal, checkout, castle writ, trespass recovery, migration, discovered pages, text fit and 13 live dialogue scenes.\n");
}
