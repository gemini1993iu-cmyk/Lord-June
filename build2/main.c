#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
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
static U pix[W*H];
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
static Img fonts[9],people,steel,maps[12],masks[12],flame,cow,bird,tex[10],bg[14];
static byte *widths[9];
static inline U mix(U a,U b,int k){
 U s=256-k;
 return ((((a&0xff00ff)*s+(b&0xff00ff)*k)>>8)&0xff00ff)|((((a&0xff00)*s+(b&0xff00)*k)>>8)&0xff00);
}
static inline U rgb(float r,float g,float b){return ((U)clamp(r,0,255)<<16)|((U)clamp(g,0,255)<<8)|(U)clamp(b,0,255);}
static inline U tint(U c,float r,float g,float b){return rgb((c>>16&255)*r,(c>>8&255)*g,(c&255)*b);}
static inline void dot(int x,int y,U c){if((unsigned)x<W&&(unsigned)y<H)pix[x+y*W]=c;}
static void box(int x,int y,int w,int h,U c,int a){
 int x1=lo(x+w,W),y1=lo(y+h,H);x=hi(x,0);y=hi(y,0);
 for(int j=y;j<y1;j++){U*p=pix+j*W;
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
 for(int j=hi(0,y-r);j<lo(H,y+r);j++)for(int i=hi(0,x-r);i<lo(W,x+r);i++){
 int d=(i-x)*(i-x)+(j-y)*(j-y);if(d>=r*r)continue;
 int l=a*sq(1-d/(float)(r*r));U*p=pix+j*W+i;
 *p=rgb((*p>>16&255)+((c>>16&255)*l>>8),(*p>>8&255)+((c>>8&255)*l>>8),(*p&255)+((c&255)*l>>8));
 }}
static void sprite(Img im,int x,int y,int w,int h,int u,int v,int sw,int sh,int flip,U color){
 for(int j=hi(0,-y);j<lo(h,H-y);j++){
 U *q=im.p+(v+(j*sh)/h)*im.w+u,*p=pix+(j+y)*W;
 for(int i=hi(0,-x);i<lo(w,W-x);i++){
 U b=q[((flip?w-1-i:i)*sw)/w],a=b>>24;if(!a)continue;if(color)b=color;
 p[i+x]=a==255?b:mix(p[i+x],b,a);
 }}}
static int len(int f,const char*s){int w=0;for(;*s&&*s!='\n';s++)w+=widths[f][*s-32];return w;}
static void text(int f,int x,int y,const char*s,U c){
 int h=fonts[f].h/6;
 for(;*s&&*s!='\n';s++){
 int j=(int)*s-32;if((unsigned)j>=96)continue;
 if(j)sprite(fonts[f],x-3,y-h/2,h,h,(j%16)*h,(j/16)*h,h,h,0,c);
 x+=widths[f][j];}}
static void center(int f,int x,int y,const char*s,U c){text(f,x-len(f,s)/2,y,s,c);}
static void title(int f,int x,int y,const char*s,U c){center(f,x+2,y+3,s,0x180e20);center(f,x,y,s,c);}
static void fog(int y,int h,U c,int a,int reverse){
 for(int j=0;j<h;j++)box(0,y+j,W,1,c,a*smooth((reverse?h-j:j)/(float)h));
}
#define SOUNDS 63
static int room,woodEcho;static void preload();static void skyline();
typedef struct{short*p;int n,ch;} Clip;
typedef struct{int id,pos;float v,target;int loop;} Voice;
static Clip clips[SOUNDS];static Voice voices[24];
static void sound(int id,float v){static int next=4;voices[next++]=(Voice){id,0,v,v,0};if(next>=24)next=4;}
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
static void audio(short*out,int n){
 static float delay[2][4391]; static int phase;
 for(int i=0;i<n;i++){
 float l=0,r=0;
 each(j,voices){Voice*s=voices+j;if(!s->target&&!s->v)continue;
 Clip c=clips[s->id];if(!c.n)continue;
 if(s->pos>=c.n){if(!s->loop){s->v=s->target=0;continue;}s->pos=0;}
 if(s->loop)s->v+=clamp(s->target-s->v,j%2?-.000020:-.000025,j%2?.000016:.000024);
 float vol=s->v*.25f*volume[j<4?j%2:2];int u=s->pos++*c.ch;
 float v=c.p[u],w=c.p[u+c.ch-1];
 if(s->id==6)w=v=clamp(v*4.2f,-16600,16600);
 float pan=c.ch==2?0:(j==1||j==3)?.12f:(s->id%2?.15f:-.15f);
 l+=v*vol*(1-pan);r+=w*vol*(1+pan);}
 float dl=delay[0][phase],dr=delay[1][(phase+1104)%4391];
 delay[0][phase]=r+dr*.27;delay[1][phase]=l+dl*.3;phase=(phase+1)%4391;
 l+=dl*(room?.109:woodEcho?.154:.029);r+=dr*(room?.124:woodEcho?.126:.032);
 out[i*2]=muted?0:clamp(l,-32500,32500);out[i*2+1]=muted?0:clamp(r,-32500,32500);
 }}
static void init(){
#ifndef _WIN32
 FILE*f=fopen("june.pak","rb");fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);assets=malloc(n);fread(assets,1,n,f);fclose(f);
#else
 assets=(Asset*)pack_data;
#endif
 char b[64];each(i,fonts){sprintf(b,"font%d.png",i);fonts[i]=load(b);sprintf(b,"font%d.dat",i);widths[i]=get(b)->data;}
 preload();skyline();flame=load("flame.png");cow=load("cow.png");bird=load("bird.png");
 each(i,maps){sprintf(b,"zone%d.png",i);maps[i]=load(b);sprintf(b,"solid%d.png",i);masks[i]=load(b);}
 each(i,clips){sprintf(b,"s%d.ogg",i);Asset*a=get(b);int sr,ch;
 clips[i].n=stb_vorbis_decode_memory(a->data,a->size,&ch,&sr,&clips[i].p);clips[i].ch=ch;
 if(sr!=24000||(ch!=1&&ch!=2)||clips[i].n<=0){fprintf(stderr,"error %s\n",b);exit(1);}}
}
enum {UP,DOWN,LEFT,RIGHT,ACT,HIT,DASH,ESC,TAB,SKIP,MUTE,FULL,TRACKS,NATURE,EFFECTS,KEYS};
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
#include "puppet.h"
#include "overture.h"
static void film(){
 cinematic();
 if(page==0){
 fog(69,491,0x06141c,246,0);rect(0,560,W,88,0x06141c);
 title(3,576,248,"The Legend of",CREAM);title(5,576,324,"Lord June",CREAM);
 rule(576,394,239);
 for(int j=0;j<1+hasSave;j++){
 const char *label=!hasSave?"Begin the tale":j?"Begin anew":"Continue";
 int y=477+46*j;if(j==choice){int w=len(2,label)/2+27;diamond(576-w,y,4,GOLD);diamond(576+w,y,4,GOLD);}
 center(2,576,y,label,j==choice?GOLD:SILVER);}
 center(0,576,606,hasSave?"Arrows   Choose       Enter   Select       Esc   Quit":"Enter   Begin        F11   Full screen        Esc   Quit",SILVER);
 }else{
 fog(302,332,0x060e15,252,0);rect(0,634,W,14,0x060e15);
 Cut c=cuts[page];int h=*c.bottom?510:531;
 title(1,W/2,h,c.top,CREAM);title(1,W/2,h+36,c.bottom,CREAM);
 box(80,585,992,1,GOLD,83);box(80,585,992*(page-1+lo(1,age/c.t))/(countof(cuts)-1),2,GOLD,210);
 if(page<3||stopped){
 text(0,80,612,"Left   Back       Enter   Next       Tab   Skip",SILVER);
 text(0,889,612,stopped?"Space   Resume":"Space   Pause",GOLD);}
 }
 if(age<.21)box(0,0,W,H,0x050d13,216*(1-smooth(age/.21)));
}
typedef struct{
 int version,zone;float x,y;
 int face,hp,maxhp,mission,guard,shrine,bell,herb,potion,witness,tracks,thanks,cut,fallen,outcome,wind,scored;
 int toll,oath,clue,news,watch,page,loaf,song,pin,secret,pass,word,ballad;
} Save;
static Save g;
#include "save.h"
static int speaker,melody,dialog,menu,nearby,camx,camy,walking,duel,botdir,botwalk,struck,botstruck,practiced,stepid,paused,won;
static float guardtime,clockgame,walkTime,walkbeat,blade,inv,post,botx,boty,botblade,cooldown,warning,stagger,flash,stun,fx,fy,notice,fade,since,headtime,endtime;
static char toast[160];
static void say(char*s){snprintf(toast,sizeof toast,"%s",s);notice=2.7f;}
static void talk(int j){speaker=j==90?16:j==205||j==202?3:j==707?3:j==706?6:j;dialog=j;choice=0;walking=0;flash=0;blade=0;notice=0;since=0;headtime=0;sound(18,.044);}
static void closeTalk(){dialog=choice=0;save(1);}
static void zone(int z,int x,int y,int dir){
 g.zone=z;g.x=x;g.y=y;g.face=dir;walking=0;
 notice=blade=botblade=flash=inv=since=post=stun=warning=0;duel=won=0;fade=.58f;headtime=2.3f;
 save(1);}
