#include "grab.h"
#include <assert.h>
static int step[4]={-512,512,-1,1};
static unsigned char seen[512*240];
static int q[512*240],pick[MARK_COUNT],best[MARK_COUNT],exitCell[6];
static FILE *music;
static void frame(int k){
 if(k>=0)key[k]=1;
 update();memset(key,0,sizeof key);
 short samples[2000];audio(samples,1000);
 if(music){draw();fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,music);}
}
static void hold(int n){while(n--)frame(-1);}
static void shot(int n){if(!music){draw();grab(n);}}
static void moveTo(int z,int t){
 zone(z,t%512*4,t/512*4,0);headtime=notice=fade=0;dialog=menu=walking=0;
 assert(!solid(g.x,g.y));
}
static Trace site(int i){return i<48?traces[i]:i<FIRST_STONE?thresholds[i-48]:stonesOfMelior[i-FIRST_STONE];}
static int paths(int verbose){
 int bad=0;
 for(int z=0;z<34;z++){
  int x=320,y=331;
  if(z<28)each(i,doors)if(doors[i].to==z){x=doors[i].u;y=doors[i].v;break;}
  zone(z,x,y,2);
  int first=0,last=1,lead=x/4+512*(y/4);
  memset(seen,0,sizeof seen);q[0]=lead;seen[lead]=1;
  while(first<last){
   int t=q[first++];g.x=t%512*4;g.y=t/512*4;
   if(atSteps())exitCell[z-28]=t;
   if(gateNear()<0&&!atSteps()){
    int i=nearestTrace();
    if(i>=0){
     Trace a=site(i);int d=dist(g.x,g.y,a.x,a.y+36);
     if(!pick[i]||d<best[i]){best[i]=d;pick[i]=t;}
    }
   }
   each(k,step){
    int next=t+step[k];
    if((unsigned)next<countof(seen)&&!seen[next]&&!solid((next%512)*4,(next/512)*4)){q[last++]=next;seen[next]=1;}
   }
  }
  if(z>=28)assert(exitCell[z-28]);
  for(int i=0;i<MARK_COUNT;i++)if(site(i).z==z){
   Trace a=site(i);int t=pick[i],p=-1,d=10000;
   for(int j=0;j<last;j++){int u=q[j],r=dist(a.x,a.y,u%512*4,u/512*4);if(r<d){p=u;d=r;}}
   g.x=a.x;g.y=a.y;int problem=!t||(i>=48&&i<FIRST_STONE&&(solid(a.x,a.y)||gateNear()>=0||d>5));
   if(problem||verbose)fprintf(stderr,"%d %s (%d) %d,%d  nearest ground %d,%d  use %d,%d %s\n",i,a.title,z,a.x,a.y,p%512*4,p/512*4,t%512*4,t/512*4,problem?"CHECK":"");
   bad+=problem;
   if(i<48){
    int n=wrap(1,0,0,a.story,584,32,MILK,0);
    if(n>4)fprintf(stderr,"long %d %d\n",i,n);
    assert(n<=4&&wrap(1,0,0,a.story,501,31,CREAM,0)<=6);
   }
  }
 }
 return bad;
}
static void arrive(int i){
 moveTo(site(i).z,pick[i]);
 assert(nearestTrace()==i&&gateNear()<0);
 frame(ACT);
}
static void verify(){
 Save initial=g;
 for(int i=FIRST_STONE;i<MARK_COUNT;i++){
  arrive(i);assert(menu==7&&carving==i-FIRST_STONE);
  assert(wrap(1,0,0,site(i).story,562,31,CREAM,0)<=6);
  assert(len(0,site(i).hint)<562&&len(3,site(i).title)<562);
  frame(ESC);assert(!menu);
 }
 assert(initial.copper==g.copper&&!traceCount());
 int gold=g.copper;
 for(int k=0;k<6;k++){
  arrive(48+k);assert(g.zone==28+k&&!menu&&!solid(g.x,g.y));
  Save read;assert(readRecord(0,&read)==1&&read.zone==g.zone);
  moveTo(g.zone,exitCell[k]);frame(-1);assert(atSteps());
  frame(ACT);assert(g.zone==thresholds[k].z&&!solid(g.x,g.y)&&gateNear()<0);
 }
 arrive(47);frame(UP);frame(ACT);assert(phase==TRIAL&&!g.soulLaw);frame(ESC);
 for(int i=0;i<48;i++){
  arrive(i);if(menu!=5||readingId!=i)fprintf(stderr,"failed at %d menu %d id %d dialog %d nearby %d\n",i,menu,readingId,dialog,nearest());assert(menu==5&&readingId==i);
  if(i==3){assert(phase==LIFT&&!foundTrace(3));frame(ACT);assert(phase==MEMORY);}
  if(phase==TRIAL){
   int k=groupId(i);
   if(k==4){
    frame(NOTE+3);assert(!played&&phase==TRIAL);
    frame(NOTE+1);frame(NOTE+3);frame(NOTE);frame(NOTE+2);
   }else if(k==5){
    Save before=g;
    for(int j=0;j<3;j++){
     g=before;arrive(i);
     for(int p=0;p<j;p++)frame(DOWN);
     frame(ACT);assert(phase==CONFIRM_LAW);frame(ESC);assert(phase==TRIAL&&!g.soulLaw);
     frame(ACT);frame(ACT);assert(g.soulLaw==j+1&&fullBook());
     Save check;assert(readRecord(0,&check)==1&&check.soulLaw==j+1);
     assert(strstr(lines(CAVE).s,"Pip"));
     g.finds[0]^=1;assert(!strstr(lines(CAVE).s,"Pip"));g.finds[0]^=1;
    }
   }else{
    int a=((int[]){1,2,0,1})[k];
    choice=(a+1)%3;frame(ACT);assert(phase==TRIAL&&!sealed(k));
    choice=a;frame(ACT);
   }
   assert(phase==MEMORY&&sealed(k));
  }
  assert(foundTrace(i));frame(ACT);assert(menu==REFLECT&&thought==answerTrace(i));frame(ACT);assert(!menu);
  int money=g.copper;arrive(i);if(i==3)frame(ACT);assert(phase==MEMORY&&money==g.copper);frame(ESC);
  assert(!menu&&traceCount()==i+1);
 }
 arrive(0);assert(phase==KNOCK);frame(ACT);frame(ACT);frame(ACT);assert(!g.moth&&!played);
 frame(ACT);frame(ACT);hold(17);frame(ACT);assert(g.moth&&strstr(lines(CAVE).s,"moth"));frame(ESC);
 assert(g.copper==gold+8*6+12*6+48);
 frame(JOURNAL);assert(menu==6);frame(LEFT);frame(DOWN);frame(JOURNAL);assert(!menu);
 assert(storeRecord(2,&g));Save state;assert(readRecord(2,&state)==1&&state.soulLaw==3);
 state.soulLaw=4;assert(!validRecord(&state));
 state=g;state.version=2110;assert(decodeRecord(&state,offsetof(Save,finds)));
 assert(!state.soulLaw&&!state.finds[0]&&!state.finds[1]&&state.copper==g.copper);
 if(!getenv("NO_STILLS")&&!music){moveTo(4,pick[0]);draw();grab(918);}
 g=initial;
 fprintf(stderr,"PASS 6 hidden round trips, 48 reachable finds, gifts, failed trials, 3 laws, hidden ending, save migration and no duplicate rewards.\n");
}
static void walk(int n,int dir){
 down[dir]=1;hold(n);down[dir]=0;frame(-1);
}
static void tour(){
 moveTo(4,pick[0]);hold(22);shot(901);frame(ACT);hold(83);shot(902);frame(ACT);
 frame(JOURNAL);hold(54);shot(903);frame(JOURNAL);
 moveTo(6,pick[48]);hold(40);shot(904);frame(ACT);hold(34);walk(22,UP);hold(22);shot(905);
 arrive(24);hold(108);shot(906);frame(ACT);
 moveTo(9,pick[49]);hold(24);frame(ACT);hold(31);walk(24,UP);hold(25);shot(907);
 moveTo(10,pick[50]);hold(24);frame(ACT);hold(35);walk(20,UP);hold(24);shot(908);
 arrive(33);hold(116);shot(909);frame(ACT);
 moveTo(1,pick[51]);hold(20);frame(ACT);hold(34);walk(16,UP);hold(29);shot(910);
 moveTo(27,pick[52]);hold(18);frame(ACT);hold(28);walk(30,UP);hold(15);shot(911);
 arrive(43);hold(57);shot(912);frame(NOTE+1);hold(10);frame(NOTE+3);hold(10);frame(NOTE);hold(10);frame(NOTE+2);hold(82);shot(913);frame(ACT);
 moveTo(3,pick[53]);hold(26);frame(ACT);hold(37);walk(20,UP);hold(32);shot(914);
 arrive(47);hold(119);shot(915);frame(ESC);
}
// UI and mix regression pass. Reuse the exact entrance cells reached by BFS.
static void clickAt(int x,int y){
 pointControl(x,y,1);frame(-1);
}
static void check411(){
 Save original=g;U *art=cover.p;
 clearControls();
 binding('W',UP,1,0);binding(38,UP,1,0);assert(down[UP]==1&&key[UP]);key[UP]=0;
 binding('W',UP,0,0);assert(down[UP]);binding(38,UP,0,0);assert(!down[UP]);
 binding('E',ACT,1,1);assert(!key[ACT]&&!down[ACT]);
 binding('E',ACT,1,0);assert(key[ACT]);clearControls();assert(!key[ACT]&&!down[ACT]);
 for(int i=126;i<SOUNDS;i++){
  Clip a=clips[i];assert(a.p&&a.ch==1&&a.n>24000);
  long long power=0;
  for(int k=0;k<a.n;k++)power+=a.p[k]*a.p[k];
  assert(sqrt(power/(double)a.n)>900);
  if(i<139||(i>=146&&i<152))assert(abs(a.p[0]-a.p[a.n-1])<4200);
 }
 for(int z=0;z<34;z++){
  zone(z,320,300,0);menu=dialog=0;frame(-1);draw();
  assert(cover.p==art&&rw==W&&rh==H);
  assert((voices[1].id==scenes[z].bed&&voices[1].target>0)||
         (voices[3].id==scenes[z].bed&&voices[3].target>0));
 }
 titlepage();draw();assert(cover.p==art);shot(949);
 play(1);g=original;moveTo(10,pick[54]);frame(ACT);assert(menu==7);clickAt(561,528);assert(menu==REFLECT);clickAt(561,528);assert(!menu);
 arrive(7);frame(ESC);frame(JOURNAL);assert(indexInBook(leaf,row)==7);
 clickAt(251,290);assert(row==3);int book=leaf;clickAt(560,572);assert(leaf==book);
 clickAt(244,576);assert(leaf==book);clickAt(875,579);assert(!menu);
 arrive(43);
 int notes[]={1,3,0,2};each(i,notes)clickAt(432+notes[i]*96,432);
 assert(sealed(4)&&cordialStrength()==3);frame(ACT);
 g.favour[1]=2;assert(cordialStrength()==4);
 arrive(47);clickAt(511,442);assert(phase==CONFIRM_LAW);
 clickAt(511,442);assert(!g.soulLaw);clickAt(669,525);assert(phase==TRIAL&&!g.soulLaw);
 frame(ESC);
 zone(7,305,249,0);frame(PLAY);assert(menu==3);
 clickAt(198,382);clickAt(954,415);assert(g.notes==2&&g.score[1]==9);
 clickAt(812,538);assert(menu==0);
 talk(819);melody=0;draw();for(int j=0;j<4;j++)clickAt(408+j*112,539);
 assert(dialog==820);closeTalk();
 talk(37);draw();assert(atCounter());assert(answerCount==5);clickAt(answers[0].x+35,answers[0].y+18);assert(!atCounter());draw();assert(answerCount==2);clickAt(answers[1].x+35,answers[1].y+18);assert(!dialog);
 talk(KING);dialog=102;since=.2;draw();assert(answerCount==3);
 AnswerRect a=answers[1];pointControl(a.x+9,a.y+11,1);assert(choice==1&&key[ACT]);clearControls();closeTalk();
 frame(PACK);assert(menu==2);clickAt(514,156);assert(!key[ACT]&&sel==0&&menu==2);
 clickAt(1106,40);assert(!menu);
 frame(TAB);showPanel(P_SETTINGS,0);
 clickAt(pauseEnd(1)-85,pauseY(1));assert(volume[1]==1);volume[1]=4;
 showPanel(P_SETTINGS,5);hold(18);shot(946);
 showPanel(P_BOOK,4);hold(18);shot(947);frame(TAB);
 g=original;
 fprintf(stderr,"PASS 9 inscriptions, 34 ambience profiles, 20 new recordings, key aliases, slider, replies, book, note clicks and oath protection.\n");
}
static void chapter411(){
 moveTo(10,pick[54]);g.face=0;hold(45);shot(930);frame(ACT);hold(141);shot(931);frame(ACT);
 walk(40,RIGHT);hold(12);moveTo(10,pick[55]);g.face=0;hold(23);frame(ACT);hold(124);shot(932);frame(ACT);
 moveTo(9,pick[49]);hold(24);frame(ACT);hold(15);walk(23,UP);hold(45);shot(933);
 moveTo(10,pick[50]);hold(17);frame(ACT);hold(14);walk(24,UP);hold(33);shot(934);
 moveTo(30,pick[56]);g.face=0;hold(19);frame(ACT);hold(122);shot(935);frame(ESC);
 moveTo(1,pick[51]);hold(23);frame(ACT);hold(23);walk(18,UP);hold(64);shot(936);
 moveTo(27,pick[52]);hold(20);frame(ACT);hold(19);walk(26,UP);hold(35);shot(937);
 arrive(43);hold(35);shot(938);
 int notes[]={1,3,0,2};each(i,notes){clickAt(432+notes[i]*96,432);hold(13);}
 hold(54);frame(ESC);frame(JOURNAL);hold(78);shot(939);frame(JOURNAL);
 moveTo(3,pick[53]);hold(33);frame(ACT);hold(15);walk(17,UP);hold(57);shot(940);
 moveTo(33,pick[61]);g.face=0;hold(25);frame(ACT);hold(148);shot(941);frame(ESC);
 moveTo(33,pick[62]);g.face=0;hold(18);shot(942);frame(ACT);hold(121);shot(943);
}
int main(int argc,char**argv){
 init();dt=1.f/24;play(1);g.watch=1;g.leave=1;g.roomKey=27;g.guard=2;g.pass=3;g.mission=3;g.toll=1;
 assert(tokens.w==384&&tokens.h==512);
 int bad=paths(argc>1&&!strcmp(argv[1],"paths"));if(bad)return 1;
 verify();
 check411();
 if(argc>1&&!strcmp(argv[1],"watch")){
  music=fopen("watch.pcm","wb");assert(music);
  chapter411();fclose(music);return 0;
 }
 if(!getenv("NO_STILLS")&&argc==1){Save base=g;chapter411();g=base;}
 if(argc>1&&!strcmp(argv[1],"demo")){music=fopen("hollow.pcm","wb");assert(music);}
 if(!getenv("NO_STILLS")||music)tour();
 if(music)fclose(music);
}
