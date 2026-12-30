#include <errno.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
extern unsigned char pack_data[];
#endif
typedef uint8_t byte;
typedef uint32_t U;
typedef struct{int w,h;U *p;} Img;
typedef struct{char name[24];U size;byte data[];} Asset;
extern byte *stbi_load_from_memory(byte*,int,int*,int*,int*,int);
extern int stb_vorbis_decode_memory(byte*,int,int*,int*,short**);
#define W 1152
#define H 648
#define PI 3.14159265f
#define INK 0x0c1720
#define GOLD 0xf4ca83
#define MILK 0xfff0d6
#define MINT 0x83ebcc
#define countof(a) (sizeof(a)/sizeof(*(a)))
#define each(i,a) for(int i=0;i<(int)countof(a);i++)
static U pix[W*H],roomPixels[1792*1216],*targetPixels=pix;
static int rw=W,rh=H;
static Asset *assets;
static double now,age;
static float dt;
static int quit,muted,fs,volume[3]={4,4,4};
static float lo(float a,float b){return a<b?a:b;}
static float hi(float a,float b){return a>b?a:b;}
static float clamp(float a,float b,float c){return hi(b,lo(a,c));}
static float smooth(float a){a=clamp(a,0,1);return a*a*(3-2*a);}
static float sq(float x){return x*x;}
static float dist(float x,float y,float u,float v){return sqrtf(sq(x-u)+sq(y-v));}
static Asset *get(const char *name){
 for(Asset*p=assets;p->name[0];p=(Asset*)(p->data+((p->size+3)&~3)))if(!strcmp(p->name,name))return p;
 fprintf(stderr,"Missing asset %s\n",name);exit(2);
}
static Img load(char*name){
 Asset*g=get(name);Img im;int k;im.p=(U*)stbi_load_from_memory(g->data,g->size,&im.w,&im.h,&k,4);
 if(!im.p)exit(2);
 for(int i=0;i<im.w*im.h;i++){U c=im.p[i];im.p[i]=(c&0xff00ff00u)|((c>>16)&255)|((c&255)<<16);}
 return im;
}
// Trade icons include a painted drop shadow. Strip the detached black
// pixels for the smaller, moving equipment layers only.
static Img gearCut(Img a){
 Img out={a.w,a.h,calloc(a.w*a.h,sizeof(U))};
 if(!out.p)exit(2);
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  int k=y*a.w+x;
  if(!(a.p[k]>>24))continue;
  int keep=0;
  for(int v=-1;v<=1;v++)for(int u=-1;u<=1;u++){
   if((unsigned)(x+u)>=a.w||(unsigned)(y+v)>=a.h)continue;
   U c=a.p[k+v*a.w+u];if(c>>24&&(c&0xffffff)>0x080808)keep=1;
  }
  if(keep)out.p[k]=a.p[k];
 }
 return out;
}
static Img worn[75];
static void loadPrints(void);
#include "goods.h"
static Img lots[countof(goods)],coins[3];
#include "life.h"
static Img animals[countof(life)];
static Img morada,trainer,raider,tempered,mounts[72],icons[75],exhibit[20],relic[13],codex,vellum,mariner,stones,tokens,depth[42],fiends,deeps,rings[6],charts[6],hunters[12],pillars;
// A single per-actor depth test covers clothes, both hands and weapons.
static int foot,depthX,depthY,behind;
static Img occlusion;
static float bearing,received;
static Img fonts[25],mantle,garb,people,steel,maps[42],masks[42];
static byte *widths[25];
static inline U mix(U a,U b,int k){
 U s=256-k;
 return ((((a&0xff00ff)*s+(b&0xff00ff)*k)>>8)&0xff00ff)|((((a&0xff00)*s+(b&0xff00)*k)>>8)&0xff00);
}
static inline U rgb(float r,float g,float b){return ((U)clamp(r,0,255)<<16)|((U)clamp(g,0,255)<<8)|(U)clamp(b,0,255);}
static inline U tint(U c,float r,float g,float b){return rgb((c>>16&255)*r,(c>>8&255)*g,(c&255)*b);}
static inline void dot(int x,int y,U c){if((unsigned)x<rw&&(unsigned)y<rh)targetPixels[x+y*rw]=c;}
static void box(int x,int y,int w,int h,U c,int a){
 int x1=lo(x+w,rw),y1=lo(y+h,rh);x=hi(x,0);y=hi(y,0);
 for(int j=y;j<y1;j++){U*p=targetPixels+j*rw;
 if(a>=255){for(int i=x;i<x1;i++)p[i]=c;}
 else for(int i=x;i<x1;i++)p[i]=mix(p[i],c,a);}
}
static void rect(int x,int y,int w,int h,U c){box(x,y,w,h,c,256);}
static void line(int x,int y,int u,int v,U c,int w){
 int n=hi(abs(u-x),abs(v-y));if(!n)n=1;
 for(int i=0;i<=n;i++)rect(x+(u-x)*i/n-w/2,y+(v-y)*i/n-w/2,w,w,c);
}
static void oval(int x,int y,int w,int h,U c,int a){
 if(h<1||w<1)return;
 for(int j=-h;j<=h;j++){int t=w*sqrtf(1-(float)j*j/(h*h));box(x-t,y+j,2*t+1,1,c,a);}
}
static void diamond(int x,int y,int s,U c){
 for(int j=-s;j<=s;j++)rect(x-s+abs(j),y+j,(s-abs(j))*2+1,1,c);
}
static void sparkle(int x,int y,int w,U c){if(w<1)return;rect(x-w,y,2*w+1,1,c);rect(x,y-w,1,w*2+1,c);diamond(x,y,w/3,c);}
static void glow(int x,int y,int r,U c,int a){
 if(!r)return;
 for(int j=hi(0,y-r);j<lo(rh,y+r);j++)for(int i=hi(0,x-r);i<lo(rw,x+r);i++){
 int d=(i-x)*(i-x)+(j-y)*(j-y);if(d>=r*r)continue;
 int l=a*sq(1-d/(float)(r*r));U*p=targetPixels+j*rw+i;
 *p=rgb((*p>>16&255)+((c>>16&255)*l>>8),(*p>>8&255)+((c>>8&255)*l>>8),(*p&255)+((c&255)*l>>8));
 }}
static void sprite(Img im,int x,int y,int w,int h,int u,int v,int sw,int sh,int flip,U color){
 #ifdef CHECK_ATLAS
 if(!im.p||u<0||v<0||u+sw>im.w||v+sh>im.h||sw<=0||sh<=0){
  fprintf(stderr,"Sprite source %d,%d %dx%d outside %dx%d\n",u,v,sw,sh,im.w,im.h);abort();
 }
#endif
 for(int j=hi(0,-y);j<lo(h,rh-y);j++){
 U *q=im.p+(v+(j*sh)/h)*im.w+u,*p=targetPixels+(j+y)*rw;
 for(int i=hi(0,-x);i<lo(w,rw-x);i++){
 U b=q[((flip?w-1-i:i)*sw)/w],a=b>>24;if(!a)continue;if(color)b=color;
 if(foot&&occlusion.p){
  int sx=depthX+(i+x)/2,sy=depthY+(j+y)/2;
  if((unsigned)sx>=occlusion.w||(unsigned)sy>=occlusion.h)continue;
  if((occlusion.p[sy*occlusion.w+sx]&65535)>foot){
   if(!behind)continue;
   // Keep the player legible through a nearer column without losing depth.
   a=a*116/255;
  }
 }
 if(rw==256&&rh==256){
  // Source-over into June's transparent equipment composite. Resolve
  // only once against the floor, including partially covered fringes.
  U old=p[i+x],outA=a+((old>>24)*(255-a)+127)/255;
  p[i+x]=(outA<<24)|mix(old,b,256*a/outA);
 }else p[i+x]=a==255?b:mix(p[i+x],b,a);
 }}}
static int len(int f,const char*s){int w=0;for(;*s&&*s!='\n';s++)if((unsigned)(*s-32)<96)w+=widths[f][*s-32];return w;}
static void text(int f,int x,int y,const char*s,U c){
 int h=fonts[f].h/6;
 for(;*s&&*s!='\n';s++){
 int j=(int)*s-32;if((unsigned)j>=96)continue;
 if(j)sprite(fonts[f],x-(f==24?9:3),y-h/2,h,h,(j%16)*h,(j/16)*h,h,h,0,c);
 x+=widths[f][j];}}
static void center(int f,int x,int y,const char*s,U c){text(f,x-len(f,s)/2,y,s,c);}
static void title(int f,int x,int y,const char*s,U c){center(f,x+2,y+3,s,0x180e20);center(f,x,y,s,c);}
static void fog(int y,int h,U c,int a,int reverse){
 for(int j=0;j<h;j++)box(0,y+j,W,1,c,a*smooth((reverse?h-j:j)/(float)h));
}
#define SOUNDS 163
static int room,woodEcho;
typedef struct{short*p;int n,ch;} Clip;
typedef struct{int id,pos;float v,target;int loop;float pan,speed,sub,lowL,lowR;int end;float from,goal;int span,remaining;} Voice;
static Clip clips[SOUNDS+49];static Voice voices[24];
static Voice *soundAt(int id,float v,float pan){static int next=5;Voice *out=voices+next++;*out=(Voice){id,0,v,v,0,pan};if(next>=24)next=5;return out;}
static void sound(int id,float v){soundAt(id,v,0);}
static void loop(int i,int id,float v){
 // Two voices per bus let the old room ring out under the next cue.
 Voice *a=voices+i,*b=voices+i+2;
 if((b->loop&&b->id==id)||(!(a->loop&&a->id==id)&&a->v>b->v)){
  Voice *tmp=a;a=b;b=tmp;
 }
 b->target=0;
 if(a->id!=id||!a->loop||(!a->v&&!a->target))*a=(Voice){id,0,0,v,1};
 else a->target=v;
}
#include "soundtrack.h"
_Static_assert(countof(clips)==SOUNDS+CUES,"Music table size");
static short headroom(float f){
 float u=fabsf(f);
 if(u<24000)return (short)f;
 return (short)copysignf(24000+8400*(u-24000)/(8400+u-24000),f);
}
// Four damped delay lines with a lossless scattering matrix before
// attenuation. Only foley enters the cave return. Never feed music back.
static float caveSend,caveTail;
static void echoes(float *l,float *r,float send){
 static float tap[4][2131],mem[4];static int pos[4],remaining;
 static const int delay[]={719,1103,1657,2131};
 if(caveSend)remaining=60000;
 if(remaining<=0)return;
 remaining--;
 float sum=0;
 for(int k=0;k<4;k++){mem[k]+=.41f*(tap[k][pos[k]]-mem[k]);sum+=mem[k]*.5;}
 for(int k=0;k<4;k++){
  tap[k][pos[k]]=send*caveSend+(sum-mem[k])*caveTail;
  if(++pos[k]==delay[k])pos[k]=0;
 }
 *l+=.65*(mem[0]-mem[2]);*r+=.65*(mem[1]-mem[3]);
}
static void audio(short*out,int n){
 // Keep the score dry. Measure the loudest side of the effects bus so
 // reducing a burst never moves a sound across the stereo field.
 static float delay[2][4391],envelope,trim=1; static int phase;
 for(int i=0;i<n;i++){
 float l=0,r=0,send=0,musicL=0,musicR=0,bedL=0,bedR=0,bursts=0;
 each(j,voices){Voice*s=voices+j;if(!s->target&&!s->v)continue;
 // The virtual playlist has no clip index and never enters an effects send.
 if(s->id==PLAYLIST_ID){
  float a,b,gain=scoreGain(s);queueFrame(&a,&b);
  musicL+=a*gain;musicR+=b*gain;continue;
 }
 Clip c=clips[s->id];if(!c.n)continue;
 if(s->end)c.n=lo(c.n,s->end);
 if(s->pos>=c.n){if(!s->loop){s->v=s->target=0;continue;}s->pos=0;}
 if(s->loop&&playlist.count&&(j==0||j==2))scoreGain(s);
 else if(s->loop)s->v+=clamp(s->target-s->v,j%2?-.000020:-.000025,j%2?.000016:.000024);
 if(!s->loop&&s->id>=139&&!s->target)s->v=hi(0,s->v-.000022f);
 float vol=s->v*.25f*volume[j==4||(s->id>=139&&s->id<146)?1:j<4?j%2:2];int u=s->pos*c.ch;
 float v=c.p[u],w=c.p[u+c.ch-1];
 if(s->speed){
  if(s->pos+1<c.n){v+=s->sub*(c.p[u+c.ch]-v);w+=s->sub*(c.p[u+2*c.ch-1]-w);}
  s->sub+=s->speed;int advance=(int)s->sub;s->pos+=advance;s->sub-=advance;
 }else s->pos++;
 // De-click the ends of short samples. Leave enough attack for steel.
 if(s->loop&&(s->id<126||s->id>=SOUNDS))vol*=smooth(lo(s->pos,c.n-s->pos)/480.f);
 else if(!s->loop)vol*=clamp(lo(s->pos/30.f,(c.n-s->pos)/(s->end?3200.f:96.f)),0,1);
 // The older steel, paper and chime recordings carry spikes near
 // Nyquist. Roll those off before their attack reaches the room sends.
 int bright=s->id==10||s->id==11||s->id==12||s->id==13||s->id==15||
            s->id==41||s->id==46||s->id==47;
 if(bright||j==1||j==3||j==4||(s->id>=152&&s->id<SOUNDS)){
  float k=s->id==158?.091f:bright?.29f:j==4?.64f:s->id==5||s->id==70?.44f:.32f;
  s->lowL+=k*(v-s->lowL);s->lowR+=k*(w-s->lowR);
  v=s->lowL;w=s->lowR;
 }
 float pan=s->pan?s->pan:c.ch==2?0:(j==1||j==3)?.12f:(s->id%2?.15f:-.15f);
 float left=v*vol*(1-pan),right=w*vol*(1+pan);
 if(j==0||j==2){musicL+=left;musicR+=right;continue;}
 if(j<5||(s->id>=139&&s->id<146)){bedL+=left;bedR+=right;continue;}
 // Count overlapping attacks, including a taper as each tail dies out.
 bursts+=lo(1,vol*3)*smooth(lo(s->pos,2400-s->pos)/240.f);
 send+=(v+w)*vol*.5f;
 l+=left;r+=right;
 }
 echoes(&l,&r,send);
 float dl=delay[0][phase],dr=delay[1][(phase+1104)%4391];
 delay[0][phase]=r+dr*.27;delay[1][phase]=l+dl*.3;phase=(phase+1)%4391;
 l+=dl*(room?.109:woodEcho?.154:.029);r+=dr*(room?.124:woodEcho?.126:.032);
 // Trim dense combat clusters before their peaks stack. Fast attack,
 // ~160 ms release at 24 kHz. Quiet isolated steps retain their dynamics.
 float peak=hi(fabsf(l),fabsf(r));
 envelope=hi(peak,envelope*.99974f);
 float target=.72f/sqrtf(hi(1,1+.62f*(bursts-1)));
 if(envelope>6400)target=lo(target,.72f*sqrtf(6400/envelope));
 trim+=(target-trim)*(target<trim?.067f:.0007f);
 float gain=trim;
 // Soft knee on the very first transient, before the envelope settles.
 float edge=peak*gain;
 if(edge>8400)gain=(8400+4100*(edge-8400)/(4100+edge-8400))/peak;
 l=musicL+.72f*bedL+l*gain;r=musicR+.72f*bedR+r*gain;
 out[i*2]=muted?0:headroom(l);out[i*2+1]=muted?0:headroom(r);
 }}