static const char*places[]={"The King's Hall","The King's Way","Mondu","Lorkarada","June's quarters","The long gallery","Royal archives","The chapel","Castle kitchen","The forge","Aster   /   The capital","The east gate"};
static const char*names[]={"Lord June","The King","Chief Kirodu","Sir Alden","Mara","Dame Elsin","The stranger","Royal watch","Oswin","Omnia's spring","The broken cart","The village well","The cattle shed","The east road","Cave of Lorkarada","Sign","Perrin","Master Orin","Sister Linnet","Bess","Hobb","Edrin","Captain Brann","Hugh","Sabine","Steward Morley","Rafe"};
enum {KING=1,CHIEF,GUARD,MARA,ELSA,TOLL,WATCH,FARMER,SHRINE,CART,WELL,TRACE,SIGN,CAVE,ROAD};
typedef struct{int z,x,y,who,dir;char*label;} NPC;
static NPC obj[]={
 {-1},{0,352,170,1,2,"The King"},{2,587,291,2,2,"Chief Kirodu"},{0,389,435,3,0,"Sir Alden"},
 {2,858,292,4,1,"Mara"},{2,191,294,5,2,"Dame Elsin"},{1,990,303,6,1,"Stranger"},
 {0,437,208,7,1,"Watchman"},{2,726,413,8,0,"Oswin"},{1,467,227,9,0,"Pray"},
 {1,801,253,10,0,"Search the cart"},{2,478,338,11,0,"The well"},{2,940,262,12,0,"Study the straw"},
 {2,1146,296,13,0,"Read sign"},{3,401,222,14,0,"Inspect the cave"},{1,1241,254,13,0,"Read sign"},
{4,376,244,16,1,"Perrin"},{6,351,214,17,2,"Master Orin"},{7,370,224,18,2,"Sister Linnet"},
{8,377,240,19,1,"Bess"},{9,354,245,20,2,"Hobb"},{10,1158,291,21,2,"Edrin"},
{11,343,300,22,2,"Captain Brann"},{11,680,298,23,2,"Hugh"},
{10,647,290,24,2,"Sabine"},{5,292,291,25,2,"The steward"},{10,1455,407,26,0,"Rafe"},
{4,486,231,0,0,"Read note"},{8,156,234,0,0,"Inspect the pie"},{5,892,239,0,0,"Read the brass plate"},
{7,320,165,0,0,"Sheet music"},{8,515,347,0,0,"Read the ledger"},{9,111,218,0,0,"Tiny sword"},{6,508,333,0,0,"Royal decree"}};
static int human(int i){return (i>0&&i<=8)||(i>=16&&i<=26);}
static void play(int fresh){
 speaker=0;
 guardtime=0;obj[GUARD].x=fresh||g.guard!=2?389:425;
 mode=GAME;menu=dialog=choice=paused=practiced=0;
 if(fresh){g=(Save){.version=226,.hp=3,.maxhp=3};zone(4,287,255,3);sound(57,.42);}
 else{zone(g.zone,g.x,g.y,g.face);if(g.guard==1)talk(205);}
 age=0;}
static int visible(int i){return obj[i].z==g.zone&&(i!=TOLL||!g.toll);}
static int nearest(){
 int win=0;float best=71;
 for(int i=1;i<(int)countof(obj);i++)if(visible(i)){
 NPC a=obj[i];float d=dist(g.x,g.y,a.x,a.y);
 if(i==CAVE)d-=16;
 if(d<best){best=d;win=i;}}
 return win;}
