// The nose bridge or visor centre is the camera anchor. Facing is recorded
// on the source painting. Expressions are lit and posed as a single piece.
typedef struct {int x,y,left;} Anchor;
static const Anchor anchor[countof(faces)]={
 [37]={232,86,0},[57]={148,55,0},[96]={160,131,0},[98]={161,124,0},
 [106]={184,133,0},[108]={169,117,0},
 [0]={214,118,0},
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
 [65]={393,94,0},
 [66]={261,84,0},
 [67]={148,97,1},
 [75]={180,140,0},
 [77]={122,140,1},
 [79]={148,132,0},
 [80]={104,132,1},
 [81]={210,142,0},
 [83]={192,140,0},
 [84]={184,152,0},
 [86]={154,104,1},
 [87]={158,88,1},
 [88]={164,98,0},
 [89]={122,92,1},
 [90]={186,138,0},
 [91]={162,140,0},
 [92]={168,140,1},
 [93]={164,164,0},
 [94]={156,118,1},
 [95]={166,106,1},
 [99]={162,116,0},
 [100]={156,152,1},
 [102]={158,136,1},
 [103]={158,116,0},
 [104]={158,124,1},
 [105]={108,122,1},
 [107]={162,112,1},
 [109]={162,132,1},
};
enum Feeling {LISTEN,STEEL,FLINCH,LOSS,TENDER,FURY,SHAME,FEAR,RELIEF,DOUBT,PLEA,FEELINGS};

