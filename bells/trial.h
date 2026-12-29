// A lair is an encounter, with its own projected floor. g.x/g.y remain a
// legal point on the expedition map throughout (including manual saves).
enum {DIVE,HOWL,SIPHON, SILK,SHEAR,REEL, ERUPT,MAW,FISSURE,
 THORNS,FEAST,POLLEN, QUAKE,SWEEP,MARCH, BREATH,GALE,TALON};
enum {DISC,STRIP,RING};
typedef struct {int type;float x,y,u,v,r;} Threat;
typedef struct {float x,y,left;int n;const char *label;U color;} Cry;
typedef struct {
 float x,y,bx,by,clock,wind,span,wait,open,fx,shock,step,stagger,finish,burst,sting;
 float ux,uy,oldX,oldY,dashX,dashY,travel,freeze,slash,chain,buffer,phaseTime,guard,run,veil;
 float facing,pace,advance,angle; int target;float swallowed,orders,lash;int command,responder,peak,power,guardId,leadId;unsigned used;
 int cycle,kind,n,phase,heavy,combo,focus,action,attackId,cry,counters,evades,landed,mark,bounty,first;
 Threat marks[6];Cry calls[6];
} Trial;
static Trial fight;
static float coverX(int j){return j?127:-127;}
static float coverY(int j){return j?57:-64;}
static int screened(float x,float y,float u,float v){
 float dx=u-x,dy=v-y;
 for(int j=0;j<2;j++){
  float t=clamp(((coverX(j)-x)*dx+(coverY(j)-y)*dy)/(.01+dx*dx+dy*dy),0,1);
  if(dist(x+t*dx,y+t*dy,coverX(j),coverY(j))<21)return 1;
 }
 return 0;
}
static void pushClear(float*x,float*y,float cx,float cy,float r){
 float a=*x-cx,b=*y-cy,d=dist(*x,*y,cx,cy);
 if(d<r){*x=cx+(d>.001?a/d:1)*r;*y=cy+(d>.001?b/d:0)*r;}
}
static void walls(float*x,float*y,float r){
 for(int j=0;j<2;j++)pushClear(x,y,coverX(j),coverY(j),r);
}
static void anchorBoss(int i){
 // Reserve enough room above a large wingbeat, with no change in sprite scale.
 fight.by=hi(i==5?-74:i==4?-111:-140,fight.by);
}
static int terrainStops(float x,float y){
 return (fight.kind==BREATH||fight.kind==HOWL||fight.kind==DIVE||fight.kind==MARCH||fight.kind==SIPHON||fight.kind==REEL||fight.kind==GALE)&&screened(fight.fx>0?fight.oldX:fight.bx,fight.fx>0?fight.oldY:fight.by,x,y);
}
static void hurtPack(int,int);
static void confine(float *x,float *y,float radius){
 float d=sqrtf(sq(*x)+sq(*y));
 if(d>radius){*x*=radius/d;*y*=radius/d;}
}
static void cry(float x,float y,int n,const char *s,U c){
 Trial *a=&fight;
 a->calls[a->cry++%6]=(Cry){x,y,.75,n,s,c};
}
// Fade a long call before replacing it. The distinct pre-impact cue
// ends before the impact. Never truncate a sample without a release.
static void cryOut(int i,float gain,float pan,float duration,float speed){
 for(int j=5;j<countof(voices);j++)if(voices[j].id==152+i)voices[j].target=0;
 Voice *v=soundAt(152+i,gain,pan);v->speed=speed;v->end=24000*duration*speed;
}
static void engage(int i){
 fight=(Trial){.facing=2.59,.target=-2,.x=-96,.y=89,.bx=78,.by=-45,.wait=.51,.clock=-.86,.phase=g.beastHP*2<=below[i].hp};
 if(i==5&&g.beastHP<=30)fight.phase=2;
 startPack(i);if(fight.phase)callGuard(i,fight.x,fight.y,0);fight.first=!(g.slain>>i&1);pit.fighting=1;g.face=3;walking=notice=blade=shooting=post=parry=roll=stun=lockout=inv=0;
 cryOut(i,.35,.28,1.33,.91);soundAt(162,.24,-.22)->end=33400;
}
static float gap(Threat t,float x,float y){
 float dx=x-t.x,dy=y-t.y;
 if(t.type==RING){float d=sqrtf(dx*dx+dy*dy);return hi(t.u-d,d-t.r);}
 if(t.type==STRIP){
  float k=clamp((dx*t.u+dy*t.v)/(t.u*t.u+t.v*t.v+.001f),0,1);
  dx-=k*t.u;dy-=k*t.v;
 }
 return sqrtf(dx*dx+dy*dy)-t.r;
}
static int threatened(float x,float y){
 if(terrainStops(x,y))return 0;
 for(int j=0;j<fight.n;j++)if(gap(fight.marks[j],x,y)<=0)return 1;
 return 0;
}
// One catalogue per species. The telegraph is the pose, never the hit test.
static const char *rites[]={
 "Hook Dive","Hollow Cry","Blood Tithe",
 "Spindle","Shear","Reel",
 "Undertow","Stone Maw","Fault",
 "Briar","Sap Feast","Pollen Veil",
 "Skybreaker","Axe Wheel","Iron March",
 "Cinder Breath","Gale","Talon Fall"
};
static void aimTrial(int i){
 Trial *a=&fight;
 int r=!!a->phase;
 const int rot[3][6]={{0,1,2,1,0,2},{2,0,1,0,2,1},{1,2,0,2,1,0}};
 // A phase change never discards a species' unspent moves.
 if(a->used==7)a->used=0;
 int move=rot[a->phase][a->cycle++%6];
 for(int n=0;n<3&&((a->used>>move&1)||(a->kind==i*3+move&&a->span>0&&a->used==0));n++)move=(move+1)%3;
 a->used|=1u<<move;
 int k=i*3+move;
 float x=a->x,y=a->y,b=a->bx,c=a->by,d=dist(x,y,b,c);
 float u=d<1?-1:(x-b)/d,v=d<1?0:(y-c)/d;
 a->kind=k;
 a->heavy=!!((0x1u<<k)&((1<<HOWL)|(1<<SILK)|(1<<ERUPT)|(1<<FISSURE)|(1<<THORNS)|(1<<POLLEN)|(1<<QUAKE)|(1<<MARCH)|(1<<BREATH)|(1<<GALE)));
 a->span=below[i].tell+(a->heavy?.19f:-.06f)-r*.08f;
 if(k==ERUPT)a->span=1.35f-.12f*r;
 if(a->phase==2)a->span-=.065;
 a->wind=a->span;a->n=0;
 #define ADD(...) a->marks[a->n++]=(Threat){__VA_ARGS__}
 switch(k){
 case DIVE:ADD(STRIP,b,c,u*(d+42),v*(d+42),27+r*6);break;
 case HOWL:ADD(RING,b,c,53,0,157+r*28);break;
 case SIPHON:ADD(STRIP,b,c,260*u,260*v,19);break;
 case SILK:
  for(int p=-1;p<=1;p++)ADD(DISC,x-p*91*v,y+p*91*u,0,0,39+6*r);
  break;
 case SHEAR:
  for(int p=-1;p<=1;p+=2)ADD(STRIP,b+p*54*v,c-p*54*u,u*(d+17)-p*54*v,v*(d+17)+p*54*u,19);
  break;
 case REEL:ADD(STRIP,b,c,340*u,340*v,22);break;
 case ERUPT:ADD(DISC,x,y,0,0,46+6*r);break;
 case MAW:ADD(DISC,b+u*53,c+v*53,0,0,57);break;
 case FISSURE:
  ADD(STRIP,x-380*u,y-380*v,760*u,760*v,24+r*5);
  ADD(STRIP,x-380*v,y+380*u,760*v,-760*u,24+r*5);break;
 case THORNS:
  ADD(DISC,x,y,0,0,43);
  for(int p=0;p<4;p++){
   float t=p*PI/2+a->cycle*.73f;
   ADD(DISC,x+102*cosf(t),y+102*sinf(t),0,0,33+8*r);
  }break;
 case FEAST:
  ADD(DISC,b,c,0,0,85);
  for(int j=0;j<packSize(i)&&a->n<6;j++)if(pack[j].hp)ADD(DISC,pack[j].x,pack[j].y,0,0,51);
  break;
 case POLLEN:ADD(RING,b,c,78,0,280);break;
 case QUAKE:ADD(DISC,x,y,0,0,73+r*7);break;
 case SWEEP:ADD(DISC,b,c,0,0,110+r*14);break;
 case MARCH:ADD(STRIP,b,c,250*u,250*v,46);break;
 case BREATH:
  for(int p=-1;p<=1;p++){
   float t=atan2f(v,u)+p*.42f;ADD(STRIP,b,c,380*cosf(t),380*sinf(t),22+4*r);
  }break;
 case GALE:ADD(DISC,b,c,0,0,153);break;
 case TALON:ADD(DISC,x,y,0,0,56);break;
 }
 #undef ADD
 a->ux=u;a->uy=v;a->travel=lo(k==MARCH?250:181,d);a->facing=atan2f(v,u);
 if((k==DIVE||k==MARCH)&&screened(b,c,x,y)){
  for(float len=2;len<a->travel;len+=3)if(screened(b,c,b+u*len,c+v*len)){a->travel=len;break;}
 }
 float pan=clamp(b/265,-.54,.54);
 if(k==ERUPT){Voice *rumble=soundAt(158,.20,clamp(x/205,-.8,.8));rumble->speed=.55;rumble->end=17600;}
 else if(a->cycle%2)cryOut(i,.25,pan,a->span,r?1.11f:.91f);
 soundAt(a->heavy?45:13,a->heavy?.117:.27,pan)->speed=a->heavy?.61:1.18;
}
static void gainFocus(int n){
 int old=fight.focus;fight.focus=lo(3,old+n);
 if(old<3&&fight.focus==3)sound(42,.19);
}
static void chainHit(void){
 Trial *a=&fight;
 a->combo=a->chain>0?lo(999,a->combo+1):1;a->chain=2.65;
 a->peak=hi(a->peak,a->combo);
 if(a->combo%5==0)gainFocus(1);
}
static int finisher(void){return fight.chain>0&&fight.combo%3==2;}
static void woundBeast(int i,int points,int burst){
 Trial *a=&fight;
 int hp=g.beastHP,mid=below[i].hp/2;
 // Don't skip the second form with a late-game weapon.
 g.beastHP=hi(a->phase?(a->phase==1&&i==5?30:0):mid,hp-points);
 a->landed++;a->shock=.19;a->freeze=burst?.09:.046;
 cry(a->bx,a->by,hp-g.beastHP,burst?"BREAK":a->open>0?"CRIT":"",burst?MINT:0xffe796);
 soundAt(11+(stepid++&1),.42,clamp(a->bx/290,-.55,.55));
 if(!g.beastHP){
  a->finish=1.43;a->open=a->wind=a->fx=0;
  int tier=takeTrophy(levelAt(i),1);if(tier>=0)say(lot[tier].name);g.slain|=1u<<i;g.spoils=i+1;g.bounty=a->bounty;
  cryOut(i,.34,.28,1.45,.7);soundAt(162,.24,-.25)->end=30000;save(1);
 }else if((!a->phase&&g.beastHP<=mid)||(a->phase==1&&i==5&&g.beastHP<=30)){
  a->phase++;
  callGuard(i,a->x,a->y,a->phase>1);
  a->phaseTime=1.11;a->orders=1.36;a->wait=.25;a->cycle=0;a->wind=a->open=a->fx=0;
  soundAt(13,.44,-.16)->speed=.65;cryOut(i,.35,.19,1.15,1.12);
 }
}
static void landTrial(int i){
 Trial *a=&fight;
 // The formation breaks away from the locked strike. The next escort
 // takes the initiative during recovery, instead of everyone rushing in.
 a->responder=(a->responder+1)%packSize(i);
 int caught=threatened(a->x,a->y),blocked=parry>0&&!a->heavy;
 a->wind=0;a->fx=.34;a->wait=a->phase==2?.23:a->phase?.34:.58;
 a->oldX=a->bx;a->oldY=a->by;
 if(a->kind==ERUPT){
  a->bx=a->marks[0].x;a->by=a->marks[0].y;
  walls(&a->bx,&a->by,32);confine(&a->bx,&a->by,202);
 }else if(a->kind==DIVE||a->kind==QUAKE||a->kind==TALON||a->kind==MARCH){
  a->bx+=a->ux*hi(0,a->travel-34);a->by+=a->uy*hi(0,a->travel-34);
  confine(&a->bx,&a->by,151);walls(&a->bx,&a->by,42);confine(&a->bx,&a->by,157);anchorBoss(i);
 }
 float pan=clamp(a->bx/282,-.53,.53);
 int clip=(int[]){22,43,45,21,22,13,158,13,158,79,43,45,158,22,13,21,43,22}[a->kind];
 Voice *impact=soundAt(clip,clip==158?.125:clip==43?.16:.39,pan);
 impact->speed=clip==158?.76f:clip==43?.47f:.59f+.07f*(a->cycle%5);
 if(clip==158)impact->end=11700;
 if(a->heavy)soundAt(81,.19,pan)->speed=.58f;
 if(!caught||a->step>0||inv>0){
  a->open=a->phase?.54:.71;
  if((a->step>0||a->guard>0)&&threatened(a->dashX,a->dashY)){
   a->evades++;gainFocus(1);cry(a->x,a->y,0,"DODGE",MINT);
  }
 }else if(blocked){
  practice(WARD,2);a->open=1.21;a->counters++;a->freeze=.075;gainFocus(1);
  cry(a->x,a->y,0,"PARRY",MINT);sound(13,.52);
 }else if(!a->heavy&&fitted(GUARDIAN)&&down[PARRY]&&a->stagger<=0){
  a->stagger=2.9;a->open=.28;cry(a->x,a->y,0,"GUARD",GOLD);sound(13,.34);
 }else{
  int damage=a->heavy&&!fitted(COAT)?2:1;
  int limit=a->phase==2?30:a->phase?below[i].hp/2:below[i].hp;
  switch(a->kind){
   case ERUPT:
    a->swallowed=.92;a->open=1.25;a->wait=.42;blade=post=parry=a->slash=a->buffer=0;inv=1.35;
    a->x=a->bx;a->y=a->by;damage=1;break;
   case SIPHON:case FEAST:g.beastHP=lo(limit,g.beastHP+(a->kind==FEAST?5:2));break;
   case REEL:a->x=a->bx+a->ux*46;a->y=a->by+a->uy*46;pit.snare=.73;break;
   case POLLEN:pit.snare=1.46;damage=1;break;
   case MAW:case SWEEP:case GALE:{
    float len=a->kind==GALE?102:58;
    a->x+=len*a->ux;a->y+=len*a->uy;confine(&a->x,&a->y,207);walls(&a->x,&a->y,34);
    break;
   }
   case HOWL:a->focus=hi(0,a->focus-1);break;
   case MARCH:a->stagger=2.3;break;
   case TALON:roll=hi(roll,.69);break;
   case SHEAR:a->lash=1.9;break;
  }
  g.hp-=damage;inv=hi(inv,.84);stun=.19;a->sting=.37;a->combo=a->chain=0;
  if(a->kind==SILK||a->kind==THORNS)pit.snare=1.05;
  cry(a->x,a->y,damage,"",0xff6048);sound(11,.52);
  if(g.hp<=0){
   g.hp=g.maxhp;enterDeep(i,0);say("You wake on the landing. Your notes are safe.");notice=4;
   return;
  }
 }
 parry=0;
}
static void hurtPack(int id,int damage){
 Minion *p=pack+id;if(!p->hp||p->arrival>0)return;
 p->hp=hi(0,p->hp-damage);p->shock=.18;p->chant=p->wind=0;p->wait=1.16;
 cry(p->x,p->y,damage,"",GOLD);
 if(!p->hp){p->dead=.78;fight.bounty=lo(fight.bounty+2,12);soundAt(39,.12,.18)->end=13700;}
 else sound(11,.21);
}
static void packStep(int i){
 Trial *a=&fight;
 a->orders-=dt;
 // One fighter pressures June, a second screens the line to the boss.
 // Reassign on casualties. Long-range units never take the melee token.
 int turn=-1,guard=-1,ranged=-1;
 float best=1e6f;
 int burrowing=a->wind>0&&a->kind==ERUPT;
 int calling=0;
 for(int j=0;j<packSize(i);j++){
  Minion *p=pack+j;if(!p->hp||p->arrival>0)continue;
  if(p->chant>0)calling=1;
  if(missiles(p->art))continue;
  float cost=dist(p->x,p->y,a->bx,a->by)-(p->art==3||p->art==9?90:0)-(j==a->guardId?32:0);
  if(cost<best){guard=j;best=cost;}
 }
 for(int n=0;n<packSize(i);n++){
  int j=(n+a->responder)%packSize(i);
  Minion *p=pack+j;
  if(!p->hp||p->arrival>0||p->wait>.83||p->art==5)continue;
  if(missiles(p->art)){if(ranged<0)ranged=j;}
  else if(turn<0&&j!=guard)turn=j;
 }
 if(turn<0&&guard>=0&&pack[guard].wait<.83&&!calling&&a->wind<=0){turn=guard;guard=-1;}
 a->guardId=guard;a->leadId=turn;
 if(a->wind>0)a->orders=hi(a->orders,.19);

 for(int j=0;j<packSize(i);j++){
  Minion *p=pack+j;p->shock-=dt;p->dead-=dt;p->release-=dt;p->moving=0;
  if(!p->hp)continue;
  p->arrival-=dt;
  if(p->arrival>0||a->phaseTime>0)continue;
  float d=dist(p->x,p->y,a->x,a->y);
  if(p->chant>0){
   p->chant-=dt;
   if(burrowing||screened(p->x,p->y,a->bx,a->by))p->chant=0;
   else if(p->chant<=0){
    int cap=a->phase==2?30:a->phase?below[i].hp/2:below[i].hp;
    g.beastHP=lo(cap,g.beastHP+5);soundAt(42,.27,p->x/300)->speed=.77;
   }
   continue;
  }
  if(!burrowing&&p->art==5&&p->wait<.34&&p->wind<=0&&g.beastHP<below[i].hp-4&&!screened(p->x,p->y,a->bx,a->by)){
   p->heading=atan2f(a->by-p->y,a->bx-p->x);p->chant=1.65;p->wait=5.4;
   soundAt(43,.19,p->x/300)->speed=.61;continue;
  }
  if(p->wind>0){
   p->wind-=dt;if(p->wind<=0)p->release=.25;
   if(p->wind<=0&&dist(p->u,p->v,a->x,a->y)<=34&&!screened(p->x,p->y,a->x,a->y)&&a->step<=0&&inv<=0){
    if(parry>0){practice(WARD,1);hurtPack(j,3);gainFocus(1);}
    else if(!(down[PARRY]&&fitted(GUARDIAN))){
     g.hp--;a->combo=0;a->chain=0;inv=.76;a->sting=.26;cry(a->x,a->y,1,"",0xff5840);sound(12,.21);
     if(!g.hp){g.hp=g.maxhp;enterDeep(i,0);say("The brood drove you back. Your notes are safe.");return;}
    }
   }
   continue;
  }
  p->wait-=dt;
  if(p->release>0||p->shock>0)continue;
  float ox=p->x,oy=p->y;
  int shooter=missiles(p->art);
  // Rotate the line of battle with June. The screen stays between
  // its lord and June. The wings go around June to intercept his retreat.
  float t=atan2f(a->y-a->by,a->x-a->bx);
  float flank=(j&1?1:-1)*(j>=2?.91f:1.64f);
  float gx=a->x+cosf(t+flank)*86,gy=a->y+sinf(t+flank)*86;
  if(shooter){
   float rear=t+(j&1?2.27:-2.27);
   gx=a->x+cosf(rear)*153;gy=a->y+sinf(rear)*153;
   if(a->wind>0){gx=a->x+cosf(t-flank)*145;gy=a->y+sinf(t-flank)*145;}
   if(p->art==5){gx=a->bx-cosf(t)*70;gy=a->by-sinf(t)*70;}
  }else if(j==guard&&!burrowing){
   // The sentry catches shots. It peels off to defend the cantor during a heal.
   gx=a->bx+cosf(t)*59;gy=a->by+sinf(t)*59;
   for(int k=0;k<PACK_MAX;k++)if(pack[k].hp&&pack[k].chant>0){
    float u=atan2f(a->y-pack[k].y,a->x-pack[k].x);
    gx=pack[k].x+cosf(u)*44;gy=pack[k].y+sinf(u)*44;
   }
  }else if(a->wind>0){
   // Hunters cover opposite exits as the guardian commits. The worm's old
   // location is irrelevant while submerged. The briar's feast roots its sentries.
   float heading=a->facing+(j&1?1:-1)*(j>=2?.85f:1.79f);
   float r=burrowing?96:80;
   gx=a->x+cosf(heading)*r;gy=a->y+sinf(heading)*r;
   if(a->kind==FEAST){gx=ox;gy=oy;}
   else if(threatened(gx,gy)){gx=a->x+cosf(heading)*123;gy=a->y+sinf(heading)*123;}
  }else if(j==turn&&a->orders<.47f){
   gx=a->x+cosf(t+flank)*32;gy=a->y+sinf(t+flank)*32;
  }
  float dx=gx-p->x,dy=gy-p->y;
  float rate=lo(1,(59+i*5+gaitBonus(p->art)+(j==turn?15:0))*dt/hi(1,dist(dx,dy,0,0)));
  p->x+=dx*rate;p->y+=dy*rate;confine(&p->x,&p->y,197);
  for(int k=0;k<j;k++)if(pack[k].hp&&pack[k].arrival<=0){
   float dx=p->x-pack[k].x,dy=p->y-pack[k].y;
   float dd=dist(0,0,dx,dy);
   if(dd<53){p->x+=dx*(53-dd)/hi(1,dd);p->y+=dy*(53-dd)/hi(1,dd);}
  }
  confine(&p->x,&p->y,197);
  walls(&p->x,&p->y,35);
  if(!burrowing)pushClear(&p->x,&p->y,a->bx,a->by,57);
  pushClear(&p->x,&p->y,a->x,a->y,33);
  confine(&p->x,&p->y,196);
  float len=dist(p->x,p->y,ox,oy);
  if(len>.09){p->gait+=len/6;p->moving=1;p->heading=atan2f(p->y-oy,p->x-ox);}
  if(a->orders<=0&&p->wait<=0&&(j==ranged||j==turn)&&d<(shooter?181:58)&&a->wind<=0&&!screened(p->x,p->y,a->x,a->y)){
   p->heading=atan2f(a->y-p->y,a->x-p->x);
   a->orders=1.42f-.058f*i;a->responder=j+1;p->u=a->x;p->v=a->y;p->wind=.85-.045*i;p->wait=3.66-.18*i;
   soundAt(22,.19,p->x/300)->speed=1.51;
  }
 }
}
static void trialStep(int i){
 Trial *a=&fight;
 each(j,a->calls)a->calls[j].left-=dt;
 a->clock+=dt;
 if(a->finish>0){
  a->finish-=dt;
  if(a->finish<=0){
   pit.fighting=0;walking=shooting=blade=post=flash=0;inv=0;
   say(a->first?"+50 XP    /    Collect the spoils at the lair":"The guardian fell. Collect the spoils.");notice=2;fade=.28;sound(39,.36);
  }
  return;
 }
 if(a->swallowed>0){
  a->swallowed-=dt;a->fx-=dt;a->open-=dt;a->sting-=dt;a->shock-=dt;
  if(a->swallowed<=0){
   a->dashX=a->bx;a->dashY=a->by;
   float t=atan2f(-a->by,-a->bx);
   a->x+=cosf(t)*92;a->y+=sinf(t)*92;walls(&a->x,&a->y,34);
   a->step=.235;inv=.58;sound(21,.32);
  }
  return;
 }
 if(key[SKIP]){a->command=4;drink();}
 if(key[AIM]){
  do{if(++a->target>=packSize(i))a->target=-2;}while(a->target>=0&&(!pack[a->target].hp||pack[a->target].arrival>0));
 }
 if(a->target>=0&&(!pack[a->target].hp||pack[a->target].arrival>0))a->target=-2;
 if(a->clock<0)return;

 if(key[HIT]||key[SHOOT]||key[PARRY]||key[DASH]||key[ACT]){
  a->action=key[DASH]?DASH:key[PARRY]?PARRY:key[ACT]?ACT:key[SHOOT]?SHOOT:HIT;a->buffer=.17;
 }
 if(a->freeze>0){a->freeze-=dt;return;}
 packStep(i);if(!pit.fighting)return;
 a->advance=0;a->shock-=dt;a->phaseTime-=dt;a->fx-=dt;a->open-=dt;a->guard-=dt;a->step-=dt;
 a->lash-=dt;a->chain-=dt;if(a->chain<=0)a->combo=0;a->sting-=dt;a->burst-=dt;a->stagger-=dt;a->slash-=dt;
 // A retreat returns to the landing. Leaving the fight forfeits its damage.
 a->run=down[RECALL]?a->run+dt:0;
 if(a->run>.9){enterDeep(i,0);say("You withdrew. The guardian has recovered.");return;}
 float dx=down[RIGHT]-down[LEFT],dy=down[DOWN]-down[UP],l=hi(1,sqrtf(dx*dx+dy*dy));
 dx/=l;dy/=l;
 float d=dist(a->x,a->y,a->bx,a->by);
 float u=(a->bx-a->x)/hi(1,d),v=(a->by-a->y)/hi(1,d);
 walking=0;
 if(a->buffer>0&&stun<=0&&a->step<=0){
  int k=a->action;a->command=k==PARRY?2:k==DASH?3:k==ACT?5:k==SHOOT?1:0;
  if(k==DASH&&roll<=0&&(blade<=.17||!struck)){
   if(!dx&&!dy){dx=-v;dy=u;if(a->x*dx+a->y*dy>0){dx=-dx;dy=-dy;}}
   a->dashX=a->x;a->dashY=a->y;
   a->x+=dx*87;a->y+=dy*87;confine(&a->x,&a->y,207);
   a->step=.235;a->guard=.31;roll=fitted(CHARM)==JADE?.71:.97;
   pit.snare=parry=blade=a->buffer=0;sound(21,.34);
  }else if(k==PARRY&&lockout<=0&&blade<=.14){
   a->buffer=0;parry=.218f+wardBonus()+.055*(fitted(GUARDIAN)==BUCKLER)+.05*(fitted(CHARM)==STAR)+.045*sealed(1);
   lockout=.66;g.face=direction(u,v);sound(13,.29);
  }else if(k==ACT){
   a->buffer=0;
   if(a->focus==3&&a->phaseTime<=0&&!(a->kind==ERUPT&&a->wind>0)){
    a->focus=0;a->burst=.57;a->wind=0;a->open=1.26;a->wait=.6;
    blade=post=0;inv=.51;sound(42,.31);soundAt(162,.21,-.32)->end=26700;for(int j=0;j<packSize(i);j++)hurtPack(j,4);woundBeast(i,4+lo(2,caveRank()/4),1);return;
   }
  }else if((k==HIT||k==SHOOT)&&blade<=0&&post<=0&&parry<=0){
   a->buffer=0;shooting=k==SHOOT;
   if(shooting&&!fitted(BOW)){shooting=0;say("Equip a bow in your inventory first.");notice=1.2;return;}
   a->attackId=fitted(shooting?BOW:HAND);a->power=attackPower(a->attackId);g.face=direction(u,v);
   a->mark=-1;float nearest=(a->wind>0&&a->kind==ERUPT&&a->target==-2)?1000:d;
   for(int j=0;j<packSize(i);j++)if(pack[j].hp&&pack[j].arrival<=0){
    float gap=dist(a->x,a->y,pack[j].x,pack[j].y);
    if((a->target==-2&&gap<nearest)||a->target==j){nearest=gap;a->mark=j;g.face=direction(pack[j].x-a->x,pack[j].y-a->y);}
   }
   float tx=a->mark<0?a->bx:pack[a->mark].x,ty=a->mark<0?a->by:pack[a->mark].y;
   a->angle=atan2f(ty-a->y,tx-a->x);
   a->command=shooting?1:0;
   blade=.39;post=recovery(a->attackId)*(shooting?1.13-.057*item(a->attackId).speed:.64-.048*item(a->attackId).speed+(finisher()?.12:0)+(a->lash>0?.17:0));
   struck=0;soundAt(shooting?22:21,.4,-.16)->speed=.94+.08*(a->combo%3);
  }
 }
 a->buffer-=dt;
 if((dx||dy)&&blade<=0&&stun<=0&&a->step<=0){
  float s=(fitted(CLOAK)?148:132)*dt*(pit.snare>0?.42:parry>0?.52:1);
  a->x+=s*dx;a->y+=s*dy;confine(&a->x,&a->y,207);
  walking=1;g.face=direction(dx,dy);walkTime+=s/8;walkbeat-=s;
  if(walkbeat<=0){walkbeat=31;sound(79+stepid++%4,.24);}
 }
 if(blade>0){
  blade-=dt;
  if(blade<.2&&!struck){
   struck=1;int id=a->attackId;
   float reach=shooting?item(id).reach*67:55+item(id).reach*7;
   a->slash=shooting?0:.206;
   int landed=0;
   // An escort can physically catch an arrow fired through its position.
   // A locked target selects the line of fire, never a bypass of cover.
   if(shooting){
    float dx=(a->mark<0?a->bx:pack[a->mark].x)-a->x,dy=(a->mark<0?a->by:pack[a->mark].y)-a->y;
    float nearest=1;
    for(int j=0;j<packSize(i);j++)if(pack[j].hp&&pack[j].arrival<=0){
     float px=pack[j].x-a->x,py=pack[j].y-a->y;
     float f=(px*dx+py*dy)/(.001+dx*dx+dy*dy);
     if(f>0&&f<nearest&&dist(px,py,dx*f,dy*f)<18){a->mark=j;nearest=f;}
    }
   }
   for(int j=0;j<packSize(i);j++)if(pack[j].hp&&pack[j].arrival<=0&&(!shooting||a->mark==j)&&dist(a->x,a->y,pack[j].x,pack[j].y)<=reach&&
     !screened(a->x,a->y,pack[j].x,pack[j].y)&&(shooting||cosf(atan2f(pack[j].y-a->y,pack[j].x-a->x)-a->angle)>-.23)){
    hurtPack(j,a->power+finisher());landed=1;
   }
   if(shooting&&a->mark>=0){if(!landed)cry(a->x,a->y,0,"MISS",MILK);}
   else if(a->phaseTime>0||(a->wind>0&&a->kind==ERUPT)){
    cry(a->bx,a->by,0,"HIDDEN",SILVER);
   }else if(d<=reach&&!screened(a->x,a->y,a->bx,a->by)&&(shooting||cosf(atan2f(a->by-a->y,a->bx-a->x)-a->angle)>-.23)){
    int force=a->power;
    int points=a->open>0?hi(2,force-1)+(finisher()?2:0):hi(1,force/3);
    if(a->open<=0&&a->phase&&i>=3&&shooting)points=0;
    // Flank a committed swing to break its guard. A frontal shot cannot do this.
    if(!shooting&&a->wind>0&&cosf(atan2f(a->y-a->by,a->x-a->bx)-a->facing)<-.32){
     points=force+2;a->wind=0;a->open=.81;gainFocus(1);
    }
    if(!points)cry(a->bx,a->by,0,"DEFLECT",SILVER);
    else{landed=1;woundBeast(i,points,0);}
    }else if(!landed)cry(a->x,a->y,0,"MISS",CREAM);
   if(landed){practice(school(id),1);chainHit();if(a->finish>0)save(1);}else a->chain=a->combo=0;
   if(a->finish>0)return;
  }
 }
 // Resolve penetration before scheduling a tell. Never move an active mark.
 float dx2=a->x-a->bx,dy2=a->y-a->by,sep=dist(dx2,dy2,0,0);
 if(sep<42&&!(a->wind>0&&a->kind==ERUPT)){a->x=a->bx+42*(sep>.01?dx2/sep:1);a->y=a->by+42*(sep>.01?dy2/sep:0);}
 walls(&a->x,&a->y,34);confine(&a->x,&a->y,207);
 if(a->phaseTime>0||a->open>0)return;
 if(a->wind>0){
  a->wind-=dt;if(a->wind<=0)landTrial(i);return;
 }
 a->wait-=dt;
 if(a->wait<=0){
  for(int k=0;k<PACK_MAX;k++)if(pack[k].hp&&pack[k].wind>0)return;
  aimTrial(i);return;
 }
 if(i!=3&&d>59&&a->fx<=0){
  float stride=dt*below[i].speed*(a->phase?1.3:1);
  // Circle to a clear angle between commitments.
  float turn=i==1?.86:i==5?-.72:i==0?1.12:.36;
  if(a->cycle%2)turn=-turn;
  float h=atan2f(v,u)+turn;
  u=cosf(h);v=sinf(h);
  float ox=a->bx,oy=a->by;
  a->bx-=u*stride;a->by-=v*stride;walls(&a->bx,&a->by,42);confine(&a->bx,&a->by,147);anchorBoss(i);
  a->advance=dist(ox,oy,a->bx,a->by);a->pace+=a->advance/7;
  if(a->advance>.05)a->facing=atan2f(a->by-oy,a->bx-ox);
 }
}