typedef struct{int who;const char *s,*a,*b,*c;} Speech;
#define S(w,...) return(Speech){w,__VA_ARGS__}
static Speech lines(int n){
 switch(n){
#include "tales.h"
 case WATCH:S(7,"She ran here all the way from Mondu. Would take a horse half a morning, that road.");
 case KING:if(g.mission)S(1,"Seek Chief Kirodu by the well in Mondu. Go south past Sir Alden and cross the capital.");
 S(1,"June, dost thou remember the bells of Mondu? We heard them from these steps.");
 case 101:S(1,"For three nights their cattle have vanished. Go to Mondu. Find out why.");
 case 102:S(0,"I shall go to Mondu, my liege.","I swear to guard the folk with my life.","Who brought thee word?","Might I have provisions for the journey?");
 case 103:S(1,"Then take my favour. May it give thee heart, as thy vow hath given me.");
 case 104:S(1,"A herder named Mara. Her calf was taken last night. She heard a voice she knew, yet dared not name it here.");
 case 105:S(1,"I gave her my word that thou wouldst hear her in private. Find her by the cattle shed.");
 case 106:S(1,"Take two flasks of the court physician's cordial. A sip will mend a cut. The east road hath its share of thieves.");
 case 107:S(1,"Chief Kirodu awaits thee by the well. See Sir Alden in this hall before thou settest out.");
 case GUARD:
 if(!g.mission)S(3,"First attend the King, my lord. I shall wait here.");
 if(g.guard==2)S(3,"Keep thy blade sheathed among friends. Leave by the south stair, then head east through the city.");
 S(3,"A carter came through with a cut purse and a fine black eye. A man in a red hood barred his way by the old spring.");
 case 201:S(3,"Let us try thy sword arm ere thou goest. Come within a blade's reach and strike my guard twice. I shall hold still.");
 case 205:S(3,"Two clean blows on my guard, my lord. Step close. I shall hold still.");
 case 202:S(3,"Well struck. Watch a man's shoulders. When he draws back, step away. Once his blade passes, close in and strike.");
 case 203:S(3,"And June, if words can win the road, spare the man. Hunger makes a poor fool of many a good soul.");
 case SHRINE:S(9,"Yellow flowers float upon the spring. Someone has carved a prayer into the stone.","Wash my hands in the spring.","Read the prayer.","Leave the flowers undisturbed.");
 case 301:S(9,g.shrine?"Cool water closes thy cuts.":"The water is warm as sunlight. Thy strength returns and a little of it stays with thee.");
 case 302:S(9,"\"Good Omnia, bless us. Keep us safe till we find one another.\" Beneath it, two small hands are cut into the stone.");
 case CART:if(g.bell)S(10,"A rut leads east. Someone drove the wheel hard over a stone.");
 S(10,"A little brass bell lies under the axle. The name Clover is cut into its rim. A severed strap still clings to it.");
 case 303:S(0,"A farm bell on the King's Way? The leather was cut with a blade. I shall ask its owner.");
 case ROAD:S(13,"East to Mondu. A notice reads, \"Lost, one brown calf. Answers to Clover. Ask for Mara by the shed.\"");
 case TOLL:S(6,"Hold there, silks. The King may own this road, but I own the next ten paces. Hand over thy purse.");
 case 701:S(0,"I have business in Mondu.",g.bell?"This bell lay under the cart. Explain.":"What wouldst thou buy with my purse?",g.potion?"Take a cordial. Fetch a fair price for it.":"By the King's seal, stand aside.","Draw thy sword.");
 case 702:S(6,g.bell?"I swear I never touched a calf! That bell fell off a cart at dawn. The driver sat as stiff as a corpse. Even his horse wore cloth upon its hooves.":"Bread. My brother and I have had none for two days. We saw a cart of cattle at dawn and begged a cup of milk.");
 case 703:S(6,"We heard lowing from the cart. When I lifted the cloth, there was nothing underneath. I ran till my boots split.");
 case 704:S(0,"Go to the castle. Sir Alden will find thee a loaf and an honest day's work. Let the next traveller pass in peace.");
 case 705:S(6,g.potion?"My brother needs that more than coin. Keep thy purse. I'll take him home.":"The King's own seal? I know better than to cross the watch. Pass, my lord.");
 case 706:S(6,"Enough! I yield. I shall give back what I took from the carter. Thou hast my word.");
 case 707:S(3,"Easy, June. A carter found thee winded by the spring. Rest a moment, then try the road again.");
 case MARA:
 if(g.bell==2)S(4,"When Clover comes home, she shall hear her little bell ere she sees me.");
 if(g.bell==1)S(4,"Clover's bell! I know the nick in the rim. May I hold it, my lord?","Keep it, Mara. Tell me what happened.","I need it as proof. What didst thou hear?");
 if(g.witness)S(4,"I keep trying to call her. Since that night I can scarce bear to hear my own voice.");
 S(4,g.oath==2?"The King sent thee to hear me? Then I may speak at last.":"Our calf Clover came running whenever I called. Last night she ran to someone else.","Tell me what thou heardest.","Where was Clover kept?");
 case 401:S(4,"Oh, I missed that sound. Here, take my cordial in thanks. There is something else thou shouldst know.");
 case 402:S(4,"I heard my own voice call her, soft as milk. Only I was in bed, my lord. And the voice came from under the ground.");
 case 404:S(4,"In the shed just east of me. Her hoofprints are still there. They stop in the middle of the straw.");
 case ELSA:if(g.thanks)S(5,"Old bones tell me when rain is coming. They tell me something else today. I would keep away from the hill.");
 S(5,"No beast could undo those buckles. If thou goest near that hill, at least take a cordial.","Gladly, Dame Elsin.","Save it for the villagers.");
 case 501:S(5,"There. One draught will ease thy hurts.");
 case FARMER:S(8,"I've but one milk cow left. I keep her here in the open. The last three were taken from a locked shed.");
 case TRACE:S(12,"Small hoofprints lead into the shed. The last pair sink deep, as if a great weight pulled the calf down. No tracks lead out.");
 case WELL:S(11,"Thy cup scrapes stone. Far below, something scrapes in answer. The clear water restores thy strength.");
 case SIGN:S(13,"North beyond the east fields lies the Cave of Lorkarada. By order of Chief Kirodu, no herds shall graze there.");
 case CHIEF:
 if(g.mission==3)S(2,"East past the cattle shed, then north up the hill. Take care, my lord. The cave swallows sound.");
 if(g.news)S(2,"Hast thou found anything, my lord? My hands shake so that I can scarce hold the keys.");
 S(2,"L-Lord June? Kirodu, chief of Mondu. Forgive me. I have dropped my keys again.");
 case 601:S(2,"We blamed the wolves. We barred the shed and set a watch. Two more cows were gone by dawn.");
 case 602:S(2,"A wolf gnawed its own paw to escape our snare. Even the beasts fear this place.");
 case 603:S(0,"Steady now, Kirodu.",g.witness?"Mara heard a voice below the ground.":g.tracks?"The hoofprints end inside the shed.":g.page==3?"There is a road beneath the well.":g.clue?"A man on the road heard a hollow cart.":g.bell?"I found Clover's bell on the road.":"Tell me what thou sawest that night.","Gather thy folk. I shall stand by thee.","Let me speak with thy people first.");
 case 604:S(2,"A voice? Then I heard it too. It called my name from the well. My own mother's voice, and she has been dead these twenty years.");
 case 605:S(2,"The old cattle road! It runs beneath the hillside. My father shut it when I was a boy.");
 case 606:S(2,"Aye, the earth sank beneath my feet there too. There are tunnels under the shed. Only one place leads down to them.");
 case 607:S(2,"I saw a light on the hillside. Then all the dogs crept under the tables. Even now, I see that light when I shut my eyes.");
 case 608:S(2,"Bless thee, my lord. I shall set a watch at the well and bring the children into the hall. I was afeared to act alone.");
 case 609:S(2,"Find Mara by the shed. Look at the straw while thou art there. I shall wait by the well.");
 case 610:S(2,"Beyond the east field, go north up the hill. There lies the Cave of Lorkarada. If thou wouldst find our cattle, begin thy search there.");
 case 611:S(0,"Then that is where I shall go. Keep thy folk together, good Kirodu.");
 case CAVE:S(14,g.witness?"From the dark comes Mara's voice. It calls once for Clover. Then, very softly, it calls for thee.":g.bell==2?"A small bell rings under the hill. Its twin lies safe in Mara's hands.":"A cowbell sounds beneath the stone. Somewhere inside, a hoof strikes rock.","Raise the lantern.","Return to the village.");
 }
 S(0,"The path lies east.");
}
#undef S


