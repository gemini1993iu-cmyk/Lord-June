// The nose bridge or visor centre is the camera anchor. Facing is recorded
// on the source painting. Expressions are lit and posed as a single piece.
typedef struct {int x,y,left;} Anchor;
static const Anchor anchor[countof(faces)]={
 [37]={232,86,0},[57]={148,55,0},[96]={235,88,0},[98]={200,92,1},
 [106]={199,93,0},[108]={214,103,0},
 [0]={400,185,0},
 [1]={198,156,0},
 [2]={197,68,0},
 [3]={199,113,0},
 [4]={184,74,0},
 [5]={207,57,0},
 [6]={220,64,0},
 [7]={158,86,0},
 [8]={176,102,0},
 [16]={246,77,0},
 [17]={249,115,0},
 [18]={243,151,0},
 [19]={227,94,0},
 [20]={175,115,0},
 [21]={185,70,0},
 [22]={226,101,0},
 [23]={234,81,0},
 [24]={214,82,0},
 [25]={154,84,0},
 [26]={187,93,1},
 [27]={150,75,0},
 [28]={230,86,0},
 [29]={209,67,0},
 [30]={209,135,0},
 [31]={207,148,0},
 [32]={217,91,0},
 [33]={225,90,1},
 [34]={286,74,0},
 [35]={181,64,0},
 [36]={146,104,1},
 [38]={147,69,0},
 [42]={174,105,0},
 [43]={197,97,0},
 [44]={136,127,0},
 [45]={104,118,0},
 [46]={156,51,0},
 [47]={213,74,0},
 [48]={127,85,0},
 [49]={168,76,0},
 [50]={131,74,0},
 [51]={146,52,0},
 [53]={154,75,0},
 [54]={133,89,0},
 [55]={135,39,0},
 [56]={95,132,0},
 [58]={175,44,1},
 [59]={166,141,0},
 [60]={182,124,0},
 [61]={170,105,0},
 [62]={167,114,1},
 [63]={184,90,0},
 [64]={215,77,1},
 [65]={414,137,0},
 [66]={261,84,0},
 [67]={148,97,1},
 [75]={208,100,0},
 [77]={195,156,0},
 [79]={166,87,0},
 [80]={153,111,0},
 [81]={142,100,0},
 [83]={237,116,1},
 [84]={165,93,1},
 [86]={182,51,0},
 [87]={193,71,0},
 [88]={211,54,0},
 [89]={191,140,0},
 [90]={175,128,0},
 [91]={178,87,0},
 [92]={168,98,0},
 [93]={189,116,0},
 [94]={243,63,0},
 [95]={173,62,0},
 [99]={253,78,1},
 [100]={194,87,0},
 [102]={173,128,0},
 [103]={204,60,0},
 [104]={197,64,0},
 [105]={228,53,0},
 [107]={249,116,0},
 [109]={224,70,0},
};
enum Feeling {LISTEN,STEEL,FLINCH,LOSS,TENDER,FURY,SHAME,FEAR,RELIEF,DOUBT,PLEA,FEELINGS};

