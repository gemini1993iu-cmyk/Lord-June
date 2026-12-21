#include "grab.h"
#include <assert.h>
static int step[4]={-512,512,-1,1};
static unsigned char seen[512*240];
static int q[512*240],pick[54],best[54],exitCell[6];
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
static Trace site(int i){return i<48?traces[i]:thresholds[i-48];}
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
  for(int i=0;i<54;i++)if(site(i).z==z){
   Trace a=site(i);int t=pick[i],p=-1,d=10000;
   for(int j=0;j<last;j++){int u=q[j],r=dist(a.x,a.y,u%512*4,u/512*4);if(r<d){p=u;d=r;}}
   g.x=a.x;g.y=a.y;int problem=!t||(i>=48&&(solid(a.x,a.y)||gateNear()>=0||d>5));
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
 int gold=g.gold;
 for(int k=0;k<6;k++){
  arrive(48+k);assert(g.zone==28+k&&!menu&&!solid(g.x,g.y));
  Save read;assert(readRecord(0,&read)==1&&read.zone==g.zone);
  moveTo(g.zone,exitCell[k]);frame(-1);assert(atSteps());
  frame(ACT);assert(g.zone==thresholds[k].z&&!solid(g.x,g.y)&&gateNear()<0);
 }
 arrive(47);frame(UP);frame(ACT);assert(phase==TRIAL&&!g.bellLaw);frame(ESC);
 for(int i=0;i<48;i++){
  arrive(i);if(menu!=5||readingId!=i)fprintf(stderr,"failed at %d menu %d id %d dialog %d nearby %d\n",i,menu,readingId,dialog,nearest());assert(menu==5&&readingId==i);
  if(phase==TRIAL){
   int k=groupId(i);
   if(k==4){
    frame(NOTE+3);assert(!played&&phase==TRIAL);
    frame(NOTE);frame(NOTE+2);frame(NOTE+1);frame(NOTE);
   }else if(k==5){
    Save before=g;
    for(int j=0;j<3;j++){
     g=before;arrive(i);
     for(int p=0;p<j;p++)frame(DOWN);
     frame(ACT);assert(phase==CONFIRM_LAW);frame(ESC);assert(phase==TRIAL&&!g.bellLaw);
     frame(ACT);frame(ACT);assert(g.bellLaw==j+1&&fullBook());
     Save check;assert(readRecord(0,&check)==1&&check.bellLaw==j+1);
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
  assert(foundTrace(i));frame(ACT);assert(!menu);
  int money=g.gold;arrive(i);assert(phase==MEMORY&&money==g.gold);frame(ESC);
  assert(!menu&&traceCount()==i+1);
 }
 arrive(0);assert(phase==KNOCK);frame(ACT);frame(ACT);frame(ACT);assert(!g.moth&&!played);
 frame(ACT);frame(ACT);hold(17);frame(ACT);assert(g.moth&&strstr(lines(CAVE).s,"moth"));frame(ESC);
 assert(g.gold==gold+8*6+12*6+48);
 frame(JOURNAL);assert(menu==6);frame(LEFT);frame(DOWN);frame(JOURNAL);assert(!menu);
 assert(storeRecord(2,&g));Save state;assert(readRecord(2,&state)==1&&state.bellLaw==3);
 state.bellLaw=4;assert(!validRecord(&state));
 state=g;state.version=2110;assert(decodeRecord(&state,offsetof(Save,finds)));
 assert(!state.bellLaw&&!state.finds[0]&&!state.finds[1]&&state.gold==g.gold);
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
 arrive(43);hold(57);shot(912);frame(NOTE);hold(10);frame(NOTE+2);hold(10);frame(NOTE+1);hold(10);frame(NOTE);hold(82);shot(913);frame(ACT);
 moveTo(3,pick[53]);hold(26);frame(ACT);hold(37);walk(20,UP);hold(32);shot(914);
 arrive(47);hold(119);shot(915);frame(ESC);
}
int main(int argc,char**argv){
 init();dt=1.f/24;play(1);g.watch=1;g.guard=2;g.pass=3;g.mission=3;g.toll=1;
 assert(tokens.w==384&&tokens.h==512);
 int bad=paths(argc>1&&!strcmp(argv[1],"paths"));if(bad)return 1;
 verify();
 if(argc>1&&!strcmp(argv[1],"demo")){music=fopen("hollow.pcm","wb");assert(music);}
 if(!getenv("NO_STILLS")||music)tour();
 if(music)fclose(music);
}