static void next(){
 int n=dialog,j=choice;choice=0;since=0;sound(18,.042f);
 switch(n){
#include "quests.h"
 case KING:if(!g.mission){dialog=101;return;}break;
 case 101:dialog=102;return;
 case 102:g.oath=j+1;dialog=103+(j==2?3:j);return;
 case 104:dialog=105;return;
 case 103:g.maxhp++;g.hp=g.maxhp;dialog=107;return;
 case 105:dialog=107;return;
 case 106:g.potion=lo(3,g.potion+2);dialog=107;return;
 case 107:g.mission=1;say(g.oath==1?"King's favour    +1 health":g.oath==2?"A promise to Mara recorded in the journal":"Two cordials received");break;
 case GUARD:if(g.mission&&g.guard!=2){dialog=201;return;}break;
 case 201:case 205:g.guard=1;practiced=0;sound(13,.41);break;
 case 202:dialog=203;return;
 case 203:guardtime=.74;g.guard=2;practiced=0;sound(14,.36);say("Training complete    Return to the gallery");break;
 case SHRINE:if(j!=2){dialog=301+j;return;}break;
 case 301:if(!g.shrine&&g.maxhp<6)g.maxhp++;g.shrine=1;g.hp=g.maxhp;sound(8,.12);say("Blessing of Omnia    Health restored");break;
 case CART:if(!g.bell){dialog=303;sound(10,.45);return;}break;
 case 303:g.bell=1;say("Clover's bell obtained");break;
 case TOLL:dialog=701;return;
 case 701:
 if(j<2){dialog=j?705:702;return;}
 botx=990;boty=303;botdir=1;duel=3;cooldown=1.58;warning=botblade=stagger=0;
 dialog=0;sound(13,.43);return;
 case 702:dialog=703;return;
 case 703:dialog=704;return;
 case 704:g.clue=1;g.toll=1;say("The stranger told thee of a hollow cart");break;
 case 705:g.toll=2;if(g.potion)g.potion--;say("The stranger steps aside");break;
 case 706:g.toll=3;sound(14,.32);say("The stranger surrendered");break;
 case MARA:if(g.bell==2||(!g.bell&&g.witness))break;
 if(g.bell==1){dialog=j?402:401;return;}dialog=j?404:402;return;
 case 401:g.bell=2;g.potion=lo(3,g.potion+1);sound(10,.23);dialog=402;return;
 case 402:g.witness=1;say("Testimony recorded    Mara's voice");break;
 case ELSA:if(!g.thanks&&!j){dialog=501;return;}break;
 case 501:g.potion=lo(3,g.potion+1);g.thanks=1;sound(16,.23);say("Red cordial    Q to drink when wounded");break;
 case TRACE:g.tracks=1;say("Clue recorded    Sunken hoofprints");break;
 case WELL:g.hp=g.maxhp;sound(17,.12);break;
 case CHIEF:if(g.mission==3)break;dialog=g.news?603:601;return;
 case 601:case 602:case 610:dialog++;return;
 case 603:g.outcome=j==1?2:j==0?1:0;
 dialog=j==2?609:j==1?608:g.witness?604:g.tracks?606:g.clue||g.bell?605:607;return;
 case 604:case 605:case 606:case 607:case 608:dialog=610;return;
 case 609:g.news=1;break;
 case 611:g.mission=3;say("East from Mondu, then north to the cave");break;
 case CAVE:if(j==0){mode=ENDING;dialog=0;age=0;sound(10,.46);save(1);return;}break;
 }
 closeTalk();
}
static void cursor(int n){
 if(key[UP]||key[LEFT]){choice=(choice+n-1)%n;sound(16,.16);}
 if(key[DOWN]||key[RIGHT]){choice=(choice+1)%n;sound(16,.16);}}
static int direction(float x,float y){return fabsf(y)>fabsf(x)?(y<0?0:2):(x<0?1:3);}
static int solid(float x,float y){
 Img m=masks[g.zone];
 if(x<6||y<6||x>=m.w-6||y>=m.h-6)return 1;
 for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)if(m.p[((int)y+3*b)*m.w+(int)x+a*5]&255)return 1;
 for(int i=1;i<(int)countof(obj);i++)if(human(i)&&visible(i)&&sq((x-obj[i].x)/25)+sq((y-obj[i].y)/41)<1&&(!duel||i!=TOLL))return 1;
 if(duel&&(dist(x,y,botx,boty)<21||x<760||x>1182))return 1;
 if(g.zone==2&&sq((x-627)/36)+sq((y-419)/26)<1)return 1;
 return 0;
}
static void moveby(float x,float y){
 if(!solid(g.x+x,g.y))g.x+=x;
 if(!solid(g.x,g.y+y))g.y+=y;}