#include "cast.h"
#include "portrait.h"
#include "undertow.h"

enum { REACH=40, HALL=41, GUILD_TRADE=30, TROPHY_BAG=31 };
static int underground(int z){return z>=34&&z<40;}
static int wilds(int z){return z==1||z==3||z==REACH;}
#include "landscape.h"
static void forgeGate(void);
static void init(){
#ifndef _WIN32
 FILE*f=fopen("june.pak","rb");fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);assets=malloc(n);fread(assets,1,n,f);fclose(f);
#else
 assets=(Asset*)pack_data;
 loadScore();
#endif
 char b[64];for(int i=0;i<7;i++){sprintf(b,"font%d.png",i);fonts[i]=load(b);sprintf(b,"font%d.dat",i);widths[i]=get(b)->data;}

 for(int i=9;i<25;i++){sprintf(b,"font%d.png",i);fonts[i]=load(b);sprintf(b,"font%d.dat",i);widths[i]=get(b)->data;}
 each(i,lots){sprintf(b,"good%03d.png",i);lots[i]=load(b);}
 each(i,coins){sprintf(b,"coin%d.png",i);coins[i]=load(b);}
 each(i,relic){sprintf(b,"relic%d.png",i);relic[i]=load(b);}
 each(i,exhibit){sprintf(b,"ex%d.png",i);exhibit[i]=load(b);}
 morada=load("morada.png");mantle=load("mantle.png");pillars=load("pillars.png");
 each(j,hunters){char file[25];sprintf(file,"hunt%d.png",j);hunters[j]=load(file);}
 for(int j=0;j<6;j++){char name[30];sprintf(name,"ring%d.png",j);rings[j]=load(name);sprintf(name,"chart%d.png",j);charts[j]=load(name);}
 fiends=load("bestiary.png");deeps=load("deeps.png");stones=load("stones.png");tokens=load("tokens.png");codex=load("codex.png");vellum=load("vellum.png");mariner=load("mariner.png");
 for(int i=0;i<REACH;i++)if(i!=3){sprintf(b,"depth%d.png",i);depth[i]=load(b);}
 for(int i=7;i<=8;i++){int j=i==7?1:6;fonts[i]=fonts[j];widths[i]=widths[j];}
 each(i,animals){sprintf(b,"life%d.png",i);animals[i]=load(b);}
 each(i,icons){sprintf(b,"icon%d.png",i);icons[i]=load(b);}trainer=load("trainer.png");raider=load("raider.png");tempered=load("tempered.png");
 int handles[]={1,7,12,13,14,15,16,17,18,19,20,21,27,28,35,36,42,43,44,45,46,47,59,60,61,62,63,64};
 each(i,handles){sprintf(b,"grip%d.png",handles[i]);mounts[handles[i]]=load(b);}
 int clothes[]={2,33,34,40,41,48,50,51};
 each(i,clothes)worn[clothes[i]]=gearCut(icons[clothes[i]]);
 mounts[1]=gearCut(mounts[1]);
 dressCourt();loadPortraits();loadUndertow();garb=load("garb.png");people=load("people.png");steel=load("steel.png");loadPrints();
 for(int i=0;i<REACH;i++){sprintf(b,"zone%d.png",i);maps[i]=load(b);sprintf(b,"solid%d.png",i);masks[i]=load(b);if(depth[i].p&&(depth[i].w!=maps[i].w||depth[i].h!=maps[i].h))exit(9);}
 buildReach();forgeGate();
 for(int i=0;i<SOUNDS;i++){sprintf(b,"s%d.ogg",i);Asset*a=get(b);int sr,ch;
 clips[i].n=stb_vorbis_decode_memory(a->data,a->size,&ch,&sr,&clips[i].p);clips[i].ch=ch;
 if(sr!=24000||(ch!=1&&ch!=2)||clips[i].n<=0){fprintf(stderr,"error %s\n",b);exit(1);}}
}
enum {UP,DOWN,LEFT,RIGHT,ACT,HIT,DASH,ESC,TAB,SKIP,MUTE,FULL,TRACKS,NATURE,EFFECTS,PACK,PLAY,PARRY,SHOOT,ERASE,NOTE,REST=NOTE+10,JOURNAL,RECALL,FOCUS,AIM,KEYS};
static byte down[KEYS],key[KEYS];
enum {TALE,GAME,ENDING};
static int mode,page,choice,hasSave;
#include "wrap.h"
#define VELVET 0x0b141c
#define CREAM 0xfff5db
#define SILVER 0xd7d4bf
static void rule(int x,int y,int w){
 for(int j=0;j<2;j++){int d=j?-1:1;for(int i=10;i<w;i++)box(x+i*d,y,1,1,GOLD,205-197*i/w);diamond(x+13*d,y,2,GOLD);}
 diamond(x,y,5,GOLD);diamond(x,y,3,INK);
}
static void ribbon(int x,int y,int w,int h,int alpha){
 box(x,y,w,h,VELVET,alpha);
 box(x+1,y,w-2,1,GOLD,131);box(x+1,y+h-1,w-2,1,GOLD,95);
 for(int i=0;i<4;i++){
 int u=x+((i&1)?w-3:2),v=y+((i&2)?h-1:0);
 diamond(u,v,2,GOLD);}
}
static float rng(int i){unsigned x=i+31213;x=(x^(x>>16))*0x45d9f3bu;x=(x^(x>>16))*0x45d9f3bu;return (x&0xffff)/65536.f;}
static void dust(int n,int flame,float speed,int dx,int dy){
 for(int i=0;i<n;i++){
 float a=now*speed*(.6+rng(i+3)),u=rng(i+918)*6.28f;
 int x=(int)(W*3+rng(i)*W+cosf(u+a*.6f)*24+dx*.76f+a*11)%W;
 int y=(int)(H*3+rng(i+57)*H-fmodf(a*27,H)+dy*.66f)%H;
 float b=.5+.5*sinf(u+a*1.4f);
 U c=flame?0xff8041:0xffe88c;
 if(b>.25){glow(x,y,6+rng(i+8)*17,c,b*(flame?67:33));box(x,y,1+(i%3),1+(i%3),flame?0xffe1a2:0xfffee2,220*b);}}
}
#include "overture.h"
static int confirmDeep;
static void film(){
 if(page){parchment();return;}
 sprite(cover,0,0,W,H,0,0,cover.w,cover.h,0,0);
 fog(69,491,0x06141c,246,0);rect(0,560,W,88,0x06141c);
 title(3,576,248,"The Legend of",CREAM);title(5,576,324,"Lord June",CREAM);
 center(2,576,425,"The Soul Tithe",GOLD);text(0,32,606,"Build 6.3.1",GOLD);
 rule(576,394,239);
 if(confirmDeep){
  center(2,576,490,"Replace Continue with Chapter II?",CREAM);
  center(0,576,580,"Manual saves are kept.",SILVER);
  center(1,532,537,"Enter   Begin",GOLD);center(1,701,537,"Esc   Cancel",CREAM);return;
 }
 for(int j=0;j<2+hasSave;j++){
 const char *label=j==1+hasSave?"Chapter II    /    The Descent":!hasSave?"Begin the tale":j?"Begin anew":"Continue";
 int y=471+42*j;if(j==choice){int w=len(2,label)/2+27;diamond(576-w,y,4,GOLD);diamond(576+w,y,4,GOLD);}
 center(2,576,y,label,j==choice?GOLD:SILVER);}
 center(0,576,606,hasSave?"Arrows   Choose       Enter   Select       Esc   Quit":"Arrows   Choose     Enter   Begin        F11   Full screen        Esc   Quit",SILVER);
}
typedef struct{
 int version,zone;float x,y;
 int face,hp,maxhp,mission,guard,shrine,byreKey,herb,potion,witness,tracks,thanks,cut,fallen,outcome,wind,scored;
 int toll,oath,clue,news,watch,page,warningSent,song,pin,secret,pass,word,ballad,vigil,copper,gear;
 int stowed,notes,tempo,judgment;byte score[32];
 unsigned owned,runes;int fit[6],pattern,snacks[3];
 int feed[3];char petName[countof(life)][16];unsigned char meals[countof(life)];
 unsigned lore;
 byte favour[4]; // 0 not taken, 1 active, 2 paid, 3 sworn
 unsigned finds[2];
 byte soulLaw,hollows,boon,moth;
 unsigned glyphs,bones,hoard,slain,solved;
 int beastHP;
 byte finished,briefed,spoils,bounty;
 unsigned hunted,coffers;
 unsigned cleared[6];byte practice[4];
 unsigned short cargo[8],parcel;byte drop,deliveries;
 byte jobs,duty;unsigned short judgements;
 byte roomKey,leave;
 unsigned huntXP,huntClock,fortune,returnAt[12];
 uint16_t trophies[5];
 byte readTithe,readBank;
} Save;
static Save g;
static int foundTrace(int i){return (g.finds[i/32]>>(i%32))&1u;}
static int sealed(int roomId){return foundTrace(27+4*roomId);}
// Pip follows his own history, independently of unrelated discoveries.
static int pipTrail(const Save *s){
 return (s->finds[0]&0x1001u)==0x1001u&&(s->finds[1]&0x4001u)==0x4001u;
}
static int fullBook(){return g.finds[0]==0xffffffffu&&g.finds[1]==65535u;}
#include "kit.h"
#include "save.h"
static int speaker,melody,dialog,menu,nearby,camx,camy,walking,duel,botdir,botwalk,struck,botstruck,practiced,stepid,paused,won;
static float guardtime,clockgame,walkTime,walkbeat,blade,inv,post,botx,boty,botblade,cooldown,warning,stagger,flash,stun,fx,fy,notice,fade,since,headtime,endtime;
static float parry,lockout,roll,breakTime,blood[16][2];
static int attackNo,attack,wounds;
static char toast[160];
static void say(const char*s){snprintf(toast,sizeof toast,"%s",s);notice=2.7f;}
static void resetPack(void);
static void greet(int id);
static void talk(int j){resetPack();greet(j);speaker=j==90?16:j==205||j==202?3:j==707?3:j==706?6:j;dialog=j;choice=0;walking=0;flash=0;blade=0;notice=0;since=0;headtime=0;if(j==30||j==31||j==48||j==27||j==33||j==49)sound(15,.24);else sound(18,.044);}
static void closeTalk(){greet(0);dialog=choice=0;save(1);}
static void resetDeep(void);
static void placeHunts(void);
static void enterDeep(int,int);
static void walkWard(float);
static void zone(int z,int x,int y,int dir){
 received=0;g.zone=z;g.x=x;g.y=y;g.face=dir;walking=0;walkbeat=walkTime=0;
 parry=lockout=roll=breakTime=0;wounds=0;
 notice=shooting=blade=botblade=flash=inv=since=post=stun=warning=0;duel=won=0;fade=.58f;headtime=2.3f;
 if(underground(z))resetDeep();else {walkWard(0);placeHunts();}
 save(1);}
