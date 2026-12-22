// Check the relationships between systems, not only individual animation frames.
static void formationChecks(void){
 startDeep();g.briefed=1;menu=0;
 assert(gradeOf(EDGES)==1&&gradeOf(WARD)==1&&!gradeOf(ARCHERY));
 Save old=g;old.version=5200;old.hunted=11;memset(old.cleared,0xff,sizeof old.cleared);
 assert(decodeRecord(&old,552)&&old.cleared[0]==11&&validRecord(&old));
 old.version=5400;old.practice[0]=55;assert(decodeRecord(&old,sizeof old)&&!validRecord(&old));
 for(int i=0;i<6;i++){
  enterDeep(i,0);hold(20);
  assert(patrolCount(i)==17+3*i);
  int xp=caveXP();
  for(int j=0;j<patrolCount(i);j++){
   assert(!solid(scouts[j].x,scouts[j].y));
   for(int k=0;k<j;k++)assert(dist(scouts[j].x,scouts[j].y,scouts[k].x,scouts[k].y)>72);
   harmScout(i,j,999);
   harmScout(i,j,999);
  }
  assert(clearedCount(i)==patrolCount(i)&&caveXP()==xp+2*patrolCount(i));
  assert(storeRecord(3,&g));Save s;assert(readRecord(3,&s)>0&&s.cleared[i]==g.hunted);
  engage(i);fight.clock=1;fight.wait=8;
  fight.target=-1;fight.x=-156;fight.y=0;
  memset(pack,0,sizeof pack);
  int before=g.practice[EDGES];frame(HIT);hold(16);assert(g.practice[EDGES]==before);
  fight.freeze=0;fight.phaseTime=0;
  woundBeast(i,999,0);
  assert(packSize(i)==5);
  for(int j=0;j<PACK_MAX;j++)assert(pack[j].hp&&pack[j].arrival>0);
  fight.phaseTime=fight.freeze=0;
  fight.kind=i*3;fight.wind=fight.span=4;
  for(int k=0;k<30;k++)packStep(i);
  assert(fight.guardId>=0);
  for(int j=0;j<5;j++)assert(pack[j].hp&&pack[j].arrival<=0&&pack[j].wind<=0);
  fight.wind=0;
  for(int j=0;j<5;j++)pack[j].wait=0;
  packStep(i);assert(fight.guardId>=0&&fight.leadId>=0&&fight.guardId!=fight.leadId);
  for(int k=0;k<120;k++){
   inv=.5;packStep(i);int strikes=0;
   for(int j=0;j<5;j++)strikes+=pack[j].wind>0;
   assert(strikes<=1);
  }
  for(int k=0;k<5;k++)pack[k].hp=0;
  fight.phase=1;fight.cycle=0;fight.used=0;
  for(int k=0;k<3;k++){aimTrial(i);fight.phase=k%2;fight.cycle=0;}
  assert(fight.used==7);
 }
 enterDeep(2,0);engage(2);fight.clock=1;fight.focus=3;aimTrial(2);
 assert(fight.kind==ERUPT);int hp=g.beastHP;frame(ACT);
 assert(fight.focus==3&&fight.wind>0&&hp==g.beastHP);
 enterDeep(0,0);engage(0);fight.clock=1;fight.open=9;fight.x=-69;fight.y=0;fight.bx=71;fight.by=0;fight.target=-1;
 pack[0].x=0;pack[0].y=0;pack[0].wait=12;
 int life=pack[0].hp;hp=g.beastHP;frame(SHOOT);hold(6);
 assert(g.beastHP==hp&&pack[0].hp<life&&g.practice[ARCHERY]==1);
 for(int k=0;k<4;k++){practice(k,1000);assert(gradeOf(k)==3&&g.practice[k]==54);}
 assert(recovery(STAFF)>.90f&&wardBonus()<.028f);
 assert(storeRecord(2,&g));Save s;assert(readRecord(2,&s)>0&&s.practice[2]==54);
 for(int n=0;n<27;n++){g.pattern=n;g.runes=1u<<CUSTOM;g.fit[CHARM]=RUBY;assert(attackPower(CUSTOM)<=6);}
 fprintf(stderr,"PASS 147 separated spawns, saved kills, 5 live guards, single attacker, role assignment, skill rotation under phase changes, shaft interception, misses, rank caps and 5.3 migration.\n");
}