static void hit(float x,float y){
 flash=.22;fx=x;fy=y-25;
 sound(11+(stepid++&1),.67);}
static void mechanics(){
 int drill=g.guard==1;
 if((drill||duel)&&key[HIT]&&blade<=0&&post<=0&&stun<=0&&practiced<2){
 float x=drill?obj[GUARD].x:botx,y=drill?obj[GUARD].y:boty;
 if(dist(g.x,g.y,x,y)<76)g.face=direction(x-g.x,y-g.y);
 blade=.39;post=.49;struck=0;walking=0;sound(21+(stepid++&1),.38);
 }
 if(blade>0){
 blade-=dt;
 if(blade<.20&&!struck){
 struck=1;
 float x=drill?obj[GUARD].x:botx,y=drill?obj[GUARD].y:boty;
 if(dist(x,y,g.x,g.y)<=57&&direction(x-g.x,y-g.y)==g.face){
 hit((g.x+x)*.5,(g.y+y)*.5);
 if(drill){practiced++;}
 else if(duel){
 stagger=.34;warning=botblade=0;cooldown=.88;
 botx=clamp(botx+(botx-g.x)*.31,804,1140);boty=clamp(boty+(boty-g.y)*.31,280,343);
 if(!--duel)won=1;
 }}
 }}
 if(won&&blade<=0){won=0;talk(706);return;}
 if(practiced==2&&blade<=0&&drill){practiced=0;talk(202);return;}
 if(!duel)return;
 float dx=g.x-botx,dy=g.y-boty,d=hi(1,dist(g.x,g.y,botx,boty));botwalk=0;
 if(stagger>0){stagger-=dt;return;}
 if(botblade>0){
 botblade-=dt;
 if(botblade<=.20&&!botstruck){
 botstruck=1;
 if(d<55&&direction(dx,dy)==botdir&&inv<=0){
 inv=1.22;stun=.15;g.hp--;moveby(dx/d*12,dy/d*12);hit(g.x,g.y);
 if(!g.hp){g.hp=g.maxhp;zone(1,467,306,3);talk(707);return;}
 }
 }
 return;}
 if(warning>0){
 warning-=dt;
 if(warning<=0){botblade=.39;cooldown=1.1;botstruck=0;sound(22,.34);}
 return;}
 cooldown-=dt;botdir=direction(dx,dy);
 if(d>39){botx+=dx/d*dt*67;boty+=dy/d*dt*67;botwalk=1;}
 if(d<48&&cooldown<=0){warning=.69;sound(13,.29);}
}
#include "doors.h"
static void titlepage(){mode=TALE;choice=page=dialog=menu=duel=stopped=0;age=0;}
static void update(){
 now+=dt;age+=dt;
 if(key[MUTE])muted=!muted;
 for(int k=0;k<3;k++)if(key[TRACKS+k])volume[k]=(volume[k]+4)%5;
 if(mode==TALE){
 room=woodEcho=0;movieSound();
 if(!page){stopped=0;if(hasSave)cursor(2);if(key[ACT]){if(hasSave&&choice==0)play(0);else cutTo(1);}if(key[ESC])quit=1;return;}
 if(key[TAB]){play(1);return;}
 if(key[ESC]){titlepage();return;}
 if(key[LEFT]){cutTo(page-1);choice=hasSave;return;}
 if(key[HIT])stopped=!stopped;
 if(stopped){age-=dt;now-=dt;}
 if(age>=cuts[page].t||(age>.13&&(key[ACT]||key[RIGHT]))){if(page==countof(cuts)-1)play(1);else cutTo(page+1);}
 return;}
 if(mode==ENDING){
 loop(0,4,.37);loop(1,5,.06);
 if(age>1.5&&key[ACT])titlepage();
 if(key[ESC]){mode=GAME;age=0;}return;}
 int z=g.zone;
 woodEcho=z==1||z==3;room=z==0||(z>=4&&z<=9);
 const int score[]={1,2,3,4,0,1,37,37,3,1,35,1};
 float volumeMusic=dialog==818||dialog==819?.045:menu?.19:dialog?.31:.49;
 loop(0,duel?38:score[z],volumeMusic);
 loop(1,z==10?55:room?6:5,z==10?.125:room?.13:z==3?.064:.22);
 fade=hi(0,fade-dt);since+=dt;notice-=dt;headtime-=dt;
 if(z==4&&!g.watch&&age>=1.05&&!dialog&&!menu){g.watch=1;talk(90);return;}
 if(menu){
 if(key[ESC]||key[TAB])menu=0;
 else{cursor(3);if(key[ACT]){
 if(!choice)menu=0;
 if(choice==1&&!duel){save(1);titlepage();}
 if(choice==1&&duel)menu=0;
 if(choice==2)quit=1;}}
 return;}
 if(dialog){
 if(dialog==818||dialog==819){sing();return;}
 Speech s=lines(dialog);
 if(s.a)cursor(2+!!s.c);
 if(key[ACT]&&since>=.10)next();
 return;}
 if(key[TAB]||key[ESC]){menu=1;choice=0;sound(15,.11);return;}
 if(fade>.39||(!g.watch&&z==4))return;
 clockgame+=dt;post-=dt;inv-=dt;stun-=dt;flash-=dt;
 guardtime=hi(0,guardtime-dt);obj[GUARD].x=g.guard==2?389+36*smooth(1-guardtime/.74f):389;
 if(key[SKIP]){
 if(!g.potion)say("No cordial left");
 else if(g.hp==g.maxhp)say("Already at full health");
 else{g.potion--;g.hp=lo(g.hp+2,g.maxhp);sound(17,.27);say("Red cordial    Health restored");}}
 mechanics();if(dialog)return;
 float vx=down[RIGHT]-down[LEFT],vy=down[DOWN]-down[UP];
 walking=0;
 if((vx||vy)&&blade<=0&&stun<=0&&!won){
 float d=dt*(down[DASH]?167:104)*(vx&&vy?.7071:1);
 float ox=g.x,oy=g.y;
 g.face=direction(vx,vy);moveby(vx*d,vy*d);
 walking=(ox!=g.x||oy!=g.y);
 if(walking){
 walkTime+=dt*(down[DASH]?14:9.8);walkbeat-=dt;
 if(walkbeat<=0){int id=room||z>=10?23:(z==3||z==2)?31:27;sound(id+(stepid++%4),down[DASH]?.155:.103);walkbeat=down[DASH]?.26:.355;}}
 }else walkbeat=walkTime=0;
 if(duel||won)return;
 if(travel(z))return;
 if(z==1){
 if(g.x<21){zone(11,746,351,1);if(g.pass==3)talk(23);return;}
 if(g.x>904&&!g.toll){
 g.x=911;g.face=3;talk(TOLL);return;}
 if(g.x>1384){g.mission=g.mission<2?2:g.mission;zone(2,48,345,3);return;}}
 if(z==2){
 if(g.x<21){zone(1,1351,301,1);return;}
 if(g.x>1190){
 if(g.mission<3){g.x=1188;say("Hear Chief Kirodu by the village well first");}
 else{zone(3,400,674,0);return;}}}
 if(z==3&&g.y>710){zone(2,1144,346,1);return;}
 nearby=nearest();
 if(key[ACT]&&nearby&&blade<=0){
 if(nearby==GUARD&&g.guard==1){say("Move close and tap Space to strike");return;}
 NPC a=obj[nearby];g.face=direction(a.x-g.x,a.y-g.y);talk(nearby);}
}