static const char*places[]={"The King's Hall","The King's Way","Mondu","Lorkarada","Brass Hart   /   Attic","High gallery   /   III","Royal archives","The chapel","Castle kitchen","The forge","Aster   /   The capital","The east gate","Crown landing   /   II","Lower court   /   I","Moon Apothecary","Royal Forge","Silk House","The Brass Hart Inn","West Armoury","Hedge Remedies","Village Forge","Wool & Linen","The Grey Mare","Oak & Iron","Castle infirmary","Rose chamber","Loft chamber","Pilgrim chamber","The Night Office","The First Furnace","The Drowned Sluice","The Hushwood","The House of Sleep","The Hollow Choir","Meluva Steps","Weir of Siora","Namaru Deep","Omina Grove","Vault of Kharun","Gate of Morada","The Drowned Reach","Merchants' Guild"};
_Static_assert(countof(places)==ZONE_CUES+2,"One cue per map");
static const char*names[]={"June","The King","Chief Kirodu","Sir Alden","Mara","Dame Elsin","The stranger","Royal watch","Oswin","Omnia's spring","The broken cart","The village well","The cattle shed","Sign","Cave of Lorkarada","The east road","Perrin","Master Orin","Sister Linnet","Bess","Hobb","Edrin","Captain Brann","Hugh","Sabine","Steward Morley","Rafe"};
enum {KING=1,CHIEF,GUARD,MARA,ELSA,TOLL,WATCH,FARMER,SHRINE,CART,WELL,TRACE,SIGN,CAVE,ROAD};
typedef struct{int z,x,y,who,dir;char*label;} NPC;
static NPC obj[]={
 {-1},{0,352,170,1,2,"The King"},{2,587,291,2,2,"Chief Kirodu"},{0,389,435,3,0,"Sir Alden"},
 {2,858,292,4,1,"Mara"},{2,191,294,5,2,"Dame Elsin"},{1,990,303,6,1,"Stranger"},
 {0,437,208,7,1,"Watchman"},{2,726,413,8,0,"Oswin"},{1,467,227,9,0,"Pray"},
 {1,801,253,10,0,"Search the cart"},{2,478,344,11,0,"The well"},{2,940,273,12,0,"Study the straw"},
 {2,1146,296,13,0,"Read sign"},{3,401,220,14,0,"Enter the cave"},{1,1241,254,13,0,"Read sign"},
{4,376,244,16,1,"Perrin"},{6,351,214,17,2,"Master Orin"},{7,370,224,18,2,"Sister Linnet"},
{8,377,240,19,1,"Bess"},{9,354,245,20,2,"Hobb"},{10,1158,291,21,2,"Edrin"},
{11,343,300,22,2,"Captain Brann"},{11,654,300,23,2,"Hugh"},
{10,647,290,24,2,"Sabine"},{5,320,255,25,2,"The steward"},{10,1455,407,26,0,"Rafe"},
{4,486,231,0,0,"Read note"},{8,156,234,0,0,"Inspect the charter"},{5,448,159,0,0,"Read the brass plate"},
{7,320,191,0,0,"Sheet music"},{8,519,333,0,0,"Read the ledger"},{9,111,237,0,0,"Broken blade"},{6,508,346,0,0,"Royal decree"},
 {10,205,408,0,0,"Silver token"},{10,1360,404,0,0,"Scrap dealer's scales"},
 {1,169,349,0,0,"A mark in the bark"},
{14,320,219,0,0,"Trade at Moon Apothecary"},
{15,320,219,0,0,"Commission a weapon"},
{16,320,219,0,0,"Trade at Silk House"},
{17,320,219,0,0,"Speak with the host"},
{18,320,219,0,0,"Browse the West Armoury"},
{19,287,219,0,0,"Trade at Hedge Remedies"},
{20,287,219,0,0,"Commission a weapon"},
{21,287,219,0,0,"Trade at Wool & Linen"},
{22,287,219,0,0,"Speak with the host"},
{23,287,219,0,0,"Browse weapons and armour"},
{4,492,164,0,0,"Read the wage slip"},{6,132,302,0,0,"Read register"},{9,120,327,0,0,"Read order"},{10,827,489,0,0,"Drink at fountain"},{2,759,264,0,0,"Check hayrick"},
{14,512,257,0,0,"Study the cauldron"},
{15,511,260,0,0,"Inspect anvil"},
{16,506,242,0,0,"Feel the cloth"},
{24,500,222,0,0,"Rest on the ward cot"},
{18,118,365,0,0,"Study the rack"},
{19,512,257,0,0,"Study the cauldron"},
{20,511,260,0,0,"Inspect anvil"},
{21,506,242,0,0,"Feel the cloth"},
{26,500,222,0,0,"Rest in the loft"},
{23,118,365,0,0,"Study the rack"},
 {25,127,222,0,0,"Rest in the rose bed"},{27,127,222,0,0,"Rest in the pilgrim bed"},
 {10,467,195,0,0,"Buy a pear for 1 copper"},{8,566,271,0,0,"Pack cheese for 2 copper"},{2,894,805,0,0,"Buy grapes for 1 copper"},
 {10,1057,246,0,0,"Pat the carter's horse"},{10,1539,251,0,0,"Greet the mill hound"},{10,330,459,0,0,"Scratch the mouser"},
 {2,919,428,0,0,"Watch the ewe"},{2,119,416,0,0,"Watch the pig"},
 {10,481,846,0,0,"Look into the mill leat"},
 {13,221,332,0,0,"Grey horse"},{2,617,375,0,0,"Cow"},
 {2,228,378,0,0,"Hen"},{2,995,364,0,0,"Hen"},{2,1060,343,0,0,"Hen"},
 {1,308,242,0,0,"Robin"},{3,470,262,0,0,"Crow"},{10,124,175,0,0,"Dove"},{10,1118,415,0,0,"Jay"},
 {13,101,204,0,0,"Buy animal feed"},{10,710,193,0,0,"Buy animal feed"},{2,126,804,0,0,"Buy animal feed"},
 {5,80,118,0,0,"King of the Ford"},{5,276,118,0,0,"Queen of Ash"},
 {5,616,118,0,0,"Knight of the Leat"},{5,816,118,0,0,"King of the Tithe"},
 {6,252,195,0,0,"The four locks"},{7,497,205,0,0,"Play the lute"},
 {0,161,362,0,0,"The death roll"},{8,340,153,0,0,"The kitchen hearth"},
 {10,1301,250,0,0,"The spare wheel"},{13,668,406,0,0,"The royal coach"},
 {0,562,368,0,0,"The King's game"},{4,124,282,0,0,"Open the sea chest"},
 {13,364,257,37,2,"Chamberlain Veyran"},{13,593,201,38,1,"Guard Vasren"},
 {8,245,316,39,3,"Maid Adra"},{12,253,208,40,3,"Guard Tarn"},
 {12,605,237,41,1,"Maid Anet"},{5,650,253,42,1,"Guard Roen"},
 {24,353,232,43,1,"Maid Sela"},{5,234,222,44,3,"Maid Ivara"}};
enum {CHAMBERLAIN=97};
enum {FIRST_RELIC=85, READ_RELIC=900};
_Static_assert(countof(obj)==CHAMBERLAIN+8,"inspection order");
static const char *encounter[]={
 "The bay leans into your palm, his breath warm against the cold.",
 "Two short barks. The hound keeps a keen watch over the grain.",
 "She presses her head against my wrist. I feel the purr in my bones.",
 "The ewe grazes, keeping her ears turned to the hill.",
 "A muddy snout roots up a pear core.",
 "Cool water runs east beneath the mill. A trout slips under the lilies."
};
// The price prompt belongs to the goods. Keep the attendant's shoes
// on the floor behind them, even when the player approaches from the side.
enum {FIRST_VENDOR=9};
static const struct {int id,x,y;const char *name;} stands[]={
 {64,463,173,"Fenn"},{65,603,215,"Ludas"},{66,858,781,"Merel"},
 {82,89,176,"Arven"},{83,697,171,"Kelvan"},{84,173,781,"Dasro"}
};
static int stallOf(int i){
 return i>=64&&i<=66?i-64:i>=82&&i<=84?i-79:-1;
}
static int human(int i){return (i>0&&i<=8)||(i>=16&&i<=26)||(i>=CHAMBERLAIN&&i<countof(obj));}
#include "market.h"
#include "purse.h"
#include "pasture.h"
static int bookmarkZone=-1;
static int solid(float,float);
static int rankOf(const Save*);
static int needSeal(int);
static int palaceAllowed(const Save *s,int z);
static int lodgingAllowed(const Save *s,int z){
 switch(z){
 case 17:return s->roomKey==4||s->roomKey==25;
 case 22:return s->roomKey==26||s->roomKey==27;
 case 4:case 25:case 26:case 27:return s->roomKey==z;
 case 32:return s->roomKey==27;
 default:return 1;
 }
}
static void checkAccess(Save *s){
 int z=s->zone;
 if(!lodgingAllowed(s,z)){
  int a=z==17||z==4||z==25;
  s->zone=a?10:2;s->x=a?1370:902;s->y=782;s->face=2;
 }else if(!palaceAllowed(s,z)){
  s->zone=s->leave?13:10;s->x=s->leave?448:87;s->y=s->leave?361:323;s->face=0;
 }
 switch(s->zone){case 4:case 17:case 22:case 25:case 26:case 27:case 32:break;default:s->roomKey=0;}
}
static void play(int fresh){
 greet(0);
 bookmarkZone=-1;
 settleAnimals();
 received=0;gift=-1;
 speaker=0;
 guardtime=0;obj[GUARD].x=fresh||g.guard!=2?389:425;
 mode=GAME;menu=dialog=choice=paused=practiced=0;
 if(fresh){g=(Save){.version=280,.tempo=96,.roomKey=4,.copper=3*DAY_PAY-HART_FEE,.hp=3,.maxhp=3};zone(4,287,255,3);soundAt(57,.42,.38);}
 else{
  checkAccess(&g);
  // A 2.6 save can be standing where the new shop walls were built.
  if(solid(g.x,g.y)){
   float best=1e9;int a=g.x,b=g.y;
   for(int y=8;y<maps[g.zone].h;y+=4)for(int x=12;x<maps[g.zone].w;x+=4){
    float d=sq(g.x-x)+sq(g.y-y);
    if(d<best&&!solid(x,y)){best=d;a=x;b=y;}
   }
   g.x=a;g.y=b;
  }
  zone(g.zone,g.x,g.y,g.face);if(g.guard==1)talk(205);
 }
 bearing=g.face*PI/2;
 age=0;}
static int visible(int i){return obj[i].z==g.zone&&(i!=TOLL||!g.toll);}
static int nearest(){
 int win=0;float best=71;
 for(int i=1;i<(int)countof(obj);i++)if(visible(i)){
 NPC a=obj[i];float d=dist(g.x,g.y,a.x,a.y);
 if(i==CAVE){
  if(fabsf(g.x-a.x)>56||g.y>286)continue;
  d-=16;
 }
 int k=stallOf(i);
 if(k>=0)d=lo(d,dist(g.x,g.y,stands[k].x,stands[k].y));
 if(petAt(i)>=0)d+=14;
 if(human(i)&&d<=55)d-=9;
 if(d<best){best=d;win=i;}}
 return win;}
