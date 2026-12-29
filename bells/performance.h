// Registration in the *packed* paintings, before framing or reflection.
// Two pupils, lip centre, lip half-width, lip rise to the right. Zero means
// obscured, never paint eyes through a visor or teeth through a scarf.
typedef struct {int x,y,r,s,m,n,w,slope;} Features;
static const Features landmarks[]={
 [0]={201,117,228,119,206,147,11,1}, [1]={188,157,208,156,199,187,9,-1},
 [2]={180,67,215,69,203,103,13,0}, [3]={187,112,211,115,198,142,10,0},
 [4]={171,73,198,76,184,104,10,-1}, [5]={198,59,217,56,203,90,10,1},
 [6]={211,64,230,65,226,98,11,0}, [7]={147,86,170,87,158,111,8,0},
 [8]={160,102,192,102,176,141,12,0},
 [16]={237,77,256,78,241,107,9,-1}, [17]={236,114,263,116,250,144,11,0},
 [18]={230,152,256,150,242,185,11,0}, [19]={218,93,237,95,226,122,9,1},
 [20]={159,113,191,118}, [21]={176,70,195,70,185,101,10,-1},
 [22]={217,103,235,99,229,127,7,-1}, [23]={223,82,246,80,237,119,9,-2},
 [24]={203,77,226,88,202,107,10,4}, [25]={144,86,164,82,161,112,10,-3},
 [26]={176,94,198,93,186,125,10,0}, [27]={140,76,161,75,151,98,11,0},
 [28]={0,0,0,0,232,103,8,1}, [29]={196,67,223,67,207,93,10,0},
 [31]={199,150,215,146,204,179,8,1}, [33]={211,92,239,89,224,121,12,0},
 [34]={274,71,299,77}, [35]={171,64,191,65,175,92,9,0},
 [36]={133,103,159,106,142,134,10,0}, [37]={222,86,241,87,225,114,8,0},
 [38]={137,70,157,69,149,97,10,-1}, [39]={202,104,226,108,211,132,8,0},
 [40]={221,85,246,96},[41]={194,97,215,100,211,130,8,-2},
 [42]={160,105,188,105,177,137,12,0},[43]={185,96,210,99,195,136,11,1},
 [44]={136,127,0,0,130,156,7,1},[46]={148,52,165,51},
 [47]={203,73,223,76,208,97,9,1},[48]={118,85,137,85,126,113,9,0},
 [49]={156,76,180,76,166,105,9,0},[50]={125,75,138,73,135,99,7,0},
 [51]={137,52,156,52,144,75,9,0},[52]={122,79,0,0,123,102,6,1},
 [53]={147,76,161,74,157,100,7,0},[56]={95,132,0,0,109,151,7,0},
 [57]={140,55,156,55},[58]={168,43,183,46},
 [59]={152,139,180,144,161,172,11,2},[60]={169,124,195,125},
 [61]={156,104,184,106,171,136,10,1},[62]={153,114,182,114,169,147,11,0},
 [64]={204,77,226,78,215,106,11,0},[65]={402,134,422,137,407,161,10,2},
 [66]={261,84,0,0,270,116,7,2},[67]={132,97,164,97,144,127,11,1},
 [68]={182,92,213,90,199,124,12,0},[69]={229,117,263,117,244,155,12,0},
 [70]={181,68,202,75},
 [71]={258,67,0,0,261,97,9,0},[72]={198,75,227,81,208,119,11,3},
 [73]={203,61,233,62,219,95,10,0},[74]={164,155,189,159,173,192,9,0}
};
_Static_assert(countof(landmarks)==countof(faces)&&countof(framing)==countof(faces),"Register every painting");
enum Feeling {LISTEN,STEEL,FLINCH,LOSS,TENDER,FURY,SHAME,FEAR,RELIEF,DOUBT,PLEA,FEELINGS};
// Eyelid aperture, inside/outside brow lift, corner lift, parted lips,
// pitch, gaze, warmth. Negative aperture lets the lid shut fully.
typedef struct {float eye,in,out,smile,jaw,angle,look,heat;} Pose;
static const Pose playing[]={
 { .59, 1,  0,  .1, .1,-.01, .5,0},
 { .35,-1,1.3, -.7, .1,-.06,1.2,0},
 {1.01, 5,3.4,-1.2,2.9,-.10, .7,-.1},
 {-.15, 5,-1,-2.3, .4, .16,-.8,-.12},
 { .46, 3, .3, 2.4, .2, .08, .2,.08},
 { .47,-2,  2,-1.7,2.5, .04,1.6,.14},
 { .06, 2,  0,-1.3, .1, .19,-1.3,-.06},
 {1.02, 5,  2,-1.9,1.7,-.04, -.5,-.12},
 { .18,2.5, 1, 3.4, .6,-.08, .3,.07},
 { .48,1.8, 3,-.2, .1,-.07,  1,0},
 { .74, 5,-.7,-1.6,1.4,-.09, .9,-.04}
};
typedef struct {Pose p;float t,blink,breath;int feeling;} Acting;
static Acting cueActor(int id,int feeling,float t,int speaking){
 Pose p=playing[feeling];
 float breath=sinf(t*(feeling==FEAR?4.1f:2.5f)+id);
 float through=smooth((t-.04f)/.51f);
 // A brief inhale, then speech with a few rests. Hold the expression
 // when the line has finished. The listener never mouths the words.
 float syllable=.5f+.5f*sinf(22*t+1.3f*sinf(7.3f*t));
 float phrase=speaking?smooth(t/.2f)*(1-smooth((t-2.35f)/.55f)):0;
 p.jaw+=phrase*syllable*(.7f+.7f*sinf(5*t))*(feeling==LOSS?.4f:1.1f);
 p.angle*=.68f+.32f*through;
 // Catch a breath before a confession, then look down. Recognition
 // works the other way round. Keep each reaction visible from frame one.
 if(feeling==LOSS||feeling==SHAME){
  p.eye+=.52f*(1-smooth(t/.84f));
  p.angle-=.055f*(1-smooth(t/.84f));
 }else if(feeling==FLINCH||feeling==FEAR){
  p.eye-=.24f*(1-through);
  p.jaw*=.72f+.28f*through;
  p.in+=.68f*sinf(3*lo(t,1.04f));
 }else if(feeling==TENDER||feeling==RELIEF)p.smile*=.56f+.44f*through;
 else p.eye+=.14f*(1-through);
 p.look+=.67f*(1-smooth(fabsf(t-1.38f)/.35f));
 float blink=1-smooth(fabsf(fmodf(t+id*.73f,4.13f)-3.34f)/.116f);
 return (Acting){p,t,blink,breath,feeling};
}
// Draw the visible part of the eye under June's painted, lowered lashes.
// The lids occlude the iris and catchlight, including during a blink.
static U juneEye(U skin,float x,float y,float width,float open,float gaze){
 float h=x/width;
 y-=.33f*h;
 if(fabsf(h)>1.06f)return skin;
 float cap=hi(0,1-h*h),top=-open*4.6f*cap,bottom=.65f*cap;
 float a=smooth((1.06f-fabsf(h))*6);
 float edge=smooth((y-top+.55f)*1.6f)*smooth((bottom-y+.42f)*1.8f);
 float q=sq(x-gaze-.64f)+sq(y+1.45f);
 U white=mix(0x624039,0xead6be,171*smooth((y-top)/1.8f));
 U iris=mix(0x17222b,0x668282,222*smooth((y+3.4f)/3));
 iris=mix(iris,0x110f15,241*(1-smooth((q-1)/2.1f)));
 U c=mix(white,iris,256*(1-smooth((q-7.3f)/5)));
 c=mix(c,0xfff4d3,174*(1-smooth((sq(x-gaze+.42f)+sq(y+2.45f))/1.4f)));
 c=mix(skin,c,edge*256);
 c=mix(c,0x2c1819,222*(1-smooth(fabsf(y-top+.25f)/1.7f)));
 return mix(skin,c,256*a*smooth(open*5));
}
static float feather(float x){return smooth(1-fabsf(x));}
static void perform(int id,int mid,int top,int tall,int reverse,float light,Acting act){
 Img a=faces[id];Crop frame=framing[id];Features f=landmarks[id];Pose p=act.p;
 float scale=1000.f*tall/(frame.extent*a.h),sign=reverse?-1:1;
 float cy=a.h*.001f*frame.y,cx=a.w*.001f*frame.cx;
 // Tilt round the neck, easing out at the shoulders. Props stay planted.
 float anchor=f.y?f.y:cy+.24f*a.h;
 float aperture=hi(0,p.eye)*(1-act.blink);
 float width=id==0?1:clamp(f.r?(f.r-f.x)/26.f:f.w/10.f,.68f,1.2f);
 int keyLight=light>.88f;
 float inv=sign/scale;
 for(int y=0;y<H;y++){
  float base=cy+(y-top+act.breath*1.25f)/scale;
  float tilt=p.angle*(1-smooth((base-anchor-22)/68));
  float start=cx-mid*inv+(base-anchor-19)*tilt;
  float s=light*(1.01f-.32f*smooth((y-290)/320.f));
  if(base<-50||base>a.h+50)continue;
  int first=hi(0,mid-(reverse?a.w-cx+42:cx+42)*scale);
  int last=lo(W,mid+(reverse?cx+42:a.w-cx+42)*scale);
  for(int x=first;x<last;x++){
   float u=start+inv*x,v=base-tilt*(u-cx),vy=v;
   if(u<0||u>=a.w-1)continue;
   float ex=0,ey=0,mx=0,my=0,lip=0,open=0;
   int eye=0;
   if(f.y && fabsf(v-f.y)<31 && u>f.x-26 && u<(f.r?f.r:f.x)+26){
    eye=f.r&&u>(f.x+f.r)*.5f?2:1;
    ex=(u-(eye==1?f.x:f.r))/width;
    ey=(v-(eye==1?f.y:f.s))/width;
    float inner=clamp(.5f+ex*(eye==1?1:-1)*.043f,0,1);
    float lift=p.in*inner+p.out*(1-inner);
    if(act.feeling==DOUBT)lift+=eye==1?2:-2;
    float sx=feather(ex/19);
    vy+=lift*width*feather((ey+9+lift*.6f)/10.5f)*sx;
    if(id&&fabsf(ey)<5){
     float pin=1-smooth((fabsf(ex)-4)/6);
     vy+=clamp((.57f-aperture)*1.7f,-.38f,1.5f)*ey*feather(ey/5)*pin;
     u-=p.look*.54f*feather(ex/7)*feather(ey/4);
    }
   }
   if(f.w&&fabsf(v-f.n)<21&&fabsf(u-f.m)<2*f.w){
    mx=(u-f.m)/f.w;my=v-f.n-mx*f.slope;
    lip=p.smile*width*clamp(fabsf(mx)*1.35f,0,1)*feather((fabsf(mx)-.8f)/1.08f);
    open=p.jaw*width*hi(0,1-mx*mx);
    vy+=(lip-open*smooth((my+lip+.8f)/(open+1.5f)))*feather(my/16);
   }
   if(vy<0||vy>=a.h-1||u<0||u>=a.w-1)continue;
   int q=(int)vy*a.w+(int)u,kx=(u-(int)u)*256,ky=(vy-(int)vy)*256;
   U *c=a.p+q;
   if(!((c[0]|c[1]|c[a.w]|c[a.w+1])>>24))continue;
   int alpha=((((c[0]>>24)*(256-kx)+(c[1]>>24)*kx)*(256-ky)+((c[a.w]>>24)*(256-kx)+(c[a.w+1]>>24)*kx)*ky)>>16);
   U color=mix(mix(c[0],c[1],kx),mix(c[a.w],c[a.w+1],kx),ky);
   if(!id||id==6)color=inks(color,id,keyLight,u,vy);
   if(eye){
    if(!id)color=juneEye(color,ex,ey,eye==1?7.2f:5.35f,aperture,p.look);
    else if(act.blink>.01f||p.eye<0)
     color=mix(color,0x493132,172*hi(act.blink,p.eye<0?.82:0)*feather(ex/9)*feather(ey/2.75f));
    if(!id&&eye==1&&act.feeling==LOSS&&menu==REFLECT&&(recall==0||recall==13||recall==44)){
     float drop=clamp((act.t-.4f)*12,0,22),trail=ex+3-.05f*ey;
     if(ey>=1&&ey<=drop+1){
      color=mix(color,0x794c40,82*feather(trail/1.9f));
      color=mix(color,0xffefce,(64+156*feather((ey-drop)/1.3f))*feather((trail+.5f)/.92f));
     }
    }
   }
   if(open>.35f&&fabsf(my+lip-open*.5f)<open*.5f+.6f){
    float d=my+lip;
    U inside=act.feeling==FURY&&d<1.15f?0xd7b492:mix(0x1b0e15,0x703336,147*smooth(d/open));
    color=mix(color,inside,229*smooth(d+.4f)*smooth(open-d+.38f));
   }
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
 perform(id,mid,top,tall,reverse,light,cueActor(id,emotion,stageTime(),id==16));
}
// Tighten to the eyes on a shock. The eyes stay inside the frame even for
// tall headgear. Keep the two characters on opposite sides of the axis.
static void playerShot(int id,int x,int eyes,int size,int left,int speaks,int mood,float light){
 Crop f=framing[id];Img im=faces[id];Features a=landmarks[id];
 float t=stageTime(),scale=1000.f*size/(f.extent*im.h);
 int flip=left^(id==26||id==33||id==36||id==39||id==40||id==49||id==52||id==68||id==69);
 float eye=a.y?a.y:im.h*(f.y+f.extent*.32f)*.001f;
 float cx=a.r?.5f*(a.x+a.r):a.x?a.x:im.w*f.cx*.001f;
 int mid=x-(flip?-1:1)*(cx-im.w*f.cx*.001f)*scale;
 int top=eyes-(eye-im.h*.001f*f.y)*scale;
 // Inward tilt is relative to the other speaker, not the texture origin.
 Acting act=cueActor(id,mood,t,speaks);
 if(flip!=left)act.p.angle*=-1;
 perform(id,mid,top,size,flip,light,act);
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
 }
 if(dialog==604||dialog==402||dialog==703||dialog==101||
   (dialog==KING&&g.soulLaw==1)){
  alone=1;centerX=482;close=782;
 }
 if(dialog==102||dialog==603||dialog==701)centerX=642;
 int eyeY=a==SHAME||a==LOSS?253:focus?221:204;
 // Fire on the skin and cold spill on the other side of the frame.
 glow(centerX,193,355,soft?0xffbd6b:focus?0xb36843:0xf08c52,soft?91:49);
 glow(W-centerX,207,393,0x3977ac,focus?81:39);
 if(npc&&!alone){
  int side=reverse?npc:0;
  int size=focus?449:soft?489:662;
  int x=reverse?(focus?174:194):(focus?939:965);
  if(paired){size=510;x=reverse?314:823;}
  playerShot(side,x,focus?195:222,size,!reverse,0,b,paired?.90f:.71f);
 }
 playerShot(reverse?0:npc,centerX,eyeY,close,right,1,a,1.06f);
 fog(370,H-370,0x040508,243,0);
 fog(0,75,0x0b0b0f,89,1);
}