static int X(float x){return 2*((int)x-camx);}
static int Y(float y){return 2*((int)y-camy);}
static void figure(int id,int x,int y,int d,int index,int hurt){
 if(x< -98||x>W+98||y<0||y>H+155)return;
 float yaw=((float[]){PI,-PI*.5,0,PI*.5})[d];
 int armed=(((id==0||id==3)&&g.guard==1)||((id==0||id==6)&&duel));
 int slash=index>=10;
 float f=slash?(id==0?1-blade/.39:id==6?1-botblade/.39:.37):0;
 int action=slash?STRIKE:index>=2?PACE:armed?DEFEND:dialog&&(speaker==id)?SPEAK:STILL;
 float phase=id==0?walkTime*.785:clockgame*7.13;
 oval(x,y-5,37,11,0x101729,76);oval(x,y-5,22,6,0x101729,90);
 camera(104,94,vec(0,.88,0),0,.405,9.5,381,0);portraitView=2;
 actor3(id,vec(0,0,0),1,yaw,action,slash?clamp(f,0,1):phase,-.095,.025*sinf(now*2+id),armed?3:0);
 if(hurt)for(int k=0;k<pw*ph;k++)if(zbuf[k])frame[k]=mix(frame[k],0xffebe3,129);
 composite(x-104,y-158,2,0,194);
}
static int swipe(float f){
 return f>.33?10:f>.26?11:f>.20?12:f>.14?13:f>.075?14:15;}
