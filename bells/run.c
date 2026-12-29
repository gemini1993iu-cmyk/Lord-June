#include "grab.h"
#include <assert.h>
static FILE *pcm;
static int movie,screen,elapsed;
static void tick(void){
 dt=1.f/24;update();memset(key,0,sizeof key);
 if(movie){
  short s[2000];audio(s,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(s,2,2000,pcm);
 }
 elapsed++;
}
static void waitfor(float sec){for(int i=0;i<(int)roundf(sec*24);i++)tick();}
static void press(int k,float sec){key[k]=1;tick();waitfor(sec);}
static void ss(int n){if(!movie){draw();grab(n);}}
static void fail(char *s,int t){
 fprintf(stderr,"Failure %s %d time %.2f zone %d [%.1f %.1f] near=%d door=%d dialog=%d\n",s,t,now,g.zone,g.x,g.y,nearest(),gateNear(),dialog);exit(1);
}
// Breadth first path on the engine's 24 Hz walk lattice. Replay one key per
// frame, without teleporting, switching maps, or bypassing collision checks.
static int q[512*230],prev[512*230],seq[8192],offset[]={-512,512,-1,1};
static int seek;
static void walkRoute(int x,int y,int tries){
 float ox=g.x,oy=g.y,step=104.f/24;
 int root=roundf(ox/step)+512*(int)roundf(oy/step);
 int first=0,last=1,goal=root,n=0;float best=1e6;
 q[0]=root;memset(prev,0,sizeof prev);prev[root]=7;
 while(first<last){
  int cur=q[first++];float a=ox+(cur%512-root%512)*step,b=oy+(cur/512-root/512)*step;
  float score=dist(a,b,x,y);
  if(seek&&score<60){
   g.x=a;g.y=b;int ok=seek<0?gateNear()==-seek-1:gateNear()<0&&nearest()==seek&&nearestTrace()<0;
   g.x=ox;g.y=oy;
   if(ok){goal=cur;best=0;x=roundf(a);y=roundf(b);break;}
  }
  if(!seek&&score<best){best=score;goal=cur;if(best<3.1)break;}
  for(int i=0;i<4;i++){
   int dir=(abs(x-a)>=abs(y-b)?(int[]){2,3,0,1}:(int[]){0,1,2,3})[i];
   int next=cur+offset[dir];if(prev[next])continue;
   float dx=step*((dir==3)-(dir==2)),dy=step*((dir==1)-(dir==0));
   if(solid(a+dx,b+dy)||solid(a+dx*.5,b+dy*.5))continue;
   q[last++]=next;prev[next]=dir+1;
  }
 }
 if(best>9)fail("path",x);
 for(int i=goal;i!=root;){int k=prev[i]-1;seq[n++]=k;i-=offset[k];}
 while(n&&!dialog){
  int k=seq[--n];down[k]=1;tick();down[k]=0;
 }
 if(!dialog&&dist(g.x,g.y,x,y)>12){if(!tries)fail("movement",x);walkRoute(x,y,tries-1);}
}
// Replan if a passing animal steps into the route before June arrives.
static void walk(int x,int y){walkRoute(x,y,3);}
static void cross(int z,int x,int y){
 walk(x,y);waitfor(.18);
 if(gateNear()<0||doors[gateNear()].to!=z)fail("missing threshold",z);
 press(ACT,.56);if(dialog==AT_PORTCULLIS)press(ACT,.56);if(g.zone!=z)fail("travel",z);
 fprintf(stderr,"%.2f   %s\n",now,places[z]);
}
static void finish(int special,int response){
 for(int j=0;dialog&&j<13;j++){
  if(dialog==special)for(int k=0;k<response;k++)press(DOWN,.15);
  if(dialog==102)ss(204);
  if(dialog==603)ss(213);
  float seconds=movie?clamp(strlen(lines(dialog).s)*.025,1.12,2.7):.18;
  waitfor(seconds);press(ACT,.16);
 }
 if(dialog)fail("stuck",dialog);
 if(menu==REFLECT)press(ACT,.25);
}
static void speak(int id,int x,int y){
 walk(x,y);waitfor(.15);if(nearest()!=id)fail("expected interaction",id);
 press(ACT,.23);if(dialog!=id)fail("expected line",id);
}
static void fence(){
 int seen=0;
 for(int i=0;i<24*60&&!dialog;i++){
  if(duel){
   float d=dist(g.x,g.y,botx,boty);
   if(warning>0&&warning<.27&&attack!=2){int phase=duel>12?1:duel>6?2:4;
    if(!(seen&phase)){ss(700+phase);seen|=phase;}}
   if(botblade>.25&&parry<=0)key[PARRY]=1;
   if(stagger>.30&&post<=0&&d<=57)key[HIT]=1;
   if(d>52)down[(int) (botx>g.x?RIGHT:LEFT)]=1;
  }
  tick();memset(down,0,sizeof down);
 }
 if(dialog!=706||seen!=7)fail("duel",duel);
 finish(708,0);assert(g.toll==3&&g.clue&&g.judgment==1);
}
// Walk the same passages the player uses, in both directions. Do not
// teleport between jobs or call the quest actions directly.
static void approach(int id){
 NPC a=obj[id];
 while(g.zone!=a.z){
  int path[countof(maps)]={0},again=1;path[a.z]=-1;
  while(again&&!path[g.zone]){
   again=0;
   each(i,doors)if(!path[doors[i].from]&&path[doors[i].to]){
    path[doors[i].from]=i+1;again=1;
   }
  }
  assert(path[g.zone]);int i=path[g.zone]-1;Passage d=doors[i];seek=-i-1;
  walk(d.x,d.y);seek=0;press(ACT,.7);if(dialog==AT_PORTCULLIS)press(ACT,.7);if(g.zone!=d.to)fail("household passage",d.to);
 }
 seek=id;walk(a.x,a.y);seek=0;
 if(nearest()!=id)fail("household witness",id);
 press(ACT,.13);if(dialog<OFFER_WORK)fail("work line",id);
}
static void household(){
 approach(CHAMBERLAIN);
 for(int i=0;i<15;i++){
  assert(dialog==(i?NEXT_WORK:OFFER_WORK));press(ACT,.2);
  assert(!dialog&&g.jobs==i&&g.duty==1&&!g.mission);
  if(warrants[i].proof){approach(warrants[i].proof);assert(dialog==READ_PROOF);press(ACT,.1);assert(g.duty==3);}
  approach(warrants[i].witness);assert(dialog==WEIGH_PROOF);
  if(i%2)press(DOWN,.1);
  press(ACT,.1);assert(g.duty==2);
  int pay=g.copper;approach(CHAMBERLAIN);assert(dialog==REPORT_WORK);
  press(ACT,.3);assert(g.jobs==i+1&&!g.duty&&g.copper>pay&&!g.mission);
  Save copy;assert(readRecord(0,&copy)==1&&copy.jobs==i+1);
 }
 press(ACT,.3);assert(!dialog&&g.judgements==0x2aaa);
 fprintf(stderr,"PASS 15 warrants, evidence, visits, wages, seals and audience\n");
}
static void story(){
 play(1);waitfor(.81);ss(201);waitfor(.55);assert(dialog==90);ss(200);
 finish(0,0);
 speak(47,445,166);waitfor(1.3);press(ACT,.25);
 speak(27,440,246);waitfor(1.6);press(ACT,.25);assert(menu==REFLECT);press(ACT,.25);
 cross(17,320,394);cross(10,320,395);walk(1225,745);walk(1225,320);cross(13,42,327);household();cross(12,448,171);cross(5,448,171);ss(202);walk(441,270);ss(224);
 cross(12,448,391);ss(225);cross(0,176,159);
 walk(336,254);ss(203);walk(350,220);speak(KING,350,220);finish(0,0);assert(g.mission);
 speak(GUARD,352,423);finish(0,0);assert(g.guard==1);waitfor(.32);
 press(HIT,.21);ss(205);waitfor(.52);assert(practiced==1);while(warning>.22)tick();press(PARRY,.3);assert(practiced==2);press(HIT,.57);assert(dialog==202);finish(0,0);
 waitfor(.76);assert(g.guard==2);
 cross(12,352,556);walk(452,283);cross(13,448,439);ss(206);
 cross(10,448,413);walk(341,324);ss(207);
 walk(335,745);cross(15,529,742);
 speak(38,320,260);press(ACT,.25);waitfor(.6);press(RIGHT,.3);press(DOWN,.2);press(RIGHT,.3);press(DOWN,.3);press(RIGHT,1.15);ss(723);
 press(ACT,.75);assert(fitted(HAND)==CUSTOM);

 speak(53,505,302);waitfor(1.5);press(ACT,.2);
 cross(10,320,401);walk(1034,754);ss(726);
 cross(18,1644,742);speak(41,320,260);press(ACT,.25);press(RIGHT,1.35);ss(724);press(ACT,.65);assert(fitted(BOW)==SHORTBOW);
 press(ESC,.15);press(PACK,.25);press(RIGHT,1.4);ss(725);press(PACK,.25);
 cross(10,320,401);walk(1034,754);walk(1034,328);walk(913,325);ss(226);
 if(!movie){speak(21,1158,341);finish(0,0);}
 walk(1234,324);ss(227);
 cross(11,1752,321);speak(22,346,351);ss(208);finish(0,0);
 speak(23,653,354);ss(209);finish(0,0);assert(g.pass==3);waitfor(1.6);
 cross(1,801,341);walk(470,296);ss(210);speak(CART,802,306);finish(0,0);assert(g.byreKey);
 walk(928,301);if(dialog!=TOLL)fail("highwayman",dialog);ss(211);
 if(movie){finish(701,2);fence();}else{finish(0,0);assert(g.toll==1);}cross(REACH,1368,304);cross(2,1368,304);
 walk(582,342);ss(212);
 if(movie){speak(CHIEF,582,342);waitfor(2);ss(213);return;}
 speak(CHIEF,582,342);finish(603,2);assert(g.news);
 speak(MARA,861,342);finish(0,0);assert(g.witness&&g.byreKey==2);
 speak(TRACE,940,309);finish(0,0);assert(g.tracks);
 speak(CHIEF,586,342);finish(0,0);assert(g.mission==3);
 cross(3,1188,344);walk(401,300);ss(214);speak(CAVE,401,265);finish(CAVE,1);assert(mode==GAME);
 cross(2,400,686);cross(3,1188,345);speak(CAVE,401,265);press(ACT,.95);
 assert(mode==GAME&&g.zone==34&&hasSave);draw();
 titlepage();assert(save(0));press(ACT,.6);assert(mode==GAME&&g.zone==34);
 fprintf(stderr,"PASS summons to cave, Chapter II and Continue\n");
}
static void errands(){
 play(1);g.jobs=15;waitfor(1.4);finish(0,0);cross(17,320,394);cross(10,320,395);walk(1225,745);walk(1225,320);cross(13,42,327);cross(12,448,171);cross(5,448,171);
 cross(6,733,163);speak(17,353,270);finish(0,0);assert(g.page==1);
 cross(5,336,434);cross(12,446,390);
 cross(7,720,159);speak(18,367,268);press(ACT,3.6);assert(dialog==819);
 press(UP,.15);press(LEFT,.15);press(RIGHT,.15);press(DOWN,.15);finish(0,0);assert(g.song==2);
 cross(12,321,461);cross(13,448,439);cross(8,176,159);
 speak(19,370,290);finish(0,0);assert(g.warningSent);
 speak(28,151,288);finish(0,0);assert(g.page==2);
 cross(13,351,388);cross(9,720,162);speak(20,353,296);finish(0,0);assert(g.pin==1);
 cross(13,320,390);cross(12,448,171);cross(5,448,171);cross(6,736,156);
 speak(17,351,265);finish(0,0);assert(g.page==3);cross(5,336,433);
 cross(12,448,385);cross(13,448,438);cross(10,448,438);
 speak(24,644,340);finish(24,1);speak(34,205,361);finish(0,0);assert(g.vigil==1);
 speak(21,1158,337);finish(0,0);assert(g.pin==2);
 cross(11,1752,330);speak(22,344,347);finish(0,0);assert(g.warningSent==2&&g.pass==0);
 cross(10,41,345);cross(13,42,331);
 fprintf(stderr,"PASS kitchen, archive, forge, music, wheel pin, warning, ballad, return stair\n");
}
static void branches(){
 play(1);g.watch=1;g.jobs=15;talk(KING);finish(102,2);assert(g.potion==2);
 zone(1,467,289,0);waitfor(.7);talk(SHRINE);finish(0,0);assert(g.shrine);
 zone(1,900,302,3);talk(TOLL);finish(701,1);assert(g.toll==2&&g.potion==1);
 g.toll=0;talk(TOLL);finish(701,2);g.hp=1;waitfor(6);assert(g.x==467&&dialog==707);finish(0,0);
 zone(1,902,302,3);talk(TOLL);finish(701,2);waitfor(.83);
 fence();
 zone(2,468,381,0);g.vigil=1;assert(nearest()==WELL);talk(WELL);finish(0,0);assert(g.vigil==2&&g.clue);
 talk(CHIEF);finish(603,1);assert(g.outcome==2&&g.mission==3);
 fprintf(stderr,"PASS alternate oath, shrine, toll, defeat, sword duel, vigil and alternate counsel\n");
}
int main(int argc,char**argv){
 init();movie=argc>1;
 if(movie)pcm=fopen("game.pcm","wb");
 story();
 if(movie){fclose(pcm);return 0;}
 errands();branches();return 0;
}
