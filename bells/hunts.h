// Four dens per stretch, with shared save indices independent of the cave.
// No monster crosses into the toll duel. Barricades and water stop missiles.
typedef struct {int x,y,level,type;} Den;
static const Den dens[]={
 {167,249,1,0},{415,341,2,2},{683,253,2,10},{1180,340,3,8},
 {410,345,3,10},{930,303,3,4},{1066,263,4,9},{1230,338,4,11},
 {375,545,4,1},{438,464,5,8},{344,359,6,3},{384,284,7,5}
};
_Static_assert(countof(dens)==countof(g.returnAt),"One return timer per den");
static int denId(int j){return j+(g.zone==1?0:g.zone==3?8:4);}
static int denLevel(int j){return dens[denId(j)].level;}
static int outdoorXP(int level){return 3+2*level;}
static void placeMonster(int j){
 int k=denId(j);Den a=dens[k];Scout *p=scouts+j;
 *p=(Scout){.x=a.x,.hx=a.x,.y=a.y,.hy=a.y,.art=a.type,.max=2+a.level,
            .turn=1+.25*j,.angle=1.3*j,.cool=1.7};
 if(!g.returnAt[k])p->hp=p->max;
}
static float secondsInField;
static void placeHunts(void){
 if(!wilds(g.zone))return;
 if(!g.fortune)g.fortune=(unsigned)time(NULL)^0xd31d8419u;
 patrolTime=0;arrowMark=bowLock=-1;
 for(int j=0;j<4;j++)placeMonster(j);
}
static void huntTick(void){
 secondsInField+=dt;
 if(secondsInField>=1){secondsInField-=1;g.huntClock++;}
 if(!wilds(g.zone))return;
 if(g.zone==REACH&&!g.readBank&&g.x>=590&&g.x<=815){
  g.readBank=1;say("A fist breaks the water. A gold band swings from a black cord.");
  soundAt(145,.18,.42);
 }
 for(int j=0;j<4;j++){
  int k=denId(j);
  if(g.returnAt[k]&&g.huntClock>=g.returnAt[k]&&dist(g.x,g.y,dens[k].x,dens[k].y)>210){
   g.returnAt[k]=0;placeMonster(j);
  }
 }
}
static void huntReward(int j){
 int k=denId(j),level=denLevel(j),xp=lo(999999-g.huntXP,outdoorXP(level)),tier=takeTrophy(level,0);
 g.huntXP+=xp;g.returnAt[k]=g.huntClock+36+level*4;
 char msg[130];
 if(tier>=0)sprintf(msg,"+%d XP    /    %s    /    %s",xp,lot[tier].grade,lot[tier].name);
 else sprintf(msg,"+%d XP    /    Trophy bag full",xp);
 say(msg);soundAt(39,.23,.05);
}