// One shared clock for the line. The listener reacts a little later.
// Line reactions use the current cue. Breathing continues across replies.
#include "eyelids.h"
typedef struct {float angle,heat,drop,time;int mood,speaking;float lift,ribs;} Pose;
static const Pose playing[FEELINGS]={
 [LISTEN]={0,0,0}, [STEEL]={-.025f,0,-3}, [FLINCH]={-.046f,-.078f,-9},
 [LOSS]={.069f,-.075f,14}, [TENDER]={.028f,.055f,5}, [FURY]={.022f,.09f,-6},
 [SHAME]={.083f,-.055f,17}, [FEAR]={-.019f,-.087f,-5}, [RELIEF]={-.032f,.054f,8},
 [DOUBT]={-.042f,-.012f,1}, [PLEA]={-.036f,-.039f,-4}
};
static Pose cueActor(int feeling,float t,int speaking){
 Pose p=playing[feeling];
 p.mood=feeling;p.time=hi(t,0);p.speaking=speaking;
 float span=feeling==FLINCH?.22f:feeling==SHAME||feeling==LOSS?.88f:.48f;
 float beat=smooth((t-(speaking?0:.17f))/span);
 p.angle*=speaking?.54f+.46f*beat:.36f+.18f*beat;
 p.drop*=beat*(speaking?1:.4f);
 return p;
}
static float firstBlink(int id,Pose p){
 return (p.speaking?.74f:1.96f)+.041f*((id*31+p.mood*19)%27);
}
static float blinkAt(int id,Pose p){
 if(id&&!lids[id][0].rx)return 0;
 float t=p.time-firstBlink(id,p);
 if(t<0)return 0;
 // The two unequal intervals keep long reads from looking metronomic.
 float a=3.26f+.17f*(id%11),b=4.57f+.11f*((id+3*p.mood)%13);
 t=fmodf(t,a+b);
 if(t>=a)t-=a;
 float length=p.mood==SHAME||p.mood==LOSS?1.38f:p.mood==FEAR?.86f:1;
 t/=length;
 return smooth(t/.066f)*(1-smooth((t-.105f)/.119f));
}
// Extend the existing colour and grain from immediately above and below
// each lash. Keep the pupil fixed and let the upper lid travel farther.
typedef struct {Lid fit; Img src; Anchor pin;} Eyelid;
static Eyelid fitLid(int id,int side){
 return (Eyelid){lids[id][side],faces[id],anchor[id]};
}
static U lidSample(Eyelid eye,float x,float y){
 Img a=eye.src;
 float u=clamp(eye.pin.x+(x-100)*.5f,0,a.w-2);
 float v=clamp(eye.pin.y+(y-60)*.5f,0,a.h-2);
 U *c=&a.p[(int)v*a.w+(int)u];
 int k=(u-(int)u)*256;
 return mix(mix(c[0],c[1],k),mix(c[a.w],c[a.w+1],k),(v-(int)v)*256);
}
static U closeLid(U c,Eyelid eye,float x,float y,float amount){
 Lid e=eye.fit;
 if(!e.rx)return c;
 float q=(x-e.x)/(e.rx+1.f);
 if(fabsf(q)>=1.2f)return c;
 float centre=e.y+e.tilt*q,z=y-centre,arc=hi(0,1-q*q);
 float reach=sqrtf(arc)*(e.ry+1.3f);
 if(fabsf(z)>reach+3)return c;
 float seam=(e.ry*.40f+.7f)*arc;
 float upper=-reach-1,lower=reach+1;
 float lash=upper+(seam-upper)*amount;
 float mask=smooth((1.16f-fabsf(q))*3.0f)*smooth((z-upper+2.6f)*.25f)*smooth((lower-z+2.5f)*.26f);
 float k=smooth((z-upper)/(lower-upper));
 U top=mix(lidSample(eye,x-1.75f,centre+upper-1.7f),
           lidSample(eye,x+1.75f,centre+upper-1.7f),128);
 U base=mix(lidSample(eye,x-1.75f,centre+lower+1.5f),
            lidSample(eye,x+1.75f,centre+lower+1.5f),128);
 U skin=mix(top,base,clamp(.19f+.70f*k,0,1)*256);
 float shade=.97f+.056f*arc-.12f*smooth((z+4)/5);
 skin=tint(skin,shade+.035f,shade,shade-.025f);
 float cover=smooth((lash-z+2.1f)*.34f);
 cover=hi(cover,smooth((amount-.60f)*2.5f)*smooth((z-seam+2)/2));
 float edge=smooth((2.55f-fabsf(z-lash))*.39f);
 U ink=mix(tint(skin,.32f,.27f,.30f),0x291b1e,85);
 U line=mix(skin,ink,edge*(.63f+.26f*arc)*256);
 return mix(c,line,mask*hi(cover,edge)*smooth(amount*4)*256);
}
#include "expressions.h"
// One respiratory clock for June, independent of line resets and reading time.
// The shoulder seam leads the head by a tenth of a second. Let the air out
// more slowly than it comes in, with a brief rest between breaths.
static float lung(float t){
 float phase=.083f+t*.274f+.027f*sinf(t*1.13f)+.013f*sinf(t*.58f);
 float u=phase-floorf(phase);
 return u<.39f?smooth(u/.39f):1-smooth((u-.39f)/.58f);
}
static Pose juneMotion(Pose p,float clock){
 float strength=p.mood==FEAR||p.mood==FLINCH?1.16f:p.mood==LOSS?.88f:1;
 // A single intake or nod as a line lands, never a repeating head turn.
 float t=hi(0,p.time-(p.speaking?0:.14f));
 float beat=smooth(t/.29f)*(1-smooth((t-.29f)/.58f));
 float emphasis=clamp(-playing[p.mood].drop*.37f,-4,4);
 p.lift=strength*4.8f*lung(clock-.11f)+emphasis*beat*(p.speaking?1:.55f);
 p.ribs=strength*8.8f*lung(clock);
 return p;
}
static void perform(int id,int x0,int y0,float scale,int reverse,float light,Pose p){
 int pose=id?AT_REST:stanceFor(p);
 Img a=id?faces[id]:junePlate[pose];
 Anchor f=id?anchor[id]:juneFit[pose].pin;
 float blink=!id&&pose==HEAD_BOWED?0:blinkAt(id,p);
 Eyelid e0=id?fitLid(id,0):(Eyelid){{0},a,f},e1=fitLid(id,1);
 float direction=reverse?-1.f:1.f;
 float phase=p.time*(1.27f+.041f*(id%9))+.87f*(id%7);
 float inhale=smooth(.5f-.5f*cosf(phase))*smooth(p.time*2);

 for(int y=0;y<H;y++){
  float local=(y-y0)/scale;
  float dx,dy,u0,v0;
  if(!id){
   // Inverse-map a continuous sheet. The face and the hand touching it
   // move as a rigid unit. The cowl takes up the difference at the neck.
   float shoulder=pose==AT_CHIN?156:pose==HEAD_BOWED?98:116;
   float fold=smooth((local-shoulder)/92);
   float base=1-smooth((local-226)/hi(76,a.h-f.y-226));
   float rise=(p.lift+(p.ribs-p.lift)*fold)*base;
   float widen=.00235f*p.ribs*fold*base;
   dx=direction/(scale*(1+widen));dy=0;
   float centre=(333-f.x)*widen;
   u0=f.x+centre/(1+widen)-x0*dx;
   v0=f.y+local+rise;
  }else{
   float head=1-smooth((local-36)/29.f);
   float chest=smooth((local-44)/32.f)*(1-smooth((local-77)/74.f));
   float angle=p.angle*head*.74f;
   float co=cosf(angle)/scale,si=sinf(angle)/scale;
   dx=direction*co;dy=-direction*si;
   float ry=y-y0-p.drop*head*.57f+inhale*chest*1.6f;
   u0=f.x+ry*si-x0*dx-angle*48*head;
   v0=f.y+ry*co-x0*dy;
  }
  float s=light*(1.01f-.31f*smooth((y-290)/320.f));
  for(int x=0;x<W;x++){
   float u=u0+x*dx,v=v0+x*dy;
   if(u<0||u>=a.w-1||v<0||v>=a.h-1)continue;
   float ex=(u-f.x)*2+100,ey=(v-f.y)*2+60;
   int q=(int)v*a.w+(int)u,kx=(u-(int)u)*256,ky=(v-(int)v)*256;
   U *c=a.p+q;
   if(!((c[0]|c[1]|c[a.w]|c[a.w+1])>>24))continue;
   int alpha=((((c[0]>>24)*(256-kx)+(c[1]>>24)*kx)*(256-ky)+((c[a.w]>>24)*(256-kx)+(c[a.w+1]>>24)*kx)*ky)>>16);
   U color=mix(mix(c[0],c[1],kx),mix(c[a.w],c[a.w+1],kx),ky);
   if(!id&&blink&&ey>13&&ey<108){
    color=juneLid(color,e0,juneFit[pose].lids[0],u,v,blink);
    color=juneLid(color,e0,juneFit[pose].lids[1],u,v,blink);
   }else if(id&&blink&&ey>22&&ey<90){
    color=closeLid(color,e0,ex,ey,blink);
    color=closeLid(color,e1,ex,ey,blink);
   }
   if(id==6)color=raiderInk(color,light>.88f);
   float border=lo(u,a.w-1-u)*scale;
   if(border<55)alpha*=smooth(border/55);
   float hem=id?145:85;
   if((a.h-v)*scale<hem)alpha*=smooth((a.h-v)*scale/hem);
   float edge=1.f-.18f*smooth((x-650)/420.f);
   U lit=tint(color,s*edge*(1.04f+p.heat),s*edge,s*(.98f-p.heat));
   U *dst=&pix[y*W+x];*dst=mix(*dst,lit,alpha+1);
  }
 }
}