typedef struct{int who;const char *s,*a,*b,*c;} Speech;
#define S(w,...) return(Speech){w,__VA_ARGS__}
#include "bonds.h"
#include "court.h"
// Evidence and the answer are selected together. A general journal clue
// can also be earned at the well or the archive. It cannot prove a cart.
typedef struct {const char *line;int reply;} Evidence;
static Evidence kiroduLead(void){
 if(g.witness)return (Evidence){"Mara heard a voice below the ground.",604};
 if(g.tracks)return (Evidence){"The hoofprints end inside the shed.",606};
 if(g.page==3)return (Evidence){"There is a road beneath the well.",605};
 if(g.vigil==2)return (Evidence){"Something took my token in the well.",604};
 if(g.toll==1)return (Evidence){"A man heard a cow in an empty cart.",605};
 if(g.toll==3&&g.judgment==1)return (Evidence){"A dead man spoke from a cart on the road.",605};
 if(g.byreKey)return (Evidence){"I found Clover's key on the road.",605};
 return (Evidence){"Tell me what you saw that night.",607};
}
static Speech lines(int n){
 if(n>=OFFER_WORK)return workLine(n);
 if(n>=17&&n<=20&&befriended(n-17))return favourLines(n-17);
 if(n>=READ_RELIC)return relicLines(n);
 switch(n){
#include "tales.h"
 case WATCH:S(7,"She ran all the way from Mondu. Takes half a morning on horseback.");
 case KING:
 if(g.soulLaw==1)S(1,"I can see the boats from here. Every light a family spared. Yet my boy asked me today which of the men at court was his father.");
 if(g.soulLaw==2)S(1,"The spirits have gone. I have sent every lantern in the palace to the ford. Even the one my boy sleeps by.");
 if(g.soulLaw==3)S(1,"I took my turn at the ford. An old woman took my thread at dawn. In all my years no one ever sent me to bed.");
 if(g.mission&&sealed(0))S(1,"So you found Talven's order. I left it in force. Would you have let those boats run on the rocks? I ask because I no longer know.");
 if(!g.mission&&(g.judgements&(1u<<14)))S(1,"Veyran brought me a coat. My guard put it on and remembered every street in Aster. Yet he could not find his own door.");
 if(g.mission)S(1,"Find Chief Kirodu by the well in Mondu. Go south past Sir Alden and cross the capital.");
 S(1,"Loran was outside my gate at dawn. House key in his hand. He could name every street in Aster. Couldn't find his own front door.");
 case 101:S(1,"A clerk put Loran on the death roll and took his pay. Look at the next name. Yours. A herder brought me that roll from Mondu. She came to report missing cattle.");
 case 102:S(0,"I'll go to Mondu. The herders must be terrified.","I'll protect them. You have my word.","Who brought you the list?","Can you spare some medicine?");
 case 103:S(1,"Then take my shield. Find out what's calling the cattle away. Bring the herders home alive.");
 case 104:S(1,"Mara. She's a herder. Something called her calf away last night. She knew the voice, but she wouldn't say whose it was in front of my guards.");
 case 105:S(1,"I promised you'd hear her out in private. Find her by the cattle shed.");
 case 106:S(1,"Two flasks of cordial. One sip will close a wound. Save some for the road back.");
 case 107:S(1,"A silver in advance for the road. See Sir Alden before you leave, then find Chief Kirodu by the well.");
 case GUARD:
 if(!g.mission)S(3,"The King wants to see you first. I'll wait.");
 if(g.guard==2)S(3,"Keep your blade sheathed among friends. Leave by the south stair, then head east through the city.");
 S(3,"A carter came through with a cut purse and a fine black eye. A man in a red hood barred his way by the old spring.");
 case 201:S(3,"Hit my guard. Press F as my sword comes down, then hit me again.");
 case 205:S(3,"Strike once. Press F as I swing. Then hit me again.");
 case 202:S(3,"Hold F with a shield to stop a cut. A heavy blow will break your guard. Sidestep with Shift or parry at the last breath.");
 case 203:S(3,"Try talking to him first. Half the men robbing travellers used to stand watch with us at the ford.");
 case SHRINE:S(9,"Yellow flowers float upon the spring. Someone has carved a prayer into the stone.","Wash my hands in the spring.","Read the prayer.","Leave the flowers undisturbed.");
 case 301:S(9,g.shrine?"Cool water closes your cuts.":"The water is warm as sunlight. Your strength returns and a little of it stays with you.");
 case 302:S(9,"\"Good Omnia, bless us. Keep us safe till we find one another.\" Beneath it, two small hands are cut into the stone.");
 case CART:if(g.byreKey)S(10,"A rut leads east. Someone drove the wheel hard over a stone.");
 S(10,"A brass key is wedged under the axle. The name Clover is cut into the bow. A tuft of white hair is snarled round its teeth.");
 case 303:S(0,"A byre key. The hairs are stiff with blood. I need to find its owner before the trail goes cold.");
 case ROAD:S(ROAD,"East across the Reach to Mondu. Do not answer if you hear a voice beneath the boards.");
 case TOLL:S(6,"Hold there, silks. The King may own this road, but I own the next ten paces. Hand over your purse.");
 case 701:S(0,"I have business in Mondu.",g.byreKey?"Found this under the cart. Recognise it?":"What would you buy with my purse?",g.potion?"Have this cordial. It's worth a few coins.":"By the King's seal, stand aside.","Draw your sword.");
 case 702:S(6,g.byreKey?"That fell off a cart at dawn. I tried to flag it down. My boy needs fever bark. The driver sat as stiff as a corpse.":"Fever bark for my son. At dawn I hailed a carter for help. He passed so close I could smell the grave soil on his coat.");
 case 703:S(6,"I heard a cow in the cart. When I lifted the cloth, there was nothing underneath. I ran till my boots split.");
 case 704:S(0,"Go to the castle. Tell Sir Alden I sent you. His surgeon keeps fever bark. Let the next traveller pass in peace.");
 case 705:S(6,g.potion?"My son needs that more than coin. Keep your purse. I'll go to him.":"The King's own seal? I know better than to cross the watch. Pass, June.");
 case 706:S(6,"Enough. I yield. Look at my hands, June. I promised my boy I would be home before dark.");
 case 708:S(0,"The knife falls. His blood soaks the dust.","Bind his wound. Ask about the cart.","Bind his hands. Send for the watch.","Leave him to bleed.");
 case 709:S(6,"The cart went by at dawn. It begged in my brother's voice. I buried him last winter. He never begged in his life.");
 case 710:S(6,"Tell the captain where I hid the coin. Under the dead oak. Tell him I meant to bring it back.");
 case 711:S(0,"For fifty paces I hear him call for his mother. Then I hear only my boots.");
 case 707:S(3,"Easy, June. The carter stitched your side with gut. He held you down while I drew the steel out. Take a breath.");
 case MARA:
 if(g.witness&&g.soulLaw==1)S(4,"I heard myself call from the hill again. For a moment I knew just where Clover was. Then I looked down and could not tell which boots were mine.");
 if(g.witness&&g.soulLaw==2)S(4,"I remember now. When I first found Clover she was asleep in a sack of flour. I had forgotten why we called her our little white cow.");
 if(g.witness&&g.soulLaw==3)S(4,"I took the second watch. I called the boats in. Then I stopped, and the voice stopped with me. Oh, June. It stopped.");
 if(g.byreKey==2)S(4,"I locked the byre with this key. It was under my pillow when I woke. So tell me, June. How many of me are there?");
 if(g.byreKey==1&&g.witness)S(4,"Clover's key! I had it under my pillow. Let me see the teeth.","Here. Keep it safe.","I need it as proof.");
 if(g.byreKey==1)S(4,"Clover's key! I know that split tooth. Can I hold it, June?","Keep it, Mara. Tell me what happened.","I need it as proof. What did you hear?");
 if(g.witness)S(4,"I keep trying to call her. I can't stand the sound of my own voice any more.");
 S(4,g.oath==2?"The King sent you? Is it just us?":"Our calf Clover came running whenever I called. Last night she ran to someone else.","Tell me what you heard.","Where was Clover kept?");
 case 401:S(4,g.witness?"There's still blood on it. Take my cordial, June. I can lock the shed again.":"There's still blood on it. Here, have my cordial. There's something I didn't tell the King.");
 case 402:S(4,"I heard myself calling her. I was upstairs in bed, June. My voice was coming up through the floorboards.");
 case 404:S(4,"In the shed just east of me. Her hoofprints are still there. They stop in the middle of the straw.");
 case ELSA:if(g.thanks)S(5,"Old bones tell me when rain is coming. They tell me something else today. I would keep away from the hill.");
 S(5,"No beast could undo those buckles. If you go near that hill, at least take a cordial.","Gladly, Dame Elsin.","Save it for the villagers.");
 case 501:S(5,"One sip should ease the pain.");
 case FARMER:S(8,"I've only got one cow left. I keep her here in the open. The last three were taken from a locked shed.");
 case TRACE:S(12,"Small hoofprints lead into the shed. The last pair sink deep, as if a great weight pulled the calf down. No tracks lead out.");
 case 840:S(0,"A boy's voice echoes from below. Seven names, sung to Linnet's tune. Then a pause, long enough for one more.","Sing for the ferryman.","Listen in silence.");
 case 841:S(0,"I sing the last verse. A hand closes over the silver. For an instant I feel the calluses of a man who held an oar all his life.");
 case WELL:if(g.vigil==2)S(11,"The silver is gone. Far below, an oar strikes stone. Then the water goes still.");
 if(g.vigil==1)S(11,"I lower the silver token. The rope goes slack halfway down. Someone beneath the water is humming.");
 S(11,"Your cup scrapes stone. Far below, something scrapes in answer. The clear water restores your strength.");
 case SIGN:S(SIGN,"North beyond the east fields lies the Cave of Lorkarada. By order of Chief Kirodu, no herds shall graze there.");
 case CHIEF:
 if(g.soulLaw==1)S(2,"The boats are in. All safe. My wife has put my name on our gate. I asked her why. She began to cry.");
 if(g.soulLaw==2)S(2,"We lit the river with rushes. One boat is still out. I am going to the bank with a rope. Go north to the cave, June.");
 if(g.soulLaw==3)S(2,"My mother used to sing while she rowed. I sang her song out there tonight. This time it was my voice. Go find that calf.");
 if(g.mission==3)S(2,"East past the cattle shed, then north up the hill. Take care, June. The cave swallows sound.");
 if(g.news)S(2,"Have you found anything, June? I can barely hold these keys.");
 S(2,"June? Kirodu. I'll have the shed open in a... Damn it. Third key I've dropped.");
 case 601:S(2,"We blamed wolves. Then we found a wolf dead at the fence. It had chewed off its paw trying to get away.");
 case 602:S(2,"I locked the herd in myself. Come dawn, two gone. See this black hair between my teeth? Still pulling it out.");
 case 603:S(0,"Steady now, Kirodu.",kiroduLead().line,"Get everyone together. I'll stay with you.","Let me speak with your people first.");
 case 604:S(2,g.witness?"A voice? Then I heard it too. It called my name from the well. It was my mum. We buried her twenty years ago.":"I heard my mum down that well, asking me to lower the bucket. We buried her twenty years ago.");
 case 605:S(2,g.page==3?"The old cattle road! It runs beneath the hillside. My father shut it when I was a boy.":g.toll==1||(g.toll==3&&g.judgment==1)?"We heard wheels last night. Under the flagstones. There's an old cattle road down there.":"That key never left Mara's side. She took it off the last carter to come up the old road under the hill.");
 case 606:S(2,"The ground gave way there under me too. There are tunnels under the shed. Only one place leads down to them.");
 case 607:S(2,"The dogs won't go near the shed. I took one up the hill. It broke its own neck against the lead.");
 case 608:S(2,"I'll put someone on watch. I kept quiet in case they thought I'd lost my mind. Turns out my wife's been hearing it too.");
 case 609:S(2,"Find Mara by the shed. Look at the straw while you are there. I'll wait by the well.");
 case 610:S(2,"East past the shed, then north to the cave. There's a ward under six stone petals on the west side of the hill. We used to post men there. Now we hear them calling from inside.");
 case 611:S(0,"Kirodu, light the square. Get everyone out where you can see them. If somebody calls from the dark, look round before you answer.");
 case CAVE:S(14,g.moth?"The moth lands on my thumb. Two knocks. A long pause. Then a third. I close my hand round the light.":pipTrail(&g)?"A child whispers 'Pip' and taps twice. A pause, then one more. The moth under the white hide at the Brass Hart. I need to try that knock.":g.soulLaw==1?"Boats slide safely in. Inside the cave a man asks the way home. I try to tell him. Why can I no longer picture the castle gate?":g.soulLaw==2?"The dead have crossed. Out on the water a boatman begs for a light. Under the hill a calf drags its chain.":g.soulLaw==3?"Mara hands the thread to the next watcher. Her call fades. From under the stone comes a real sound at last. A calf sneezes.":g.witness?"From the dark comes Mara's voice. It calls once for Clover. Then, very softly, it calls for you.":g.byreKey==2?"A key turns inside the rock. Its twin lies in Mara's hands.":"The hill borrows a dead man's voice. He is calling the cattle by name. A hoof scrapes in the dark.","Chapter II   /   Descend.","Return to the village.");
 }
 S(0,"The path lies east.");
}
#undef S


