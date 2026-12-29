#include "grab.h"
#include <assert.h>
static FILE *music;
static int frames;
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 if(music){
  short samples[2000];audio(samples,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,music);frames++;
 }
}
static void hold(int n){if(music)while(n-->0)frame(-1);}
static void go(int z,int x,int y){
 zone(z,x,y,0);headtime=notice=fade=0;
 if(solid(x,y))fprintf(stderr,"blocked %d %d %d\n",z,x,y);assert(!solid(x,y));frame(-1);
}
static void enter(int id){
 if(nearest()!=id||gateNear()!=-1)fprintf(stderr,"wanted %d near %d gate %d at %d,%d\n",id,nearest(),gateNear(),(int)g.x,(int)g.y);
 assert(nearest()==id&&gateNear()==-1);
 frame(ACT);assert(dialog==(id>=FIRST_RELIC?READ_RELIC+id-FIRST_RELIC:id));
}
static void choose(int j){
 for(int i=0;i<4;i++)frame(-1);
 while(j-->0)frame(DOWN);
 frame(ACT);if(menu==REFLECT){assert(thought&&*thought);frame(ACT);}
}
static void shot(int n){if(!music&&!getenv("NO_STILLS")){draw();grab(n);}}
static void visit(int k){
 const int people[][3]={{6,351,263},{7,361,259},{8,372,283},{9,350,288}};
 const int *a=people[k];go(a[0],a[1],a[2]);enter(k+17);
}
static void inspect(int id,int z,int x,int y){go(z,x,y);enter(id);choose(0);assert(!dialog);}
static void tour(){
 go(0,350,300);shot(860);hold(67);
 go(10,1194,331);shot(861);hold(52);
 go(13,600,304);shot(862);hold(47);
 go(2,341,302);shot(863);hold(48);
 go(1,794,298);shot(864);hold(46);
 go(10,303,319);shot(865);hold(52);
 go(5,406,276);shot(866);hold(40);
 visit(0);shot(867);hold(68);choose(0);assert(g.favour[0]==1);
 for(int i=0;i<4;i++){
  go(5,obj[85+i].x+(i==0?26:i==3?-26:0),161);hold(18);enter(85+i);
  shot(868+i);hold(i==1?98:46);choose(0);
 }
 assert(portraitCount()==4);
 go(6,255,231);hold(23);enter(89);shot(872);hold(42);
 if(!music){choose(2);assert(dialog==WRONG_LOCK&&!known(LOCK));choose(0);}
 choose(0);assert(dialog==OPEN_LOCK);hold(55);choose(0);
 visit(0);shot(873);hold(58);choose(0);hold(48);
 assert(g.favour[0]==2);
 frame(TAB);frame(DOWN);frame(DOWN);frame(ACT);frame(DOWN);frame(DOWN);frame(DOWN);
 for(int i=0;i<20;i++)frame(-1);
 assert(menu==1&&pm.panel==P_BOOK&&pm.row==3);shot(874);hold(56);frame(ESC);frame(ESC);
}
int main(int argc,char **argv){
 init();play(1);dt=1.f/24;g.watch=1;g.mission=1;g.guard=2;
 for(int k=0;k<4;k++){visit(k);choose(1);while(dialog)choose(0);assert(!g.favour[k]);}
 g.page=3;g.song=g.pin=g.warningSent=2;
 for(int k=0;k<4;k++){visit(k);choose(1);assert(!g.favour[k]);}
 if(argc>1){music=fopen("lore.pcm","wb");assert(music);}
 int start=g.copper;tour();
 if(music){fclose(music);fprintf(stderr,"%d frames\n",frames);return 0;}
 assert(g.copper==start+12);
 visit(0);choose(0);assert(g.copper==start+12);
 for(int k=1;k<4;k++){
  visit(k);choose(0);visit(k);choose(0);assert(g.favour[k]==1&&!fulfilled(k));
 }
 go(7,497,239);enter(90);choose(0);assert(dialog==LUTE_KEYS);
 frame(UP);assert(dialog==WRONG_NOTE);choose(0);choose(0);frame(DOWN);frame(RIGHT);shot(875);frame(LEFT);frame(UP);
 assert(dialog==RIGHT_NOTE&&known(AIR));choose(0);
 inspect(92,8,318,183);assert(!known(HEARTH));
 inspect(91,0,161,424);inspect(92,8,318,183);
 inspect(93,10,1300,295);inspect(94,13,668,421);
 for(int k=1;k<4;k++){
  assert(fulfilled(k));visit(k);choose(k==1);assert(g.favour[k]==(k==1?3:2));
  int gold=g.copper;visit(k);choose(0);assert(gold==g.copper);
 }
 assert(g.copper==start+12+4+7+10&&allFriends());
 g.maxhp=5;g.hp=1;g.potion=1;drink();assert(g.hp==4);
 go(8,538,208);int gold=g.copper;assert(nearest()==65);frame(ACT);assert(dialog==65);frame(ACT);assert(g.copper==gold-1&&g.snacks[1]==1);
 go(15,320,268);enter(38);frame(ACT);gold=g.copper;int price=customItem(design()).cost;frame(ACT);assert(g.copper==gold-price+3);
 go(0,554,425);enter(95);choose(0);assert(dialog==BOARD_LOSS);choose(0);choose(1);assert(dialog==BOARD_WIN);choose(0);
 go(4,125,313);enter(96);choose(0);assert(dialog==FOUND_SIGNET);choose(0);
 go(5,450,202);gold=g.copper;
 for(int i=0;i<2;i++){enter(29);choose(1);choose(0);assert(dialog==FOUND_ROLL);shot(876);choose(0);assert(g.copper==gold+20);}
 assert(extraCount()==4);
 Save restored={0};assert(readRecord(0,&restored)==1&&restored.lore==g.lore);
 assert(storeRecord(2,&g)&&readRecord(2,&restored)==1&&!memcmp(&restored,&g,sizeof g));
 restored.version=2100;restored.meals[1]=3;
 assert(!decodeRecord(&restored,offsetof(Save,lore)-1)&&decodeRecord(&restored,offsetof(Save,lore)));
 assert(!restored.lore&&!restored.favour[1]&&restored.meals[1]==3&&restored.page==3&&validRecord(&restored));
 restored.favour[2]=4;assert(!validRecord(&restored));
 fprintf(stderr,"PASS gallery, four returning friends, lost prayer, kitchen, wheel, prices, four secrets and legacy saves\n");
}