// One direction per line, no key-word guessing. A second acting cue is
// reserved for the listener. Set up recollections independently of the map.
static const unsigned char thoughts[]={
 LOSS,FEAR,PLEA,FURY,DOUBT,PLEA,SHAME,FEAR,FLINCH,FEAR,FURY,DOUBT,
 TENDER,LOSS,PLEA,FLINCH,FURY,STEEL,SHAME,FEAR,SHAME,DOUBT,FLINCH,FEAR,
 TENDER,FURY,FURY,DOUBT,LOSS,FEAR,STEEL,PLEA,FLINCH,SHAME,LOSS,TENDER,
 RELIEF,TENDER,LOSS,TENDER,FLINCH,FEAR,DOUBT,TENDER,LOSS,SHAME,PLEA,TENDER
};
// Resident, June answering, June listening. Cues are in ward order.
static const unsigned char villagers[][3]={
 {TENDER,LOSS,LISTEN}, // Odran
 {SHAME,DOUBT,FEAR}, // Mavren
 {STEEL,FEAR,DOUBT}, // Harl
 {STEEL,SHAME,FEAR}, // Tamra
 {LOSS,LOSS,LISTEN}, // Baro
 {FURY,PLEA,FEAR}, // Marel
 {FEAR,DOUBT,LISTEN}, // Varik
 {SHAME,DOUBT,LISTEN}, // Rolan
 {FLINCH,DOUBT,FLINCH}, // Yara
 {SHAME,FURY,DOUBT}, // Joren
 {FEAR,FLINCH,LISTEN}, // Korven
 {DOUBT,TENDER,DOUBT}, // Arda
 {DOUBT,FURY,DOUBT}, // Senrik
 {SHAME,PLEA,LISTEN}, // Enya
 {TENDER,LOSS,DOUBT}, // Iria
 {FEAR,STEEL,FEAR}, // Morven
 {DOUBT,FEAR,DOUBT}, // Vena
 {RELIEF,SHAME,DOUBT}, // Orek
 {FURY,FURY,FLINCH}, // Tovan
 {LOSS,TENDER,LOSS}, // Dran
 {FEAR,PLEA,FEAR}, // Ilva
 {LOSS,PLEA,LISTEN}, // Askel
 {STEEL,TENDER,DOUBT}, // Nara
 {SHAME,FURY,DOUBT}, // Lorik
 {FEAR,FLINCH,LISTEN}, // Dalen
 {PLEA,SHAME,LISTEN}, // Mira
 {SHAME,LOSS,FEAR}, // Anrik
 {STEEL,TENDER,LISTEN}, // Sovan
 {FEAR,SHAME,FLINCH}, // Neris
 {PLEA,LOSS,LISTEN}, // Olin
 {DOUBT,STEEL,DOUBT}, // Hadrik
 {FEAR,DOUBT,FEAR}, // Risan
 {STEEL,FEAR,DOUBT}, // Dara
 {SHAME,FLINCH,LISTEN}, // Venno
 {FURY,SHAME,FEAR}, // Rhela
 {FEAR,FLINCH,DOUBT}, // Tarin
 {LOSS,STEEL,LOSS}, // Ilar
 {FLINCH,FEAR,LISTEN}, // Ravan
 {SHAME,LOSS,FLINCH}, // Keld
 {DOUBT,SHAME,FEAR}, // Irna
 {FEAR,PLEA,FEAR}, // Vara
 {STEEL,PLEA,DOUBT}, // Korael
};
_Static_assert(countof(thoughts)==countof(traces)&&countof(villagers)==countof(ward),"Missing performance");
static int directionFor(int june,int speaks){
 if(menu==REFLECT){
  if(recall==0&&g.moth)return PLEA;
  if(recall==47&&g.soulLaw==2)return FEAR;
  if(recall==47&&g.soulLaw==3)return RELIEF;
  if(recall>=0)return thoughts[recall];
  if(personalCue>=0){
   static const int relic[]={FURY,SHAME,DOUBT,PLEA,STEEL,FEAR,FLINCH,FURY,DOUBT,SHAME,SHAME,TENDER,RELIEF};
   return relic[personalCue];
  }
  each(i,stoneThought)if(thought==stoneThought[i])return (int[]){LOSS,TENDER,FURY,SHAME,FLINCH,STEEL,SHAME,PLEA,DOUBT}[i];
  each(i,scrapThought)if(thought==scrapThought[i])return (i&1)?FLINCH:DOUBT;
  static const int depths[6][3]={{FEAR,LOSS,DOUBT},{FEAR,FURY,STEEL},{FLINCH,FEAR,SHAME},{DOUBT,LOSS,FURY},{FEAR,FURY,PLEA},{FLINCH,SHAME,FEAR}};
  each(i,deepThought)each(j,deepThought[i])if(thought==deepThought[i][j])return depths[i][j];
  return DOUBT;
 }
 if(menu==GATE_VOW)return choice?STEEL:g.moth?LOSS:FEAR;
 if(dialog==WARD_TALK)return villagers[visitor][june?(speaks?1:2):0];
 if(!speaks){
  if(dialog==90)return DOUBT;
  if(dialog==TOLL||dialog==706||dialog==709)return STEEL;
  if(dialog==601||dialog==607)return FEAR;
  if(dialog==703||dialog==710)return LOSS;
  if(dialog==MARA&&g.witness)return LOSS;
  if(dialog==KING&&g.mission)return STEEL;
  if(dialog==101||dialog==402||dialog==602||dialog==604)return FLINCH;
  if(dialog==CHIEF||dialog==603||dialog==704||dialog==401)return TENDER;
  if(dialog==701||dialog==WEIGH_PROOF)return DOUBT;
  return LISTEN;
 }
 switch(dialog){
 case 27:case 34:case 35:case 48:case 829:return FLINCH;
 case 28:case 31:case 33:case 49:return DOUBT;
 case 29:case 36:return SHAME;
 case 30:case 301:case 50:return TENDER;
 case 32:return FURY;
 case 90:case 91:case 401:case 603:case 702:return PLEA;
 case 93:case 16:case 104:case 203:case 404:case 608:return SHAME;
 case 92:case 402:case 601:case 607:case 703:case CAVE:return FEAR;
 case 101:case 302:case 303:case 604:case 605:case 840:return FLINCH;
 case KING:case CHIEF:
  if(g.soulLaw)return (int[]){LISTEN,LOSS,PLEA,RELIEF}[g.soulLaw];
  if(dialog==CHIEF)return g.mission==3?STEEL:FEAR;
  return g.mission?STEEL:SHAME;
 case MARA:return g.witness?LOSS:g.byreKey?FLINCH:PLEA;
 case TOLL:case 606:case 611:return FURY;
 case 102:return STEEL;
 case 701:return STEEL;
 case 708:return LOSS;
 case 709:case 706:return PLEA;
 case 710:return SHAME;
 case 711:return SHAME;
 case FARMER:case 17:return DOUBT;
 case 704:case 106:case 501:case 818:case 18:case ELSA:return TENDER;
 case 820:case 841:case RIGHT_NOTE:case OPEN_LOCK:case BOARD_WIN:return RELIEF;
 case 821:case WRONG_NOTE:case WRONG_LOCK:case BOARD_LOSS:return SHAME;
 case WEIGH_PROOF:
  if(g.jobs<15)return (int[]){PLEA,DOUBT,FURY,FEAR,SHAME,PLEA,FEAR,STEEL,LOSS,FURY,SHAME,FEAR,PLEA,LOSS,TENDER}[g.jobs];
  break;
 case REPORT_WORK:return g.jobs<15&&(g.judgements>>g.jobs&1)?SHAME:DOUBT;
 case NEXT_WORK:return g.jobs==15?RELIEF:TENDER;
 case CHECK_SEAL:case AT_PORTCULLIS:case GUARD:case 103:case 610:return STEEL;
 }
 if(atCounter()||trading())return TENDER;
 return june?LISTEN:STEEL;
}
static float stageTime(void){
 if(menu==REFLECT)return now-thoughtStart;
 if(menu==4)return now-feedStart;
 return menu?now:since;
}
static void actor(int id,int mid,int top,int tall,int reverse,float light){
 int emotion=directionFor(id==0,1);
 if(!id){
  if(dialog==91)emotion=FLINCH;
  if(dialog==92)emotion=FEAR;
  if(menu==5)emotion=readingId==47?(g.soulLaw==3?TENDER:LOSS):FEAR;
  if(g.finished&&menu!=5)emotion=g.finished==2?FEAR:g.soulLaw==3?RELIEF:LOSS;
 }
 if(!id){
  Pose p=cueActor(emotion,stageTime(),0);
  JuneFit frame=juneFit[stanceFor(p)];
  // Insert shots share the dialogue distance. Preserve the eye line
  // when pulling back, including the gate reflection and the quay.
  float scale=clamp(tall/724.f,.74f,.88f);
  int px=mid+(reverse?-1:1)*(frame.pin.x-333)*scale;
  int py=hi(20,top)+(frame.pin.y-frame.crown)*(tall/570.f);
  perform(0,px,py,scale,reverse,light,juneMotion(p,now));
  return;
 }
 Crop c=framing[id];Img a=faces[id];Anchor f=anchor[id];
 float scale=1000.f*tall/(c.extent*a.h);
 perform(id,mid+(reverse?-1:1)*(f.x-c.cx*.001f*a.w)*scale,
   top+(f.y-c.y*.001f*a.h)*scale,scale,reverse,light,cueActor(emotion,stageTime(),id==16));
}
// Screen pixels per source pixel at a two-person distance. Fit the
// actual crown of the head, including an allowance for the opening nod.
static const unsigned char hairline[110]={
 [75]=39,[77]=118,[79]=29,[80]=58,[81]=42,[83]=49,[84]=37,[86]=2,
 [87]=8,[88]=0,[89]=79,[90]=79,[91]=25,[92]=44,[93]=76,[94]=4,[95]=4,
 [96]=30,[98]=59,[99]=33,[100]=27,[102]=88,[103]=4,[104]=5,[105]=9,
 [106]=0,[107]=58,[108]=48,[109]=15
};
static float portraitScale(int id,int size){
 static const float ref[110]={
  [75]=2.55f,[77]=2.75f,[79]=2.98f,[80]=2.54f,[81]=2.81f,[83]=2.25f,
  [84]=2.68f,[86]=2.38f,[87]=2.95f,[88]=3.14f,[89]=2.58f,[90]=2.98f,
  [91]=2.48f,[92]=2.63f,[93]=2.83f,[94]=2.44f,[95]=2.5f,[96]=2.64f,
  [98]=2.21f,[99]=2.67f,[100]=2.52f,[102]=3.1f,[103]=3.05f,[104]=2.18f,
  [105]=2.5f,[106]=2.46f,[107]=2.09f,[108]=2.55f,[109]=2.57f
 };
 return ref[id]*clamp(size/560.f,.72f,1.35f);
}
// Size the face independently of the height of the cloak and raised arms.
// The hood is wider than a bare head. Calibrate each drawing at the brow.
static float juneDistance(int pose,int size,int eyes,int speaks){
 static const float fit[STANCES]={
  [AT_REST]=1,[AT_CHIN]=.98f,[AT_COLLAR]=1,[PALM_UP]=1.01f,
  [HEAD_BOWED]=.96f,[DEFYING]=.94f,[HALF_SMILE]=.97f,[PLEDGE]=.99f
 };
 float distance=speaks?clamp(.805f+(size-540)*.00028f,.78f,.86f)
                      :clamp(.745f+(size-510)*.00016f,.73f,.76f);
 JuneFit frame=juneFit[pose];
 return lo(distance*fit[pose],(eyes-24.f)/(frame.pin.y-frame.crown));
}
static void playerShot(int id,int x,int eyes,int size,int left,int speaks,int mood,float light){
 Anchor f=anchor[id];Img a=faces[id];
 float scale=id>=75?portraitScale(id,size):1000.f*size/(framing[id].extent*a.h);
 if(id>=75)scale=lo(scale,(eyes-6.f)/hi(20,f.y-hairline[id]));
 if(id==45)scale=lo(scale,3.16f);
 if(id==65)scale*=1.18f;
 if(id==16)scale=lo(scale,(eyes-19.f)/(f.y-16));
 Pose act=cueActor(mood,stageTime(),speaks);
 if(!id){
  int pose=stanceFor(act);
  if(pose==PALM_UP)eyes=lo(eyes,202);
  scale=juneDistance(pose,size,eyes,speaks);
  act=juneMotion(act,now);
 }
 if(f.left)act.angle*=-1;
 perform(id,x,eyes,scale,left^f.left,light,act);
}
static int memoryView(void){
 if(menu!=REFLECT||recall<0)return -1;
 static const signed char image[]={
  0,3,10,-1,-1,5,3,-1,1,-1,8,0,11,1,4,5,8,0,-1,7,11,2,-1,4,
  8,7,-1,0,-1,2,2,-1,10,7,1,5,4,11,4,9,0,6,-1,6,8,1,5,8
 };
 _Static_assert(countof(image)==countof(traces),"One setting per trace");
 return image[recall];
}
static void composeShot(int npc,int reverse){
 int memory=memoryView();
 if(memory>=0){
  Img a=mindscapes[memory];
  int sw=lo(a.w,a.h*W/H),sh=sw*H/W;
  sprite(a,0,0,W,H,(a.w-sw)/2,(a.h-sh)/2,sw,sh,0,0);
 }
 defocus();
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int fade=clamp(232-72*(sq((x-W*.50f)/(W*.5f))+sq((y-H*.33f)/(H*.6f))),100,230);
  pix[y*W+x]=mix(0x060a10,pix[y*W+x],fade);
 }
 int a=directionFor(!npc||reverse,1),b=directionFor(npc&&!reverse,0);
 int focus=a==LOSS||a==FLINCH||a==FEAR;
 int soft=a==TENDER||a==RELIEF;
 int right=npc?reverse:soft||a==SHAME;
 int centerX=right?753:399;
 if(!npc&&menu==REFLECT)centerX=right?743:428;
 int close=focus?731:soft?570:a==SHAME?638:530;
 if(!npc)close=focus?803:soft?667:705;
 if(dialog==90)close=590;
 // Some witnesses won't meet his eyes. Others speak in confidence or
 // stand at arm's length. Keep the reverse shot on the same axis.
 int alone=0,paired=0;
 // A seller addresses the customer across the counter. Keep the right
 // half of the frame clear for stock, orders and prices.
 if(atCounter()||trading()||menu==4||(dialog>=37&&dialog<=46)){
  alone=1;centerX=341;close=610;
 }else if(!reverse&&npc&&(dialog==FREE_TALK||dialog==WEIGH_PROOF||dialog==OFFER_WORK)){
  if(npc==27||npc==84||npc==95||npc==30||npc==29||npc==33){
   alone=1;centerX=390;close=621;
  }else {paired=1;centerX=335;close=554;}
 }
 if(dialog==WARD_TALK){
  switch(visitor){
  case 5:case 7:case 13:case 19:case 21:case 24:case 26:case 29:case 33:case 36:case 40:
   alone=!reverse;break;
  case 0:case 3:case 4:case 9:case 17:case 18:case 23:case 27:case 31:case 37:
   paired=1;break;
  }
  if(alone){centerX=470;close=729;}
  if(paired){centerX=reverse?799:318;close=530;}
  if(!reverse&&(npc==65||npc==63))close=535;
  if(!reverse&&npc==45){alone=1;centerX=395;close=605;}
  if(!reverse&&npc==55){alone=1;centerX=351;}
 }
 if(dialog==604||dialog==402||dialog==703||dialog==101||
   (dialog==KING&&g.soulLaw==1)){
  alone=1;centerX=482;close=782;
 }
 // Keep the principal face off the answer column and the listener
 // clear of June's raised hand when framing three-way responses.
 if(dialog==102||dialog==603||dialog==701||dialog==708){
  centerX=reverse?532:355;
  close=540;
 }
 // The king's sceptre occupies the far half of his painting.
 // Use a tighter reverse on June rather than growing it out of his hood.
 if(reverse&&npc==1){alone=1;centerX=420;}
 if(reverse&&dialog==603)centerX=445;
 if(!reverse&&npc==1&&!alone){centerX=252;close=627;}
 if(!reverse&&npc==2&&!alone)close=lo(close,541);
 int eyeY=a==SHAME||a==LOSS?253:focus?221:204;
 if(reverse||!npc)eyeY=hi(eyeY,218);
 if(!reverse&&npc==1&&!alone)eyeY=241;
 if(!reverse&&npc==45)eyeY=238;
 if(!reverse&&npc>=75)eyeY=hi(eyeY,245);
 if(!reverse&&(npc==33||npc==30||npc==32))eyeY=hi(eyeY,239);
 // Fire on the skin and cold spill on the other side of the frame.
 glow(centerX,193,355,soft?0xffbd6b:focus?0xb36843:0xf08c52,soft?91:49);
 glow(W-centerX,207,393,0x3977ac,focus?81:39);
 if(npc&&!alone){
  int side=reverse?npc:0;
  int size=focus?449:soft?489:662;
  int x=reverse?(focus?185:218):(dialog==90?910:893);
  if(paired){size=510;x=reverse?314:823;}
  if(reverse&&npc==2){size=508;x=152;}
  if(!reverse&&!paired&&dialog!=90){
   // Over the shoulder at the edge of the frame. Keep the light and
   // focus on the witness rather than repeating June's close-up.
   playerShot(0,933,227,500,1,0,b,.66f);
  }else playerShot(side,x,side?(focus?195:222):226,size,!reverse,0,b,paired?.90f:.78f);
 }
 playerShot(reverse?0:npc,centerX,eyeY,close,right,1,a,1.06f);
 fog(370,H-370,0x040508,243,0);
 fog(0,75,0x0b0b0f,89,1);
}