static void reflectField(int n);
static void next(){
 int n=dialog,j=choice;choice=0;since=0;sound(18,.042f);
 if(n>=17&&n<=20&&befriended(n-17)){doFavour(n-17,j);closeTalk();return;}
 if(n>=OFFER_WORK){signWork(n,j);return;}
 if(n>=READ_RELIC){relicAction(n,j);return;}
 if(n==895||n==50||n==55||n==60||n==62||n==63){g.hp=g.maxhp;sound(17,.24);say("Health restored");}
 if(n==201){grantKit(OLDSTEEL,0);takeItem(1);}
 if(n==103){grantKit(OAK,0);takeItem(2);}
 switch(n){
#include "quests.h"
 case KING:if(!g.mission&&rankOf(&g)>=15){dialog=101;return;}break;
 case 101:dialog=102;return;
 case 102:g.oath=j+1;dialog=103+(j==2?3:j);return;
 case 104:dialog=105;return;
 case 103:g.maxhp=lo(6,g.maxhp+1);g.hp=g.maxhp;dialog=107;return;
 case 105:dialog=107;return;
 case 106:g.potion=lo(3,g.potion+2);dialog=107;return;
 case 107:if(!g.mission)g.copper=lo(9999,g.copper+DAY_PAY);g.mission=1;say(g.oath==1?"A sworn oath    +1 health":g.oath==2?"A promise to Mara recorded in the journal":"Two cordials received");break;
 case GUARD:if(g.mission&&g.guard!=2){dialog=201;return;}break;
 case 201:case 205:g.guard=1;practiced=0;sound(13,.41);break;
 case 202:dialog=203;return;
 case 203:trainOnce(&g);guardtime=.74;g.guard=2;practiced=0;sound(14,.36);say("Blades and Guard I    Leave by the south steps");break;
 case SHRINE:if(j!=2){dialog=301+j;return;}break;
 case 301:if(!g.shrine&&g.maxhp<6)g.maxhp++;g.shrine=1;g.hp=g.maxhp;sound(8,.12);say("Blessing of Omnia    Health restored");break;
 case CART:if(!g.byreKey){dialog=303;sound(10,.45);return;}break;
 case 303:g.byreKey=1;say("Clover's key obtained");break;
 case TOLL:dialog=701;return;
 case 701:
 if(j<2){dialog=j?705:702;return;}
 botx=990;boty=303;botdir=1;duel=18;cooldown=1.06;warning=botblade=stagger=0;attackNo=attack=0;parry=lockout=roll=breakTime=0;wounds=0;
 dialog=0;sound(13,.43);return;
 case 702:dialog=703;return;
 case 703:dialog=704;return;
 case 704:g.clue=1;g.toll=1;say("The stranger told you of a hollow cart");break;
 case 705:g.toll=2;if(g.potion)g.potion--;say("The stranger steps aside");break;
 case 706:dialog=708;return;
 case 708:dialog=709+j;return;
 case 709:case 710:case 711:
  g.judgment=n-708;g.toll=3;if(n==709)g.clue=1;sound(n==709?14:10,.34);
  say(n==709?"A stolen voice inside the cart":n==710?"The watch has a prisoner":"Blood on the King's Way");break;
 case MARA:if((g.witness&&g.soulLaw)||g.byreKey==2||(!g.byreKey&&g.witness))break;
 if(g.byreKey==1){if(j&&g.witness)break;dialog=j?402:401;return;}dialog=j?404:402;return;
 case 401:g.byreKey=2;g.potion=lo(3,g.potion+1);sound(10,.23);if(g.witness)break;dialog=402;return;
 case 402:g.witness=1;say("Testimony recorded    Mara's voice");break;
 case ELSA:if(!g.thanks&&!j){dialog=501;return;}break;
 case 501:g.potion=lo(3,g.potion+1);g.thanks=1;sound(16,.23);say("Red cordial    Q to drink when wounded");break;
 case TRACE:g.tracks=1;say("Clue recorded    Sunken hoofprints");break;
 case WELL:g.hp=g.maxhp;sound(17,.12);if(g.vigil==1){dialog=840;sound(42,.3);return;}break;
 case 840:if(!j){g.vigil=2;g.clue=1;dialog=841;sound(39,.52);return;}break;
 case 841:say("The silver token    A voice beneath the well");break;
 case CHIEF:if(g.mission==3)break;dialog=g.news?603:601;return;
 case 601:case 602:case 610:dialog++;return;
 case 603:g.outcome=j==1?2:j==0?1:0;
 dialog=j==2?609:j==1?608:kiroduLead().reply;return;
 case 604:case 605:case 606:case 607:case 608:dialog=610;return;
 case 609:g.news=1;break;
 case 611:g.mission=3;say("East from Mondu, then north to the cave");break;
 case CAVE:if(j==0){enterDeep(0,0);return;}break;
 }
 closeTalk();reflectField(n);
}
static void cursor(int n){
 if(key[UP]||key[LEFT]){choice=(choice+n-1)%n;sound(16,.16);}
 if(key[DOWN]||key[RIGHT]){choice=(choice+1)%n;sound(16,.16);}}
static int direction(float x,float y){return fabsf(y)>fabsf(x)?(y<0?0:2):(x<0?1:3);}
static int solid(float x,float y){
 Img m=masks[g.zone];
 if(x<11||y<6||x>=m.w-11||y>=m.h-6)return 1;
 // The whole footprint stays on the floor. Thin edges count too.
 for(int j=(int)y-4;j<=(int)y+4;j+=2)
 for(int i=(int)x-8;i<=(int)x+8;i+=2)if((m.p[j*m.w+i]&255)==255)return 1;
 for(int i=1;i<(int)countof(obj);i++)if(human(i)&&visible(i)&&sq((x-obj[i].x)/20)+sq((y-obj[i].y)/14)<1&&(!duel||i!=TOLL))return 1;
 each(k,stands)if(visible(stands[k].id)&&sq((x-stands[k].x)/18)+sq((y-stands[k].y)/11)<1)return 1;
 if(duel&&(dist(x,y,botx,boty)<21||x<760||x>1182))return 1;
 if(!underground(g.zone)&&animalBlocks(x,y))return 1;
 return 0;
}
static void moveby(float x,float y){
 int n=1+(int)(hi(fabsf(x),fabsf(y))/3);
 for(int i=0;i<n;i++){
 if(!solid(g.x+x/n,g.y))g.x+=x/n;
 if(!solid(g.x,g.y+y/n))g.y+=y/n;}}
static void hit(float x,float y){
 flash=.22;fx=x;fy=y-25;
 sound(11+(stepid++&1),.67);}
#include "duel.h"
#include "doors.h"
#include "music.h"
#include "inventory.h"
#include "counter.h"
#include "pause.h"
#include "tending.h"
static void conversation(int,const char *,const char *,const char **,int,const char *);
static void twoJunes(int,int);
static void testimony(const char *,const char *,const char *);
static void gateAnswer(void),fordVision(void),proof(void),riverMemory(int);
static double visionStart;
#include "ward.h"
#include "secrets.h"
#include "soundscape.h"
#include "descent.h"
static int inTrial(void){return underground(g.zone)&&pit.fighting;}
static void titlepage(){confirmDeep=0;mode=TALE;choice=page=dialog=menu=duel=stopped=0;age=0;}
static float quayKnock(int index){return .46f+.34f*index;}
static void update(){
 if(mode!=GAME||!underground(g.zone)){caveSend=0;caveTail=.46;}
 if(mode!=GAME){
  voices[4].target=0;
  for(int i=5;i<countof(voices);i++)if(voices[i].id>=139)voices[i].target=0;
 }
 now+=dt;if(mode!=GAME||!menu)age+=dt;
 if(key[MUTE])muted=!muted;
 for(int k=0;k<3;k++)if(key[TRACKS+k])volume[k]=(volume[k]+4)%5;
 if(mode==TALE){
 room=woodEcho=0;movieSound();
 if(!page){
  stopped=0;
  if(confirmDeep){
   if(key[ESC])confirmDeep=0;
   else if(key[ACT])startDeep();
   return;
  }
  cursor(2+hasSave);
  if(key[ACT]){
   if(hasSave&&!choice)play(0);
   else if(choice==1+hasSave){if(hasSave)confirmDeep=1;else startDeep();}
   else cutTo(1);
  }
  if(key[ESC])quit=1;
  return;
 }
 if(key[TAB]){play(1);return;}
 if(key[ESC]){titlepage();return;}
 if(key[LEFT]){cutTo(page-1);choice=hasSave;return;}
 if(key[HIT])stopped=!stopped;
 if(stopped){age-=dt;now-=dt;}
 if(age>=cuts[page].t||(age>.13&&(key[ACT]||key[RIGHT]))){if(page==countof(cuts)-1)play(1);else cutTo(page+1);}
 return;}
 if(mode==ENDING){
 scoreLoop(39,4,0);loop(1,5,0);
 if(age>1.36)titlepage();
 return;}
 if(menu==REFLECT){finishThought();return;}
 float target=g.face*PI/2,delta=atan2f(sinf(target-bearing),cosf(target-bearing));
 bearing=remainderf(bearing+delta*(1-expf(-13*dt)),PI*2);
 int z=g.zone;
 woodEcho=wilds(z);room=z==0||(z>=4&&z<=9)||(z>=12&&z!=REACH);
 if(menu==TROPHY_BAG){guildInput();return;}
 if(underground(z)){float tick=dt;if(pit.fighting&&down[FOCUS]&&!menu)dt*=.20;deepStep(z-34);dt=tick;return;}
 const int score[]={1,2,3,4,0,1,37,37,3,1,35,1,1,3};
 float volumeMusic=menu==3?0:dialog==818||dialog==819||dialog==LUTE_KEYS?.045:menu?.16:dialog?.22:.35;
 scoreLoop(duel?DUEL_CUE:z==REACH?1:z==HALL?22:z,duel?38:z==REACH?4:z==HALL?37:z>=28?(int[]){37,1,4,2,37,4}[z-28]:z>=24?37:z>=14?(int[]){37,1,35,3,1}[(z-14)%5]:score[z],volumeMusic);
 atmosphere(z);
 float water=z==REACH?.12f+.34f*smooth(1-fabsf(g.x-704)/560):z==30?.40f:z==10?hi(.52f*smooth((g.y-602)/197),
    .19f*smooth(1-lo(dist(g.x,g.y,1130,655),lo(dist(g.x,g.y,126,248),dist(g.x,g.y,827,488)))/170)):
    z==1?.24f*smooth(1-dist(g.x,g.y,467,227)/185):0;
 if(!voices[4].loop)voices[4]=(Voice){99,0,0,0,1};
 voices[4].target=water*(dialog?.52f:menu?.6f:1);
 // Let dialogue have the foreground.
 static float nextPlaceSound;
 if(!menu&&!dialog&&now>=nextPlaceSound){
   nextPlaceSound=now+4.8+3*rng((int)now);
   if(z==15||z==20||z==9||(z==13&&g.x>580))soundAt(12,z==9?.31:.13,z==9?-.12:.65);
   if(z==29)soundAt(12,.23,-.24);
   if(z==2&&g.soulLaw!=2)soundAt(g.soulLaw==3?45:42,.13,.32);
   if(z==7)soundAt(66,.085,.36);
   if(z==1&&fabsf(g.x-467)<185)soundAt(63,.092,clamp((467-g.x)/300,-.62,.62));
 }
 if(menu==GUILD_TRADE){guildInput();return;}
 if(menu>=5&&menu<=7){traceInput();return;}
 if(!menu&&!dialog&&!duel&&!won&&g.guard!=1&&key[JOURNAL]){openBook();return;}
 if(menu==4){tendInput();return;}
 if(menu==1){pauseInput();return;}
 if(menu==2){if(viewCargo())counterKeys();else packInput();return;}
 if(!menu&&!dialog&&(key[TAB]||key[ESC])){pauseOpen(0);return;}
 if(!dialog&&!menu&&key[PACK]&&!won){toPack(0);return;}
 received-=dt;fade=hi(0,fade-dt);since+=dt;notice-=dt;headtime-=dt;
 if(dialog==91){
  for(int n=0;n<2;n++){
   float beat=quayKnock(n);
   if(since>=beat&&since-dt<beat)soundAt(57,n?.26f:.34f,.45f)->speed=.78f;
  }
 }
 if(z==4&&!g.watch&&age>=1.05&&!dialog&&!menu){g.watch=1;talk(90);return;}
 if(menu==3){compose();return;}
 if(!dialog&&z==7&&key[PLAY]){menu=3;litTime=0;replay=0;return;}
 if(atCounter()){counterKeys();return;}
 if(trading()){packInput();return;}
 if(dialog){
 if(dialog==WARD_TALK){
  if(key[ESC]||(answering&&key[ACT]))closeTalk();
  else if(key[ACT]){answering=1;since=0;}
  return;
 }
 if(dialog>=READ_RELIC&&key[ESC]){closeTalk();return;}
 if(dialog==LUTE_KEYS){luteKey();return;}
 if(key[ESC]&&(dialog==895||(dialog>=27&&dialog<=36)||(dialog>=47&&dialog<=63)||dialog==ROAD||dialog==SIGN)){closeTalk();return;}
 if(dialog>=37&&dialog<=46){
  cursor(2);if(key[ESC]||(key[ACT]&&choice))closeTalk();
  else if(key[ACT])buy((dialog-37)%5);
  return;}
 if(dialog==818||dialog==819){sing();return;}
 Speech s=lines(dialog);
 if(s.a)cursor(2+!!s.c);
 if(key[ACT]){int p=g.potion;next();if(g.potion>p)takeItem(0);}
 return;}

 if(fade>.39||(!g.watch&&z==4))return;
 walkAnimals();walkWard(dt);clockgame+=dt;post-=dt;inv-=dt;stun-=dt;flash-=dt;
 guardtime=hi(0,guardtime-dt);obj[GUARD].x=g.guard==2?389+36*smooth(1-guardtime/.74f):389;
 if(key[SKIP])drink();
 mechanics();if(dialog)return;
 if(!duel&&!won&&g.guard!=1){
  skillFlash-=dt;huntTick();
  if(wilds(z)&&g.guard==2){parry-=dt;lockout-=dt;roll-=dt;
   unsigned xp=g.huntXP;
   patrolStep(6);if(g.huntXP!=xp)save(1);
   if(fade>.39)return;}
  if(z==HALL&&key[ACT]&&byBroker()){openGuild();return;}
 }
 float vx=down[RIGHT]-down[LEFT],vy=down[DOWN]-down[UP];
 walking=0;
 if((vx||vy)&&blade<=0&&stun<=0&&!won){
 float d=dt*(down[DASH]?(g.gear&8?192:167)+(sealed(3)&&!duel?24:0):104)*(vx&&vy?.7071:1);
 float ox=g.x,oy=g.y;
 g.face=direction(vx,vy);moveby(vx*d,vy*d);
 walking=(ox!=g.x||oy!=g.y);
 if(walking){
 float stride=dist(g.x,g.y,ox,oy);
 walkTime+=stride/8;walkbeat-=stride;
 if(walkbeat<=0){
  int surface=masks[z].p[(int)g.y*masks[z].w+(int)g.x]&255;
  int bank=clamp(surface,1,6)-1;
  int id=75+bank*4+(stepid++%4);
  soundAt(id,(bank==2?.42f:.64f)*(down[DASH]?1.12f:1),(stepid&1)?.105f:-.105f);
  walkbeat=32;
 }
 }}else{walkTime=0;walkbeat=hi(0,walkbeat-110*dt);}
 if(duel||won)return;
 if(travel(z))return;
 if(z==4&&nearest()!=96&&dist(g.x,g.y,145,192)<78&&key[ACT]&&blade<=0){talk(895);return;}
 if(z==1&&g.x>904&&!g.toll){
 g.x=911;g.face=3;talk(TOLL);return;}
 if(key[ACT]&&blade<=0&&g.guard!=1&&useTrace())return;
 nearby=nearest();
 if(key[ACT]&&blade<=0){
  int i=nearWard(nearby);if(i>=0){greetWard(i);return;}
 }
 if(key[ACT]&&nearby&&blade<=0){
 if(g.guard==1){say("Finish the lesson with Sir Alden");return;}
 NPC a=obj[nearby];g.face=direction(a.x-g.x,a.y-g.y);
 if(serve(nearby))return;
 if(nearby==KING&&rankOf(&g)<15){refuse(0);return;}
 if(nearby>=FIRST_RELIC){openRelic(nearby-FIRST_RELIC);}
 else if(nearby==72){say((char*)encounter[5]);notice=3.4;}
 else if(nearby>=67&&nearby<FIRST_RELIC){
  tendOpen(nearby);
 }else if(nearby>=64&&nearby<=66){
  talk(nearby);
 }else talk(nearby);}
}