static void person(int id){
 if(!id){
 int step=blade>0?swipe(blade):walking?2+((int)walkTime%8):(int)(clockgame*1.25)%2;
 figure(0,X(g.x),Y(g.y),g.face,step,inv>1.12);
 return;}
 NPC a=obj[id];
 int d=a.dir,index=((int)(clockgame*1.19+id*.36f))%2;
 if(dist(a.x,a.y,g.x,g.y)<81&&id!=KING)d=direction(g.x-a.x,g.y-a.y);
 if(id==TOLL&&duel){
 d=botdir;a.x=botx;a.y=boty;
 if(botwalk)index=2+(int)(clockgame*9)%8;
 if(warning>0)index=10+(warning<.27);
 if(botblade>0)index=swipe(botblade);}
 if(id==GUARD&&g.guard==1)index=flash>.10?12:0;
 if(id==GUARD&&guardtime>0){index=2+((int)(clockgame*9)%8);d=3;}
 int nx=X(a.x),ny=Y(a.y);
 if(id==CHIEF&&(fmodf(clockgame,3.83)<.46||dialog==CHIEF))nx+=2*roundf(sinf(clockgame*38));
 figure(a.who,nx,ny,d,index,id==TOLL&&duel&&stagger>.27);
}
static void torch(int x,int y,float t){
 int j=(int)(now*12+t)%9;
 float flick=1+.08f*sinf(17*now+t)+.06f*sinf(11*now);
 sprite(flame,x-36,y-46,72,122,32*j,0,32,64,0,0);
 glow(x,y,164,0xff551e,61*flick);glow(x,y,78,0xff752e,108*flick);glow(x,y-5,25,0xffcd5c,215*flick);
 for(int k=0;k<9;k++){
 float b=fmodf(now*.52+rng(k+(int)t*15),1);
 int xx=x+22*b*sinf(6*b+4*k+t),yy=y-11-110*b;
 glow(xx,yy,8,0xff5513,83*(1-b));box(xx,yy,2,3,0xffdd86,231*(1-b));}
}
static void sky(int z){
 if(z==0){
 for(int i=0;i<2;i++)for(int j=0;j<3;j++){
 int x=X(i?485:219),y=Y((int[]){192,352,506}[j])-95;
 torch(x,y,1+i*3+j);}
 for(int k=0;k<4;k++){
 int x=X((int[]){154,241,463,550}[k]),y=Y(79);
 glow(x,y,86,0xff142a,85);
 glow(x,y+54,136,0xff2143,37);}
 glow(X(352),Y(94),231,0xe1b4ff,43);
 }else if(z==1){
 int x=X(467),y=Y(162);glow(x,y,123,0x14efe3,81);glow(x,y,41,0x32ffff,143);
 for(int k=0;k<17;k++){
 float v=fmodf(rng(k)*3+now*.32,1);
 int u=x+sin(now*.42+5*k)*v*65,w=y+58-v*153;
 glow(u,w,11,0x74fff5,77);box(u,w,3,3,0xc9fff1,253*(1-v));}
 if(!g.bell){sparkle(X(805),Y(226),4+3*sin(now*4),MILK);glow(X(805),Y(226),36,GOLD,72);}
 }else if(z==2){
 for(int i=0;i<2;i++){
 int x=X(i?570:190),y=Y(205);
 glow(x-124,y-39,107,0xffc65e,35);glow(x+124,y-39,107,0xffc65e,35);}
 if(!g.tracks) sparkle(X(947),Y(260),3+3*sinf(4*now),GOLD);
 }else if(z==4||z==8||z==9){
 glow(X(320),Y(126),164,0xff933e,99+13*sinf(13*now));
 if(z==4)torch(X(410),Y(200)-95,3);
 if(z==9)torch(X(326),Y(173),4);
 if(z==8&&g.page==1)sparkle(X(156),Y(196),4+sin(now*4),GOLD);
 }else if(z==5){
 for(int i=0;i<5;i++)glow(X(232+220*i),Y(85),154,0xff7320,58+7*sinf(now*12+i));
 for(int i=0;i<2;i++)torch(X(452+220*i),Y(455)-95,i+1);
 }else if(z==11){
 for(int i=0;i<5;i++)torch(X(((int[]){42,220,410,598,784})[i]),Y(288)-95,i+2);
 }else if(z==7){glow(X(320),Y(99),258,0xffc7db,73);}
 else if(z==3){
 glow(X(399),Y(202),186,0x114893,48);glow(X(400),Y(269),221,0x478693,49);
 }
 // warm shafts of sunlight and cold mist

 for(int x=0;x<W;x+=2){
 float b=.5+.5*sinf((x+camx*2+now*4)*.017f);
 float c=.5+.5*sinf((x+camx*2+now*3)*.035f+.68f);
 float ray=powf(b,3)*.73f+powf(c,11)*.37f;
 for(int y=0;y<520;y+=2){
 int xx=x+214-(y*3/5);
 if(xx<0||xx>=W-1)continue;
 int a=(1-y/520.f)*ray*(room?24:z==3?18:46);
 U col=z==0?0xf8ccd7:z==3?0x98d9ea:0xfff4c5;
 U*p=&pix[y*W+xx];p[0]=mix(p[0],col,a);p[1]=mix(p[1],col,a);p[W]=mix(p[W],col,a);p[W+1]=mix(p[W+1],col,a);
 }}
 if(!z)fog(414,234,0xb76372,51,0);
 if(z==3)fog(266,382,0x9fb3d7,34,0);
 dust(z?138:139,!z,z?.6:1.16,-camx*2,-camy*2);
}
static void world(){
 int z=g.zone;Img a=maps[z];
 camx=clamp(g.x-W/4,0,a.w-W/2);camy=clamp(g.y-H/4-19+(dialog?31:0),0,a.h-H/2);
 sprite(a,0,0,W,H,camx,camy,W/2,H/2,0,0);
 if(z==10){
 if(g.pin==1)sparkle(X(1241),Y(216),4+sin(now*4),GOLD);
 for(int i=0;i<8;i++){
 int v=Y(i%2?428:268),u=X(180+199*i+53*sinf(clockgame*.55+i*1.57));
 
 int d=cosf(clockgame*.55+i*1.57)>0?3:1;
 if(i==2||i==3){
 oval(u,v-5,21,6,INK,56);sprite(bird,u-32,v-56,64,64,32*((int)(clockgame*4+i)%4),32*d,32,32,0,0);}
 else if(i==0||i==6){int off=(int)(clockgame*7.8f)%8;figure(7,u,Y(279),d,off+2,0);}
 }
 }
 if(z==2){
 int x=X(627),y=Y(419);oval(x,y-10,59,16,INK,79);
 sprite(cow,x-128,y-176,256,256,128*((int)(clockgame*2.2)%4),128,128,128,0,0);
 for(int i=0;i<4;i++){
 int u=X((int[]){325,383,984,1054}[i]),v=Y((int[]){373,396,387,346}[i]);
 oval(u,v-6,19,6,INK,66);sprite(bird,u-32,v-56,64,64,32*((int)(clockgame*4+i)%4),32*(i%2?1:3),32,32,0,0);}
 }
 for(int k=0;k<2;k++){
 for(int i=1;i<(int)countof(obj);i++)if(human(i)&&visible(i)&&(((i==TOLL&&duel?boty:obj[i].y)>g.y)==k))person(i);
 if(!k)person(0);}
 sky(z);
 if(flash>0){
 int x=X(fx),y=Y(fy);
 glow(x,y,74,0xffc764,109*flash/.22);
 for(int i=0;i<13;i++){float k=(.22-flash)*(227+155*rng(i));int u=x+k*cos(i*2.4),v=y+k*sin(i*2.4);
 line(u,v,x+k*.77*cos(i*2.4),y+k*.77*sin(i*2.4),GOLD,2);diamond(u,v,2,MILK);}}
 if(inv>1.04)box(0,0,W,H,0xe4433d,54*(inv-1.04)/.18);
}
static const char*goal(){
 if(g.zone==4)return "Leave thy quarters to the south";
 if(g.zone==5)return !g.mission?"Third door from the west    The King's Hall":g.guard!=2?"Return to Alden in the King's Hall":"Take the south stair below the King's Hall";
 if(g.zone>=6&&g.zone<=9)return "Go south to return to the gallery";
 if(g.zone==10)return g.guard!=2?"West to the castle    East to the city gate":"Head east through the market to the gate";
 if(g.zone==11)return g.guard!=2?"Go west to the King and Sir Alden":!g.pass?"Show thy writ to Captain Brann":g.pass==1?"Speak with Hugh farther east":"Go east into the forest";

 if(g.zone==0){
 if(!g.mission)return "Go north and speak to the King";
 if(!g.guard)return "Meet Sir Alden down the carpet";
 if(g.guard==1)return practiced?"Strike Alden's guard once more":"Strike Alden's guard twice";
 return "Leave the hall to the south";}
 if(g.zone==1)return duel?"Disarm the highwayman":"Follow the road east to Mondu";
 if(g.zone==2)return g.mission==3?"Go east past the cattle shed":g.news?"Gather clues or return to Kirodu":"Find Kirodu by the village well";
 return "Go north to the cave mouth";}
static void mark(int x,int y,const char*s){
 int w=len(0,s)+36;
 ribbon(x-w/2,y-19,w,38,224);
 center(0,x,y,s,CREAM);}
