// Exercise the actual bag and battle commands, including a change after release.
static void changeArm(int id){
 frame(PACK);assert(menu==2);int ids[40],n=getList(ids);
 int k=0;while(k<n&&ids[k]!=id)k++;assert(k<n);
 for(int j=0;j<k;j++)frame(RIGHT);
 assert(sel==k);frame(ACT);frame(ESC);assert(!menu&&pit.fighting);
}
static void vowChecks(void){
 startDeep();menu=0;g.briefed=1;
 for(int i=0;i<6;i++){
  enterDeep(i,0);hold(20);engage(i);
  unsigned mask=0;
  for(int j=0;j<3;j++){
   aimTrial(i);assert(fight.n>0&&fight.n<=6);
   mask|=1<<fight.kind;fight.wind=.36;draw();inv=.1;landTrial(i);draw();inv=0;
  }
  assert(mask==(7u<<(3*i)));
  int old=pack[0].hp=1;
  woundBeast(i,999,0);assert(fight.phase==1&&pack[0].hp==old);
  int adds=0;
  for(int j=escortCount(i);j<packSize(i);j++)adds+=pack[j].hp>0&&pack[j].arrival>0;
  assert(adds==5-escortCount(i));fight.clock=.1;hold(28);draw();
  for(int j=escortCount(i);j<packSize(i);j++)assert(pack[j].arrival<=0);
  for(int j=0;j<6;j++){
   pointControl(rowX()+73,rowY()+33*j+11,1);assert(key[actionFor(j)]);clearControls();
  }
 }
 enterDeep(2,0);engage(2);fight.clock=1;aimTrial(2);assert(fight.kind==ERUPT);
 float x=fight.x,y=fight.y;
 landTrial(2);assert(fight.swallowed>0&&dist(x,y,fight.bx,fight.by)<1);
 frame(HIT);assert(blade<=0);draw();hold(24);assert(fight.swallowed<=0&&dist(fight.x,fight.y,x,y)>60);
 startDeep();g.briefed=1;menu=0;hold(20);
 for(int i=0;i<4;i++){int n=(int[]){0,3,4,7}[i];searchStore(n/2,n%2);assert(owns(cacheArm(n)));menu=0;}
 int ids[]={STAFF,OLDSTEEL,SCIMITAR,AXE,GREAT,GLAIVE,ESTOC,SHORTBOW,LONGBOW,CUSTOM};
 for(int j=0;j<36;j++){
  int id=ids[lo(j,9)==j?j:9];if(id==CUSTOM)g.pattern=j-9;
  g.owned|=1u<<id;engage(0);fight.clock=1;fight.wait=9;fight.x=-24;fight.y=0;fight.bx=31;fight.by=0;
  fight.target=-1;fight.open=4;g.beastHP=26;
  if(!readyItem(id))changeArm(id);
  assert(readyItem(id));int ranged=stock[id].slot==BOW;
  frame(ranged?SHOOT:HIT);assert(blade>0&&fight.attackId==id);
  int next=ranged?(id==LONGBOW?SHORTBOW:LONGBOW):id==STAFF?OLDSTEEL:STAFF;
  if(next==LONGBOW)g.owned|=1u<<next;
  changeArm(next);assert(readyItem(next)&&fight.attackId==id);draw();
  hold(6);draw();assert(fight.combo==1&&g.beastHP<26);
  hold(23);frame(ranged?SHOOT:HIT);assert(fight.attackId==next);
 }
 startDeep();g.briefed=1;menu=0;hold(20);engage(0);
 fight.clock=1;fight.wait=12;fight.target=-1;fight.x=-20;fight.y=0;fight.bx=29;fight.by=0;
 pack[0].hp=0;
 for(int j=0;j<6;j++){frame(HIT);hold(17);assert(fight.combo==j+1);}
 assert(fight.focus==1);fight.x=-192;frame(HIT);hold(6);assert(!fight.combo);
 chainHit();fight.chain=.01;frame(-1);assert(!fight.combo);
 chainHit();fight.kind=MAW;fight.marks[0]=(Threat){DISC,fight.x,fight.y,0,0,44};fight.n=1;fight.heavy=0;
 inv=0;landTrial(0);assert(!fight.combo);
 fprintf(stderr,"PASS 18 rites, 6 reinforcement waves, swallow and release, 36 loadouts, mid-animation changes, 6 commands, chained hits, misses, expiry and damage.\n");
}