static int X(float x){return 2*((int)x-camx);}
static int Y(float y){return 2*((int)y-camy);}
#include "armour.h"

static void body(int id,int x,int y,int d,int index,int hurt){
 if(x< -128||x>rw+128||y< -70||y>rh+186)return;
 int fightingNpc=(!id&&(duel||g.guard==1))||(id==6&&duel)||(id==3&&g.guard==1);
 if(id&&!fightingNpc)index=0;
 int stride=index<2?index:index<10?(int[]){0,1,2,1,0,-1,-2,-1}[index-2]:0;
 int armY=y-38+(index<2?index:abs(stride));
 // Right hand changes sides across the back. Side views put the far arm behind the torso.
 int right=d==0?1:d==2?-1:d==1?-1:1;
 int held=id==38?17:id==40?19:id==42?16:id==1?14:id==2?17:id==3?16:id==5?12:id==6?21:id==7?19:id==8?20:id==17?13:id==18||id==43?15:id==20?28:id==22?27:id==23?17:!id?heldArt():-1;
 // The fallback staff stays stowed outside combat. Explicitly
 // equipped gear and the arc of an attack are independent of this.
 if(!id&&held==7&&!g.fit[HAND]&&!blade&&!fightingNpc&&!wilds(g.zone)&&!underground(g.zone))held=-1;
 int shield=!id?shieldArt():id==40||id==42||id==38?24:id==7?24:id==22?23:id==3?26:id==23?25:-1;
 if(rw!=256)oval(x,y-5,32,9,0x101729,86);
 int side=d&1;
 int drawing=!id&&rw!=168&&(duel||wilds(g.zone)||underground(g.zone))&&shooting&&blade>0;
 int bow=id?0:fitted(BOW);
 // A weapon already in motion finishes its own animation after changing gear.
 if(!id&&rw!=168&&(wilds(g.zone)||underground(g.zone)||duel)&&blade>0){
  int current=underground(g.zone)&&pit.fighting?fight.attackId:fieldArm;
  if(drawing)bow=current;else held=item(current).art;
 }
 for(int front=0;front<2;front++){
  if(front){
   if(!id)dressed(x,y,d,index,hurt);
   else if(id==6&&duel){
    int row=(id?8:0)+index/10;
    sprite(people,x-128,y-186,256,256,index%10*128,128*(4*row+d),128,128,0,hurt?0xffdfbc:0);
   }else if(!index&&rw>=576)restingSprite(folk[id],x,y,d,id,0);
   else sprite(folk[id],x-64,y-122,128,128,0,d*64,64,64,0,0);

  }
  if(!id&&front&&fitted(CHARM)&&d==2&&index<10){
   Img chain=worn[stock[fitted(CHARM)].art];
   sprite(chain,x-10,y-64+abs(stride),20,21,0,0,chain.w,chain.h,0,0);
  }
  if(bow&&!drawing&&front==(d==0)){
   Img back=worn[stock[bow].art];
   int height=bow==LONGBOW?74:62,width=side?34:bow==LONGBOW?54:36;
   int mid=x+(side?-right*(bow==SHORTBOW?24:25):d==0?-4:bow==SHORTBOW?30:21);
   sprite(back,mid-width/2,y-50-height/2+abs(stride),width,height,0,0,back.w,back.h,d==1,0);
  }
  if(drawing){
   Img a=worn[stock[bow].art];
   int tall=bow==LONGBOW?78:61;
   int dx=side?right*34:d==0?-15:18;
   if(front==(d!=0))sprite(a,x+dx-22,armY-tall/2-7,44,tall,0,0,a.w,a.h,d==1,0);
  }else if(!id&&index>=10){
   sweep(held,x,y,d,index-10,front);
  }else if(id&&fightingNpc&&(index<10||id==3)){
   Img bladeSet=id==6?raider:trainer;
   sprite(bladeSet,x-64,y-122,128,128,(index%10)*64,d*64+front*256,64,64,0,0);
  }else if(held>=0&&(!id||!fightingNpc)&&front==(d==2||d==3)){
   int pole=held==7||(held>=12&&held<=15)||held==19||held==20;
   int grip=x+right*(side?22+stride*3:24);
   if(!id){
    if(d==1)grip=x-24+2*stride;
    if(!side){grip=x+right*(d==0?21:22);armY=y-31+abs(stride);}
   }
   int h=pole?88:held==21||held==28?54:65;
   Img a=mounts[held];
   if(!id)h=gripHeight(held);
   int w=(a.w*h+a.h/2)/a.h;
   // In the east-facing LPC strip the visible glove trails the centre.
   // Offsets are measured at the palm. The crook is three pixels off-centre.
   int palm=!id&&d==3&&index<10;
   if(palm){
    grip=x+(int[]){-14,-14,-4,-11,-17,-21,-22,-19,-13,-9}[index]+3;
    armY=y+(int[]){-32,-33,-29,-33,-35,-33,-31,-32,-35,-34}[index];
   }
   int hand=id?(pole?53:h*79/100):gripPoint(held,h);
   int v=armY-hand;
   // Align the actual shaft at the grip, not the middle of the axe head.
   int l=a.w,r=-1;
   for(int i=0;i<a.w;i++)if(a.p[(hand*a.h/h)*a.w+i]>>24){if(i<l)l=i;r=i;}
   if(r>=l)grip-=right*((l+r+1)*w/(2*a.w)-w/2);
   // Plant the butt on the stride, then carry it through the next step.
   int lean=palm?(pole?-22:-25):right*(pole?8+stride*2:17);
   if(!id&&held==1)lean-=right*16;
   for(int j=0;j<h;j++){
    int dx=lean*(armY-v-j)/h;
    // Keep the shaft continuous. The hand is part of the walking atlas.
    sprite(a,grip-w/2+dx,v+j,w,1,0,j*a.h/h,a.w,1,right<0,0);
   }
  }
  int raised=!id&&rw!=168&&(duel||pit.fighting||wilds(g.zone)||underground(g.zone))&&down[PARRY]&&blade<=0;
  // June carries the shield on the left forearm. The two northbound
  // weapons belong behind the torso even with guard held.
  if(shield>=0&&(!drawing||d!=2)&&front==(drawing?d==0:d==2||d==1||(d==3&&raised))){
   int w=side?18:d==0?27:36,h=shield==24?55:42;
   int sx=x+(side?(d==1?-1:1)*(18-3*stride):-right*23);
   if(!id){
    int kite=shield==40,small=shield==41;
    w=side?15:small?25:kite?32:33;h=small?25:kite?43:34;
    armY=y-30+abs(stride);
    sx=x+(side?(d==1?-1:1)*(19-2*stride):-right*22);
    if(d==1&&!raised)sx=x-3+stride*2;
    if(d==3&&!raised)sx=x+25-stride*2;
    if(!side&&index>=10)sx+=d==2?6:-5;
    if(raised){sx=x+(side?right*31:-right*10);armY-=10;w=side?22:w+5;}
    if(drawing){sx=x-(side?right*16:0);armY=y-47;}
   }
   Img a=id?icons[shield]:worn[shield];
   sprite(a,sx-w/2,armY-h/2-2,w,h,0,0,a.w,a.h,d==1,0);
  }
 }
}
static void figure(int id,int x,int y,int d,int index,int hurt){
 foot=camy+y/2;behind=!id;body(id,x,y,d,index,hurt);foot=behind=0;
}
static int swipe(float f){
 return f>.33?10:f>.26?11:f>.20?12:f>.14?13:f>.075?14:15;}