static void hud(){
 const char *s=goal();
 fog(0,128,0x08151e,208,1);
 text(2,35,34,places[g.zone],GOLD);
 text(0,35,66,s,CREAM);text(2,954,34,"Tab   Journal",CREAM);
 if(duel||inv>0||g.guard==1){
 for(int i=0;i<g.maxhp;i++){
 diamond(1095-i*27,72,11,0x19202c);diamond(1095-i*27,72,9,GOLD);diamond(1095-i*27,72,7,i<g.hp?0xd74c4b:INK);}
 if(g.potion)text(0,873,72,"Q   Heal",CREAM);}
 if(g.zone==5){
 for(int i=0;i<6;i++){
 int u=X(122+220*i),v=Y(149);
 if(u>76&&u<W-76&&v>95)mark(u,v,places[gates[i]]);}
 if(Y(455)<H&&Y(455)>80&&X(562)>106&&X(562)<W-106)mark(X(562),Y(455),"South   /   Capital");
 }
 for(int i=27;i<(int)countof(obj);i++)if(visible(i))sparkle(X(obj[i].x),Y(obj[i].y)-46,4+3*sinf(now*4),GOLD);
 if(gateNear()>=0){char b[80];sprintf(b,"E    Enter %s",places[gates[gateNear()]]);mark(576,579,b);return;}
 int id=nearest();
 if(g.guard==1){mark(576,587,dist(g.x,g.y,389,435)>56?"Move closer to Alden    WASD or arrows":practiced?"One hit landed    Tap Space once more":"Tap Space to strike    June will face Alden");}
 else if(duel){
 if(warning>0){glow(X(botx),Y(boty)-61,83,0xff4616,91);title(3,X(botx),Y(boty)-125,"!",GOLD);}
 for(int i=0;i<duel;i++)diamond(X(botx)-14*(duel-1)+i*28,Y(boty)-107,6,0xffaa78);
 mark(576,592,warning>0?"Step back now!":"Space   Strike       Shift + move   Evade       Q   Heal");}
 else{
 if(id){
 NPC a=obj[id];char b[64];sprintf(b,"E    %s",a.label);
 int x=clamp(X(a.x),128,W-128),y=Y(a.y)-(id>=SHRINE?106:131);
 if(y<122||id>=SHRINE||abs(y-Y(g.y)+47)<73){x=576;y=(notice>0||!g.mission||headtime>0)?526:586;}
 mark(clamp(x,150,W-150),y,b);
 }else{
 int m=g.zone==0?(!g.mission?KING:!g.guard?GUARD:0):g.zone==2&&g.mission<3?CHIEF:0;
 if(m&&abs(X(obj[m].x)-W/2)<480&&Y(obj[m].y)>214&&Y(obj[m].y)<613){
 int x=X(obj[m].x),y=Y(obj[m].y)-121+4*sinf(now*3);
 diamond(x,y,10,INK);diamond(x,y,8,GOLD);diamond(x,y,4,INK);}
 }
 if(notice>0)mark(576,587,toast);
 else if(g.zone==5)mark(576,587,"Walk north to a door     E   Enter       Shift   Run");
 else if(!g.mission)mark(576,587,"WASD or arrows   Walk       Shift   Run       E or Enter   Speak");
 else if((g.zone<4&&!id&&headtime>0)||(!g.guard&&g.zone==0&&g.y<341)){mark(576,590,g.zone==0?"Walk south along the carpet to Sir Alden":g.zone==1?"Explore the spring and the cart on the east road":g.zone==2?"Look for the well east of the thatched cottage":"Follow the path north");}
 }
}
#include "speech.h"
static void journal(){
 box(0,0,W,H,0x03101a,171);ribbon(125,48,902,572,246);
 center(3,576,99,"The missing herd",GOLD);rule(576,135,266);
 text(2,182,183,"Chapter I",GOLD);text(1,182,223,goal(),CREAM);
 char b[120];sprintf(b,"Health   %d / %d        Cordials   %d",g.hp,g.maxhp,g.potion);text(0,182,269,b,SILVER);
 const char *clues[]={g.bell==2?"Clover's bell returned":g.bell?"Clover's bell":"",g.witness?"Mara heard her own voice":"",g.tracks?"Sunken hoofprints":"",g.page==3?"The tunnel under the well":g.clue?"The empty cart":"",g.shrine?"Blessing of Omnia":"",g.toll==3?"The robber yielded":g.toll?"Safe passage":""};
 int k=0;
 text(2,687,183,"Findings",GOLD);
 each(i,clues)if(*clues[i]){text(0,687,219+k*27,clues[i],CREAM);k++;}
 if(!k)text(0,687,221,"None yet",SILVER);
 if(g.guard!=2||g.zone>=4){
 box(665,152,330,283,VELVET,256);text(2,687,183,"Castle errands",GOLD);
 text(0,687,222,g.page==3?"Charter restored":g.page==2?"Leaf to the archive":g.page?"Leaf in the kitchen":"Visit the archivist",g.page==3?MINT:CREAM);
 text(0,687,254,g.loaf==2?"Bread delivered":g.loaf?"Bread to Brann":"Speak to the cook",g.loaf==2?MINT:CREAM);
 text(0,687,286,g.pin==2?"Wheel repaired":g.pin?"Pin to Edrin in the market":"Seek the smith",g.pin==2?MINT:CREAM);
 text(0,687,318,g.song==2?"The silver reed":g.song?"Play the chapel prayer":"Visit the chapel",g.song==2?MINT:CREAM);
 int found=0;for(int i=0;i<7;i++)found+=(g.secret>>i)&1;
 sprintf(b,"Secrets found     %d / 5",found);text(0,687,377,b,GOLD);
 }
 text(0,182,321,"WASD   Walk       Shift   Run       E   Speak",CREAM);
 text(0,182,355,"Space   Strike       Q   Cordial",CREAM);
 text(0,182,389,muted?"M   Sound off       F11   Full screen":"M   Sound on       F11   Full screen",CREAM);
 snprintf(b,sizeof b,"F6   Music   %d%%          F7   Ambience   %d%%          F8   Effects   %d%%",25*volume[0],25*volume[1],25*volume[2]);
 center(0,576,452,b,SILVER);box(182,473,788,1,GOLD,115);
 const char*l[]={"Resume",duel?"Return to duel":"Save and return","Quit"};
 for(int i=0;i<3;i++){int x=299+i*277;center(2,x,520,l[i],i==choice?GOLD:CREAM);if(choice==i)diamond(x,548,4,GOLD);}
 center(0,576,583,duel?"During a duel the last safe checkpoint is kept.":"Arrows   Choose      Enter   Select      Esc   Resume",SILVER);
}
static void ending(){
 finalScene();
 fog(0,H,0x02111b,226,0);box(0,0,W,H,INK,lo(158,age*39));
 if(age>1.35){
 title(2,576,190,"Chapter I     /     End",GOLD);
 title(4,576,262,"The Cave of Lorkarada",CREAM);rule(576,310,201);
 center(1,576,369,g.witness?"In the darkness, a voice began to sing Mara's song.":"From deep within the hill, a single bell answered.",CREAM);
 center(1,576,415,g.outcome==2?"Behind him, the villagers stood watch together.":"June lifted his lantern. The path led down.",CREAM);
 center(0,576,583,"Enter   Title       Esc   Return to the trail",GOLD);}
 if(age<1)box(0,0,W,H,INK,256*(1-age));
}
static void draw(){
 if(mode==TALE){film();return;}
 if(mode==ENDING){ending();return;}
 world();if(dialog)speech();else if(menu)journal();else hud();
 if(fade>0)box(0,0,W,H,0x051019,256*smooth(fade/.58));
}
#include "win.h"