// Pitch in radians, colour temperature and a small vertical settling motion.
// A held line is a still painting. No feature-specific deformation, talking
// loop, random gaze, generated eyeballs or blinks painted across a helmet.
typedef struct {float angle,heat,drop;} Pose;
static const Pose playing[FEELINGS]={
 [LISTEN]={0,0,0}, [STEEL]={-.025f,0,-3}, [FLINCH]={-.046f,-.078f,-9},
 [LOSS]={.069f,-.102f,14}, [TENDER]={.028f,.075f,5}, [FURY]={.022f,.12f,-6},
 [SHAME]={.083f,-.055f,17}, [FEAR]={-.019f,-.119f,-5}, [RELIEF]={-.032f,.064f,8},
 [DOUBT]={-.042f,-.012f,1}, [PLEA]={-.036f,-.039f,-4}
};
static Pose cueActor(int feeling,float t,int speaking){
 Pose p=playing[feeling];
 float span=feeling==FLINCH?.22f:feeling==SHAME||feeling==LOSS?.88f:.48f;
 float beat=smooth((t-(speaking?0:.12f))/span);
 p.angle*=speaking?.54f+.46f*beat:.36f+.18f*beat;
 p.drop*=beat*(speaking?1:.4f);
 return p;
}
static void perform(int id,int x0,int y0,float scale,int reverse,float light,Pose p){
 Img a=faces[id];Anchor f=anchor[id];
 float co=cosf(p.angle)/scale,si=sinf(p.angle)/scale;
 float dx=reverse?-co:co,dy=reverse?si:-si;
 // Rotate and sample the whole original painting only once. All facial
 // features stay in their painted positions, including in reverse shots.
 for(int y=0;y<H;y++){
  float ry=y-y0-p.drop;
  float u0=f.x+ry*si-x0*dx,v0=f.y+ry*co-x0*dy;
  float s=light*(1.01f-.31f*smooth((y-290)/320.f));
  for(int x=0;x<W;x++){
   float u=u0+x*dx,v=v0+x*dy;
   if(u<0||u>=a.w-1||v<0||v>=a.h-1)continue;
   int q=(int)v*a.w+(int)u,kx=(u-(int)u)*256,ky=(v-(int)v)*256;
   U *c=a.p+q;
   if(!((c[0]|c[1]|c[a.w]|c[a.w+1])>>24))continue;
   int alpha=((((c[0]>>24)*(256-kx)+(c[1]>>24)*kx)*(256-ky)+((c[a.w]>>24)*(256-kx)+(c[a.w+1]>>24)*kx)*ky)>>16);
   U color=mix(mix(c[0],c[1],kx),mix(c[a.w],c[a.w+1],kx),ky);
   if(!id||id==6)color=inks(color,id,light>.88f,u,v);
   // Let the edges of short busts vanish into the unlit foreground.
   float border=lo(u,a.w-1-u)*scale;
   if(border<55)alpha*=smooth(border/55);
   if((a.h-v)*scale<145)alpha*=smooth((a.h-v)*scale/145.f);
   float edge=1.f-.18f*smooth((x-650)/420.f);
   U lit=tint(color,s*edge*(1.08f+p.heat),s*edge,s*(.95f-p.heat));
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
static const unsigned char villagers[][2]={
 {TENDER,LOSS},{SHAME,DOUBT},{STEEL,FEAR},{STEEL,SHAME},{LOSS,TENDER},{FURY,FEAR},
 {FEAR,DOUBT},{SHAME,STEEL},{FLINCH,PLEA},{SHAME,FURY},{FEAR,FLINCH},{DOUBT,FEAR},
 {DOUBT,STEEL},{SHAME,PLEA},{TENDER,LOSS},{FEAR,FLINCH},{DOUBT,FEAR},{RELIEF,SHAME},
 {FURY,DOUBT},{LOSS,TENDER},{FEAR,DOUBT},{LOSS,PLEA},{STEEL,DOUBT},{SHAME,FURY},
 {FEAR,FLINCH},{PLEA,SHAME},{SHAME,FURY},{STEEL,TENDER},{FEAR,SHAME},{PLEA,LOSS},
 {DOUBT,STEEL},{FEAR,DOUBT},{STEEL,FEAR},{SHAME,FLINCH},{FURY,SHAME},{FEAR,FLINCH},
 {LOSS,TENDER},{FLINCH,FEAR},{SHAME,LOSS},{DOUBT,SHAME},{FEAR,PLEA},{STEEL,DOUBT}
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
 if(dialog==WARD_TALK)return villagers[visitor][june];
 if(!speaks){
  if(dialog==90)return DOUBT;
  if(dialog==101||dialog==402||dialog==602||dialog==604)return FLINCH;
  if(dialog==CHIEF||dialog==603||dialog==704||dialog==401)return TENDER;
  if(dialog==TOLL||dialog==701||dialog==WEIGH_PROOF)return DOUBT;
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
 case 701:case 102:case FARMER:case 17:return DOUBT;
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
 return menu==REFLECT?now-thoughtStart:since;
}
static void actor(int id,int mid,int top,int tall,int reverse,float light){
 int emotion=directionFor(id==0,1);
 if(!id){
  if(dialog==91||dialog==92||dialog==WARD_TALK)emotion=FLINCH;
  if(menu==5)emotion=readingId==47?(g.soulLaw==3?TENDER:LOSS):FEAR;
  if(g.finished)emotion=g.finished==2?FEAR:g.soulLaw==3?RELIEF:LOSS;
 }
 Crop c=framing[id];Img a=faces[id];Anchor f=anchor[id];
 float scale=1000.f*tall/(c.extent*a.h);
 perform(id,mid+(reverse?-1:1)*(f.x-c.cx*.001f*a.w)*scale,
   top+(f.y-c.y*.001f*a.h)*scale,scale,reverse,light,cueActor(emotion,stageTime(),id==16));
}
static void playerShot(int id,int x,int eyes,int size,int left,int speaks,int mood,float light){
 Anchor f=anchor[id];Img a=faces[id];
 float scale=id>=75?clamp(1.95f+(size-530)*.0018f,1.78f,2.46f):1000.f*size/(framing[id].extent*a.h);
 // Leave room for the top of the head, particularly on square busts.
 if(id>=75){
  int hairline=(id==100||id==93)?15:id==84?21:29;
  scale=lo(scale,(eyes-4.f)/hi(35,f.y-hairline));
 }
 if(id==45)scale=lo(scale,3.16f);
 Pose act=cueActor(mood,stageTime(),speaks);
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
 if(dialog==90)close=697;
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
  if(paired){centerX=reverse?813:318;close=530;}
  if(!reverse&&(npc==65||npc==63))close=517;
  if(!reverse&&npc==45){alone=1;centerX=395;close=605;}
  if(!reverse&&npc==55){alone=1;centerX=351;}
 }
 if(dialog==604||dialog==402||dialog==703||dialog==101||
   (dialog==KING&&g.soulLaw==1)){
  alone=1;centerX=482;close=782;
 }
 if(dialog==102||dialog==603||dialog==701)centerX=642;
 int eyeY=a==SHAME||a==LOSS?253:focus?221:204;
 if(!reverse&&npc==45)eyeY=238;
 if(!reverse&&npc>=75)eyeY=hi(eyeY,245);
 if(!reverse&&(npc==33||npc==30||npc==32))eyeY=hi(eyeY,239);
 // Fire on the skin and cold spill on the other side of the frame.
 glow(centerX,193,355,soft?0xffbd6b:focus?0xb36843:0xf08c52,soft?91:49);
 glow(W-centerX,207,393,0x3977ac,focus?81:39);
 if(npc&&!alone){
  int side=reverse?npc:0;
  int size=focus?449:soft?489:662;
  int x=reverse?(focus?174:194):(focus?939:965);
  if(paired){size=510;x=reverse?314:823;}
  if(!reverse&&!paired&&dialog!=90){
   // Over the shoulder at the edge of the frame. Keep the light and
   // focus on the witness rather than repeating June's close-up.
   playerShot(0,994,219,664,1,0,b,.52f);
  }else playerShot(side,x,focus?195:222,size,!reverse,0,b,paired?.90f:.71f);
 }
 playerShot(reverse?0:npc,centerX,eyeY,close,right,1,a,1.06f);
 fog(370,H-370,0x040508,243,0);
 fog(0,75,0x0b0b0f,89,1);
}