static void person(int id){
 if(!id){
 int step=blade>0?(shooting?0:swipe(blade)):walking?2+((int)walkTime%8):0;
 figure(0,X(g.x),Y(g.y),g.face,step,inv>1.12);
 return;}
 NPC a=obj[id];
 int vendor=stallOf(id);
 if(vendor>=0){a.x=stands[vendor].x;a.y=stands[vendor].y;a.dir=2;a.who=FIRST_VENDOR+vendor;}
 int d=a.dir,index=0;
 if(dist(a.x,a.y,g.x,g.y)<81&&id!=KING)d=direction(g.x-a.x,g.y-a.y);
 if(id==TOLL&&(duel||won||dialog==706||(dialog>=708&&dialog<=711))){
 d=botdir;a.x=botx;a.y=boty;
 if(botwalk)index=2+(int)(clockgame*9)%8;
 if(warning>0)index=10+(warning<.27);
 if(botblade>0)index=swipe(botblade);}
 if(id==GUARD&&g.guard==1)index=flash>.10?12:warning>0?10+(warning<.33):0;
 if(id==GUARD&&guardtime>0){index=2+((int)(clockgame*9)%8);d=3;}
 int nx=X(a.x),ny=Y(a.y);
 figure(a.who,nx,ny,d,index,id==TOLL&&duel&&flash>.11&&stagger>0);
}
static void sky(int z){
 if(z==15||z==20||z==17||z==22){
  glow(X(z==15?165:z==20?468:z==22?281:231),Y(z==15||z==20?112:138),148,0xff7c21,26+11*sinf(14*now)+5*sinf(27*now));
 }else if(z==8||z==9||z==4){
 if(z==4){glow(X(520),Y(171),117,0xff9c35,24+9*sinf(21*now));glow(X(309),Y(91),185,0x639bd9,18+4*sinf(1.65*now));}
 int u=z==4?406:z==9?335:148,v=z==4?86:z==9?124:132;
 glow(X(u),Y(v),z==4?110:158,0xff7320,28+7*sinf(14*now)+4*sinf(29*now));
 }else if(z==0){
 glow(X(352),Y(94),185,0xffc58a,26);
 for(int k=0;k<4;k++){
  int x=(int[]){209,495,162,542}[k],y=k<2?130:272;
  glow(X(x),Y(y),76,0xff912d,30+8*sinf(13*now+k)+6*sinf(23*now-k));
 }
 }else if(z==1){
 int x=X(467),y=Y(162);glow(x,y,123,0x14efe3,81);glow(x,y,41,0x32ffff,143);
 for(int k=0;k<17;k++){
 float v=fmodf(rng(k)*3+now*.32,1);
 int u=x+sin(now*.42+5*k)*v*65,w=y+58-v*153;
 glow(u,w,11,0x74fff5,77);box(u,w,3,3,0xc9fff1,253*(1-v));}
 if(!g.byreKey){sparkle(X(805),Y(226),4+3*sin(now*4),MILK);glow(X(805),Y(226),36,GOLD,72);}
 }else if(z==2){
 for(int i=0;i<2;i++){
 int x=X(i?570:190),y=Y(205);
 glow(x-124,y-39,107,0xffc65e,35);glow(x+124,y-39,107,0xffc65e,35);}
 if(!g.tracks) sparkle(X(947),Y(260),3+3*sinf(4*now),GOLD);
 }else if(z==7){glow(X(320),Y(99),258,0xffc7db,73);}
 else if(z==3){
 // Cold air rolls out of the black opening along the forest floor.
 float approach=smooth((535-g.y)/319.f);
 glow(X(400),Y(223),246,0x3d7c92,25+16*approach);
 for(int i=0;i<12;i++){
  float t=fmodf(clockgame*.132f+rng(i+72),1);
  int x=X(400+(rng(i+47)-.5f)*(72+109*t)+11*sinf(t*6+i)),y=Y(201+t*82);
  glow(x,y,34+t*66,0x86b9ca,22*sinf(t*PI)*approach);
 }
 float blink=approach*sq(hi(0,sinf(clockgame*.83f)));
 for(int k=-1;k<=1;k+=2)glow(X(405+k*6),Y(169),5,0xfee5ab,124*blink);
 }
 if(z==29)for(int k=0;k<6;k++){
  int x=X(k%2?544:96),y=Y(146+(k/2)*96);
  glow(x,y,135,0xff5210,47+11*sinf(7*now+k));
  for(int i=0;i<7;i++){
   float t=fmodf(now*.55f+rng(i*3+k),1);
   box(x+117*rng(i*7+k)-58+11*sinf(t*4),y+35-t*166,3,4,0xffd177,241*(1-t));
  }
 }
 if(z==30)for(int i=0;i<73;i++){
  int x=X((i%2?425:43)+156*rng(i)),y=Y(103+fmodf(153*rng(i*21)+now*14,151));
  box(x,y,6+rng(i*32)*15,2,0xfff9cf,72+44*sinf(now*2+i));
 }
 if(z==31)for(int i=0;i<17;i++){
  int x=X(53+525*rng(i)+14*sinf(now*.61+i)),y=Y(123+220*rng(2*i)+11*cosf(now*.92+i*3));
  glow(x,y,15,0x95ed47,85+72*sinf(now*2+i));box(x,y,3,3,0xfffc90,174+60*sinf(now+i));
 }
 if(z==33){
  glow(X(320),Y(193),136,g.soulLaw==3?0x4fffb5:0xcf4168,58+23*sinf(now*2));
 }
 // warm shafts of sunlight and cold mist

 for(int x=0;x<rw;x+=2){
 float b=.5+.5*sinf((x+camx*2+now*4)*.017f);
 float c=.5+.5*sinf((x+camx*2+now*3)*.035f+.68f);
 float ray=powf(b,3)*.73f+powf(c,11)*.37f;
 for(int y=0;y<520;y+=2){
 int xx=x+214-(y*3/5);
 if(xx<0||xx>=rw-1)continue;
 int a=(1-y/520.f)*ray*(room?24:z==3?18:46);
 U col=z==0?0xf8ccd7:z==3?0x98d9ea:0xfff4c5;
 U*p=&targetPixels[y*rw+xx];p[0]=mix(p[0],col,a);p[1]=mix(p[1],col,a);p[rw]=mix(p[rw],col,a);p[rw+1]=mix(p[rw+1],col,a);
 }}
 if(!z)fog(414,234,0xb76372,51,0);
 if(z==3)fog(266,382,0x9fb3d7,34,0);
 dust(z?138:139,!z,z?.6:1.16,-camx*2,-camy*2);
}
#include "deep_art.h"
#include "reach_art.h"
#include "battle_art.h"
static int framed(){
 int z=g.zone;
 return z==HALL||z==0|| (z>=4 && z<34 && z!=10);
}
// Fit a full row of shop signs and the road below it. The town camera
// resolves 768 x 384 world pixels beneath the HUD. Keep markers in that space.
static int townView(){return underground(g.zone)||g.zone==REACH||g.zone==10||g.zone==2;}
static int marketView(){return g.zone==2||g.zone==10;}
static int hudX(int x){return framed()?W/2+(x-maps[g.zone].w/2)*576/maps[g.zone].h:marketView()?X(x)*9/14:townView()?X(x)*3/4:X(x);}
static int hudY(int y){return framed()?70+y*576/maps[g.zone].h:marketView()?70+Y(y)*9/14:townView()?70+Y(y)*3/4:Y(y);}
static void resolveRoom(Img room,int xx,int width){
 // Centre samples on source texels. A pixel-art image should keep every
 // source column, including the one-pixel outlines at fractional zoom.
 int x0[W],x1[W],wx[W];
 for(int i=0;i<width;i++){
  int u=((2*i+1)*room.w*128)/width-128;
  x0[i]=u>>8;x1[i]=lo(x0[i]+1,room.w-1);wx[i]=u&255;
 }
 for(int j=0;j<576;j++){
  int v=((2*j+1)*room.h*128)/576-128;
  U *p=room.p+(v>>8)*room.w,*q=p+((v>>8)<room.h-1?room.w:0);
  U *dest=pix+(70+j)*W+xx;
  for(int i=0;i<width;i++)dest[i]=mix(mix(p[x0[i]],p[x1[i]],wx[i]),mix(q[x0[i]],q[x1[i]],wx[i]),v&255);
 }
}
static float standingY(int id){
 if(!id)return g.y;
 if(id>=(int)countof(obj))return townsfolk[id-countof(obj)].y;
 if(id<0)return life[-id-1][2];
 int k=stallOf(id);if(k>=0)return stands[k].y;
 if(id==TOLL&&(duel||won||dialog==706||(dialog>=708&&dialog<=711)))return boty;
 return obj[id].y;
}
static void drawCast(int z){
 int order[countof(obj)+countof(life)+countof(ward)],n=0;
 each(i,rounds)if(rounds[i].z==z)order[n++]=countof(obj)+i;
 order[n++]=0;
 each(i,life)if(life[i][0]==z)order[n++]=-1-i;
 for(int i=1;i<countof(obj);i++)if((human(i)||stallOf(i)>=0)&&visible(i))order[n++]=i;
 for(int i=1;i<n;i++){
  int id=order[i],j=i;
  while(j&&standingY(order[j-1])>standingY(id)){order[j]=order[j-1];j--;}
  order[j]=id;
 }
 for(int k=0;k<n;k++){
  int id=order[k];
  if(id>=(int)countof(obj)){
   int n=id-countof(obj);struct Walker w=townsfolk[n];
   int x=X(w.x),y=Y(w.y);
   if(x>-65&&x<rw+65&&y>=0&&y-128<rh){
    foot=w.y;oval(x,y-5,30,8,INK,78);
    int d=w.cell<4?w.cell:rounds[n].dx?(w.cell<12?1:3):(w.cell<12?0:2);
    int step=w.cell<4?0:1+(w.cell-4)%8;
    if(!step&&rw>=576)restingSprite(folk[FIRST_WALKER+n],x,y,d,FIRST_WALKER+n,0);
    else sprite(folk[FIRST_WALKER+n],x-64,y-122,128,128,step*64,d*64,64,64,0,0);foot=0;
   }
   continue;
  }
  if(id>=0){person(id);continue;}
  int i=-1-id;
  const int *f=life[i];int x=X(herd[i].x),y=Y(f[2]),frames=f[3],w=f[4],h=f[5];
  if(x+w<0||x-w>=rw||y<0||y-2*h>=rh)continue;
  Img im=animals[i];int frame=petFrame(i);
  oval(x,y-3,w*.73,w*.16,INK,72);foot=f[2];
  sprite(im,x-w,y-2*h,w*2,h*2,frame*(im.w/frames),0,im.w/frames,im.h,petFlip(i),0);foot=0;
 }
}
static void world(){
 int z=g.zone;Img a=maps[z];
 if(framed()){
  rw=2*a.w;rh=2*a.h;
  if(rw>1792||rh>1216||rh<576||576*a.w/a.h>W)abort();
  targetPixels=roomPixels;
 }
 if(townView()){rw=marketView()?1792:1536;rh=rw/2;targetPixels=roomPixels;}
 camx=clamp(g.x-rw/4,0,a.w-rw/2);camy=clamp(g.y-rh/4-(townView()?40:19)-(townView()?clamp((g.y-493)*.21,0,42):0),0,a.h-rh/2);
 // Give the trade road a longer sightline above June so the tops of
 // animals and stalls stay in view as he crosses between the two markets.
 if(marketView())camy=clamp(g.y-298+75*smooth((g.y-453)/235.f),0,a.h-rh/2);
 if(underground(z))camy=clamp(g.y-220-(z==39?116*smooth((615-g.y)/188):0),0,a.h-384);
 sprite(a,0,0,rw,rh,camx,camy,rw/2,rh/2,0,0);
 occlusion=depth[z];depthX=camx;depthY=camy;
 if(shooting&&duel&&blade>.2){
  float t=clamp((.39-blade)/.19,0,1);
  icon(55,X(g.x+t*(botx-g.x)),Y(g.y+t*(boty-g.y))-45-15*sin(t*PI),39);
 }
 if(z==1)for(int i=0;i<wounds&&i<16;i++){
  int x=X(blood[i][0]),y=Y(blood[i][1]);
  oval(x,y-2,15,5,0x731b20,197);
  for(int j=0;j<12;j++)oval(x+66*rng(i*17+j)-33,y+24*rng(i*31+j+93)-13,2+j%4,1+j%2,0x801720,206);
 }
 if(z>=14&&z<24){
  int u=X(z<19?320:287);int baseline=(int[]){182,174,179,188,182,202,185,180,183,170}[z-14];foot=baseline;
  sprite(folk[FIRST_SHOP+z-14],u-64,Y(baseline)-122,128,128,0,128,64,64,0,0);
  foot=0;
 }
 if(z==10){
  for(int j=0;j<78;j++){
   int x=X(rng(j*4)*a.w+5*sin(clockgame+j)),y=Y(844+33*rng(j+89));
   box(x,y,5+11*rng(j),2,0xc2faff,48+45*sin(clockgame*2+j));
  }
 }
 if(underground(z)){deepActor(z-34,0);person(0);deepActor(z-34,1);}
 else {
  if(!z){
   int x=X(traces[3].x-39),y=Y(traces[3].y)-29;
   glow(x,y,91,0xda9746,54);doll(x,y,93);
  }
  if(z==5)plate(findings[AXE_HEAD],X(105),Y(324),91);
  if(z==13)plate(findings[BRASS_KEY],X(326),Y(364),86);
  if(z==9)plate(findings[MALLET],X(516),Y(282),88);
  if(z==12)plate(findings[AMBER],X(711),Y(289),88);
  if(z==11)plate(findings[MALLET],X(186),Y(376),89);
  if(z==25)plate(findings[BRASS_KEY],X(534),Y(300),76);
  int hunting=wilds(z)&&!duel&&!won&&g.guard==2;
  if(z==REACH)riverLight();
  if(z==HALL)guildLight();
  if(hunting)patrolArt(6,0);
  drawCast(z);
  if(hunting)patrolArt(6,1);
 }
 if(underground(z))deepGlow(z-34);else sky(z);
 if(g.moth){
  int mx=X(g.x)+55*cosf(now*1.83f),my=Y(g.y)-99+12*sinf(now*3.8f),mw=12+13*fabsf(sinf(now*9));
  glow(mx,my,48,0x76ff99,83);sprite(tokens,mx-mw/2,my-10,mw,21,0,0,64,64,cosf(now*1.83f)<0,0);
 }
 if(flash>0){
 int x=X(fx),y=Y(fy);
 glow(x,y,74,0xffc764,109*flash/.22);
 for(int i=0;i<13;i++){float k=(.22-flash)*(227+155*rng(i));int u=x+k*cos(i*2.4),v=y+k*sin(i*2.4);
 line(u,v,x+k*.77*cos(i*2.4),y+k*.77*sin(i*2.4),GOLD,2);diamond(u,v,2,MILK);}}
 if(framed()||townView()){
  int ww=townView()?W:576*a.w/a.h,xx=(W-ww)/2;
  Img roomImage={rw,rh,targetPixels};targetPixels=pix;rw=W;rh=H;

  rect(0,0,W,H,0x08121b);
  // Darkened returns, kept outside the room and away from the walk mask.
  for(int k=0;k<2;k++){
   int x0=k?xx+ww:0;
   for(int y=70;y<H;y++)for(int x=0;x<xx;x++){
    U c=a.p[((y-70)*a.h/578)*a.w+(x%32)];
    dot(x0+x,y,mix(0x08121b,c,20));
   }
  }
  resolveRoom(roomImage,xx,ww);
  if(marketView()){
   fog(70,49,0x08121b,235,1);
   if(camy+rh/2<a.h)fog(599,47,0x08121b,184,0);
  }
 }
 if(inv>1.04)box(0,0,rw,rh,0xe4433d,54*(inv-1.04)/.18);
}
static const char*goal(){
 if(underground(g.zone))return deepGoal(g.zone-34);
 if(!g.mission&&g.zone<28&&g.watch){
  if(g.zone==4)return pipTrail(&g)&&!g.moth?"The last knock    /    White hide in the attic":"Take the south stairs down to the taproom";
  if(g.zone==17)return "Leaving returns your key. Take the high road west to the keep.";
  if(g.zone==10&&!g.leave)return "Take Perrin's writ west to the castle gate";
  if(g.zone==10&&(!g.duty||g.duty==2))return "Follow the main road west to the lower court";
  if(g.zone==7&&workTarget()!=18&&workTarget()!=30)return "P   Play the spirit organ     E   Speak or read";
  if(g.zone!=0)return jobGoal(&g);
 }
 if(g.zone==7)return "P   Play the spirit organ     E   Speak or read";
 if(pipTrail(&g)&&!g.moth&&g.zone<28)return "The last knock    /    White hide in the Brass Hart attic";
 if(g.zone==REACH)return "West bank guild    /    Mondu east";
 if(g.zone==HALL)return "Sell trophies at the weighing desk";
 if(g.zone>=28)return "Listen for the dead    /    E at the south steps to return";
 if(g.zone==24)return "South to the High Gallery";
 if(g.zone>=25)return "E by the bed to rest    South to reception";
 if(g.zone==17)return !g.mission?"South to Aster. Go north, then west to court.":"Your key admits one room    South to Aster";
 if(g.zone==22)return "Your room lies to the north    E at the door";
 if(g.zone>=14)return "E to trade or inspect    South steps to leave";
 if(g.zone==4)return g.watch?"South stairs to the taproom":"Three days' wages. Four copper paid for the attic.";
 if(g.zone==5)return portraitCount()<4?"E    Inspect a portrait      South    Crown landing":"Take the south stair to the Crown landing";
 if(g.zone==12)return !g.mission?"West door    Seek the King":g.guard!=2?"West door    See Sir Alden":"South stair    Descend to the lower court";
 if(g.zone==13)return g.guard==2?"South steps    Cross the capital":"North stairs    Return to the King's floor";
 if(g.zone>=6&&g.zone<=9)return "Press E at the south steps to leave";
 if(g.zone==10&&!g.mission)return "North to the main road, then west to the castle";
 if((g.zone==2||g.zone==10)&&g.y>518)return "Enter a shop with E    North to the main road";
 if(g.zone==10)return g.guard!=2?"West to the castle    East to the city gate":"Head east through the market to the gate";
 if(g.zone==11)return g.guard!=2?"Go west to the King and Sir Alden":!g.pass?"Show your writ to Captain Brann":g.pass==1?"Speak with Hugh farther east":"Go east into the forest";

 if(g.zone==0){
 if(!g.mission)return "Go north and speak to the King";
 if(!g.guard)return "Meet Sir Alden down the carpet";
 if(g.guard==1)return "Strike, parry, then counter";
 return "Press E at the south steps";}
 if(g.zone==1)return duel?"Disarm the highwayman":"Go east to the Drowned Reach";
 if(g.zone==2)return g.mission==3?"Go east past the cattle shed":g.news?"Gather clues or return to Kirodu":"Find Kirodu by the village well";
 return "Go north to the cave mouth";}
