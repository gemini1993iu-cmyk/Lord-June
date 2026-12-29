#include "grab.h"
#include <assert.h>
static int step[4]={-512,512,-1,1};
static unsigned char seen[512*240];
static int q[512*240];
int main(){
 init();play(1);g.watch=1;g.leave=1;g.toll=0;g.guard=2;g.mission=3;g.pass=3;
 unsigned terrain=0;
 each(i,doors){
  Passage a=doors[i];if(a.from==17||a.from==22)g.roomKey=a.to;else if(a.to==17||a.to==22)g.roomKey=a.from;zone(a.to,a.u,a.v,a.dir);
  if(solid(g.x,g.y)||gateNear()>=0){fprintf(stderr,"Unsafe arrival %d at %d,%d solid=%d exit=%d\n",a.to,a.u,a.v,solid(g.x,g.y),gateNear());return 1;}
  int z=g.zone,first=0,last=1,lead=a.u/4+512*(a.v/4);
  memset(seen,0,sizeof seen);q[0]=lead;seen[lead]=1;
  int can[countof(obj)]={0},pass[countof(doors)]={0};
  while(first<last){
   int t=q[first++],x=t%512*4,y=t/512*4;
   g.x=x;g.y=y;
   int gate=gateNear();
   if(gate!=-1)pass[gate]=1;else can[nearest()]=1;
   int material=masks[z].p[y*masks[z].w+x]&255;
   assert(material>=1&&material<=6);terrain|=1<<material;
   each(k,step){
    int next=t+step[k];
    if((unsigned)next<countof(seen)&&!seen[next]&&!solid((next%512)*4,(next/512)*4)){q[last++]=next;seen[next]=1;}
   }
  }
  each(j,doors)if(doors[j].from==z&&!pass[j]){fprintf(stderr,"Unreachable exit %d from %d\n",j,z);return 2;}
  for(int j=1;j<countof(obj);j++)if(visible(j)&&!can[j]){
   fprintf(stderr,"Unreachable %d %s in zone %d\n",j,obj[j].label,z);return 3;}
  // A held direction and a held action key cannot trigger a new passage.
  zone(a.from,a.x,a.y,2);g.toll=i==22;assert(gateNear()==i);
  fade=0;dt=1.f/24;down[ACT]=1;down[DOWN]=1;update();down[ACT]=down[DOWN]=0;
  assert(g.zone==a.from);g.x=a.x;g.y=a.y;
  key[ACT]=1;update();key[ACT]=0;if(dialog==930||dialog==931){assert(g.zone==a.from);key[ACT]=1;update();key[ACT]=0;}if(g.zone!=a.to)fprintf(stderr,"at %d z=%d to=%d dialog=%d\n",i,g.zone,a.to,dialog);assert(g.zone==a.to);dialog=0;
 }
 assert(terrain==126);
 zone(10,300,325,2);
 int blocked[][2]={{298,232},{585,231},{813,235},{1188,231},{1451,235},{209,402},{420,465},{1356,440},{568,448}};
 each(j,blocked)assert(solid(blocked[j][0],blocked[j][1]));
 assert(!solid(420,422)); // open ground in the gap between the higher casks
 assert(!solid(730,618)&&!solid(1440,727)&&!solid(1010,612));
 assert(solid(122,175)&&!solid(192,178)&&!solid(86,180)&&!solid(862,280));
 zone(11,810,350,3);g.pass=0;key[ACT]=1;assert(travel(11)&&g.zone==11);g.pass=1;assert(travel(11)&&g.zone==11);
 zone(2,1191,350,3);g.mission=2;assert(travel(2)&&g.zone==2);
 zone(4,300,229,0);moveby(0,-490);assert(g.y>=136&&g.y<141);
 zone(0,351,300,0);moveby(0,-490);assert(g.y>=184&&g.y<=187);
 for(int i=75;i<99;i++){assert(clips[i].n>640&&clips[i].n<=12000);int peak=0;for(int j=0;j<clips[i].n;j++)peak=hi(peak,abs(clips[i].p[j]));assert(peak>11500);}
 fprintf(stderr,"PASS 30 surface maps, 58 directed passages, 104 interaction points, gate locks, walls, market footprints, 6 surfaces and 24 impact recordings.\n");
}