static void mark(int x,int y,const char*s){
 int w=len(0,s)+36;x=clamp(x,w/2+6,W-w/2-6);
 ribbon(x-w/2,y-19,w,38,224);
 center(0,x,y,s,CREAM);}
static void hud(){
 const char *s=goal();
 fog(0,128,0x08151e,208,1);
 text(2,35,34,places[g.zone],GOLD);
 text(0,35,66,s,CREAM);text(0,395,34,"J   Journal    I   Gear    Tab   Menu",CREAM);
 if(wilds(g.zone)&&!duel&&!won&&g.guard==2)huntHud();
 if(g.zone==HALL&&byBroker())mark(576,555,"E    Maud   /   Sell monster trophies");
 if(g.zone==2||g.zone==10){
 each(i,doors)if(doors[i].from==g.zone&&doors[i].to>=14&&doors[i].to<24){
  int x=hudX(doors[i].x),y=hudY(573);
  if(x>110&&x<W-110&&y>108&&y<520)mark(x,y,places[doors[i].to]);
 }
 int lanes[]={335,1034,1225,1505,340,755};
 for(int j=g.zone==2?4:0;j<(g.zone==2?6:4);j++){
  int x=hudX(lanes[j]),y=hudY(459);
  if(x>86&&x<W-86&&y>120&&y<520)mark(x,y,"Shops   S");
 }
 }
 for(int i=82;i<=84;i++)if(visible(i)){
  int x=hudX(obj[i].x),y=hudY(obj[i].y)-84;
  if(x>62&&x<W-62&&y>103&&y<521&&dist(g.x,g.y,obj[i].x,obj[i].y)>70)
   mark(x,y,"Feed");
 }
 int portal=gateNear();
 if(!duel&&!won&&g.guard!=1&&traceMarks(portal))return;
 if(g.zone==5||g.zone==12||g.zone==13||g.zone==17||g.zone==22){
  each(j,doors)if(doors[j].from==g.zone){
   Passage a=doors[j];
   int u=hudX(a.x),v=hudY(a.y)-45;
   if(a.x==448){v=a.y<220?hudY(122):hudY(a.y)-21;}
   const char*label=a.x!=448?a.label:a.to==5?"Up   III":a.to==12?(g.zone==13?"Up   II":"Down   II"):a.to==13?"Down   I":"Market";
   int pad=22+len(0,label)/2;
   if(u>pad&&u<W-pad&&v>103&&v<527&&j!=portal&&dist(u,v,hudX(g.x),hudY(g.y)-52)>112)mark(u,v,label);
  }
 }
 for(int i=27;i<(int)countof(obj);i++)if(visible(i)&&!human(i)&&!(i>=37&&i<=46)){
  int u=hudX(obj[i].x),v=hudY(obj[i].y)-46;
  if(u>13&&u<W-13&&v>101&&v<H-15&&dist(u,v,hudX(g.x),hudY(g.y)-47)>47)sparkle(u,v,4+3*sinf(now*4),GOLD);
 }
 if(portal>=0&&g.guard!=1&&!duel){
  char b[110];sprintf(b,"E    %s",doors[portal].label);int py=hudY(g.y)>525?hudY(g.y)-157:590;if((g.zone==17||g.zone==22)&&!lodgingAllowed(&g,doors[portal].to))sprintf(b,"E    %s    /    Locked",doors[portal].label);else if(!palaceAllowed(&g,doors[portal].to))sprintf(b,"E    %s    /    Request leave",doors[portal].label);
  mark(576,py,b);
  if(notice>0)mark(576,py==562?608:py-46,toast);
  return;
 }
 int id=nearest(),focus=workTarget();
 if(focus&&visible(focus)&&id!=focus){
  int x=hudX(obj[focus].x),y=hudY(obj[focus].y)-(human(focus)?99:51)+3*sinf(now*3);
  if(x>14&&x<W-14&&y>105&&y<H-14){diamond(x,y,10,INK);diamond(x,y,7,GOLD);diamond(x,y,3,INK);}
 }
 if(g.guard==1){
  if(practiced==1)mark(576,468,warning<.39?"F    Parry now":"Wait for Alden to swing");
  mark(576,587,dist(g.x,g.y,389,435)>59?"Step close to Alden":practiced==1?"Press F just as his blade falls":practiced==2?"Space    Counterattack":"Space    Strike his guard");
 }
 else if(duel){
  int left=340;
  ribbon(286,78,580,68,232);
  center(2,576,99,duel>12?"Highwayman   /   The toll":duel>6?"Highwayman   /   The cleaver":"Highwayman   /   Last breath",GOLD);
  for(int i=0;i<18;i++)box(left+i*26,120,23,8,i<duel?0xd76c52:0x563334,255);

  const char *hint=stagger>0?toast:warning>0?
    (attack==2?"Feint    Wait":warning<.16?"F    Parry now":attack==1?"Heavy blow    Dodge or parry":"Cut    Ready your guard"):
    botblade>.23?"F    Parry now":breakTime>0?(duel>6?"He grips the hilt with both hands":"Watch for a feint"):
    notice>0?toast:fitted(GUARDIAN)&&down[PARRY]?"Shield raised":roll>0?"Recovering footing":"Watch his blade";
  if(warning>0||botblade>.23){
   glow(hudX(botx),hudY(boty)-61,83,attack==2?GOLD:0xff4616,89);
   box(406,505,340,5,0x311c18,241);
   box(406,505,340*clamp(1-(warning>0?warning+.19:botblade-.20),0,1),5,attack==2?GOLD:MINT,255);
  }
  mark(576,543,hint);
  mark(576,596,fitted(BOW)?"Space   Strike      B   Shoot      F   Parry      Shift   Dodge      Q   Heal":"Space   Strike       F   Parry       Shift   Dodge       Q   Heal");
 }
 else{
 int local=nearWard(id);
 if(local>=0){
  char b[96];sprintf(b,"E    %s    /    %s",ward[local].name,ward[local].trade);
  mark(576,hudY(g.y)>521?141:579,b);
 }else if(id){
 NPC a=obj[id];char b[96];int animal=petAt(id);
 if(id==focus&&id==CHAMBERLAIN)sprintf(b,"E    %s    /    %s",a.label,g.duty==2?"Report":g.duty?"Recall warrant":"Request work");
 else if(id==focus)sprintf(b,"E    %s    /    Warrant",a.label);
 else if(id>=37&&id<=46&&g.drop==id-36)sprintf(b,"E    Deliver to %s",keepers[id-37].name);
 else if(id==65&&g.favour[2]>=2)sprintf(b,"E    Pack cheese for 1 copper");
 else if(id>=17&&id<=20&&befriended(id-17)&&g.favour[id-17]<2)sprintf(b,"E    %s   /   %s",a.label,!g.favour[id-17]?"New errand":fulfilled(id-17)?"Give report":"Errand");
 else if(animal>=0)sprintf(b,"E    Tend %s",petTitle(animal));else sprintf(b,"E    %s",a.label);
 int x=clamp(hudX(a.x),128,W-128),y=hudY(a.y)-(id>=SHRINE?106:131);
 if(y<122||id>=SHRINE||abs(y-hudY(g.y)+47)<73){
  x=576;y=notice>0?533:589;
  if(hudY(g.y)>y-18&&abs(hudX(g.x)-576)<215)y=hudY(g.y)-143;
 }
 mark(clamp(x,150,W-150),y,b);
 }else{
 int m=g.zone==0?(!g.mission?KING:!g.guard?GUARD:0):g.zone==2&&g.mission<3?CHIEF:0;
 if(m&&abs(hudX(obj[m].x)-W/2)<480&&hudY(obj[m].y)>214&&hudY(obj[m].y)<613){
 int x=hudX(obj[m].x),y=hudY(obj[m].y)-121+4*sinf(now*3);
 diamond(x,y,10,INK);diamond(x,y,8,GOLD);diamond(x,y,4,INK);}
 }
 if(notice>0)mark(576,587,toast);
 else if(id)return;
 else if(g.zone==5&&headtime>0)mark(576,587,"E   Doors and stairs       Shift   Run");
 else if(g.zone==4&&dist(g.x,g.y,145,192)<78)mark(576,587,"E    Rest in the rented bed");
 else if(!g.mission&&g.zone==4)mark(576,587,"WASD or arrows   Walk       Shift   Run       E or Enter   Speak");
 else if((g.zone<4&&g.y<500&&!id&&headtime>0)||(!g.guard&&g.zone==0&&g.y<341)){mark(576,590,g.zone==0?(g.mission?"Walk south along the carpet to Sir Alden":"Go north to the throne"):g.zone==1?"Explore the spring and the cart on the east road":g.zone==2?"Look for the well east of the thatched cottage":"Follow the path north");}
 }
}
typedef struct {int x,y,w,h;} AnswerRect;
static AnswerRect answers[5];
static int paintedDialog,answerCount;
static void answerArea(int x,int y,int w,int h){
 if(answerCount<countof(answers))answers[answerCount++]=(AnswerRect){x,y,w,h};
}
#include "speech.h"
#include "witness.h"
#include "pause_art.h"
static void ending(){
 world();box(0,0,W,H,0,smooth(age/.88)*256);
}
#include "field.h"
#include "counter_art.h"
#include "gallery.h"
static void draw(){
 paintedDialog=dialog;answerCount=0;
 if(mode==TALE){film();return;}
 if(mode==ENDING){ending();return;}
 if(menu==1){drawPause();return;}
 if(underground(g.zone)&&pit.fighting&&!menu){drawTrial(g.zone-34);return;}
 world();if(menu==REFLECT){conversation(0,"June",thought,NULL,0,NULL);return;}
 if(menu==GUILD_TRADE||menu==TROPHY_BAG)drawGuild();else if(atCounter()||viewCargo())drawCounter();else if(underground(g.zone)&&menu!=2)deepHud(g.zone-34);else if(trading())inventory();else if(dialog){if(dialog==WARD_TALK)wardSpeech();else if(dialog>=OFFER_WORK)speech();else if(dialog>=READ_RELIC)showRelic();else if(!reading())speech();}else if(menu==2)inventory();else if(menu==3)hymn();else if(menu==4)tendDraw();else if(menu>=5&&menu<=7)traceDraw();else hud();
 if(!dialog&&!menu)instruments();if(!menu&&fade>0)box(0,0,W,H,0x051019,256*smooth(fade/.58));
}
#include "controls.h"
#include "win.h"

