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
#define W 960
#define H 540
#define PI 3.14159265f
#define INK 0x171528
#define GOLD 0xffce6c
#define MILK 0xffedc5
#define MINT 0x83ebcc
#define countof(a) (sizeof(a)/sizeof(*(a)))
#define each(i,a) for(int i=0;i<(int)countof(a);i++)
static U pix[W*H];
static Asset *assets;
static double now,age;
static float dt;
static int quit,muted,fs;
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
static Img fonts[7],face,people,icons,seal,maps[4],masks[3],cover,sheet,desk;
static byte *widths[7];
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
static void icon(int i,int x,int y,int z){sprite(icons,x-z/2,y-z/2,z,z,i*36,0,36,36,0,0);}
static int len(int f,const char*s){int w=0;for(;*s&&*s!='\n';s++)w+=widths[f][*s-32];return w;}
static void text(int f,int x,int y,const char*s,U c){
 int h=fonts[f].h/6;
 for(;*s&&*s!='\n';s++){
 int j=(int)*s-32;if((unsigned)j>=96)continue;
 if(j)sprite(fonts[f],x-3,y-h/2,h,h,(j%16)*h,(j/16)*h,h,h,0,c);
 x+=widths[f][j];}}
static void center(int f,int x,int y,const char*s,U c){text(f,x-len(f,s)/2,y,s,c);}
static void title(int f,int x,int y,const char*s,U c){center(f,x+2,y+3,s,0x180e20);center(f,x,y,s,c);}
static void rule(int x,int y,int w){for(int j=-1;j<=1;j+=2){
 line(x+j*13,y,x+j*w/2,y,0xc48645,1);diamond(x+j*w/2,y,3,GOLD);
 }diamond(x,y,6,GOLD);diamond(x,y,3,0x923641);}
static void frame(int x,int y,int w,int h,U c,int a){
 box(x+3,y+6,w,h,0x0c0a19,124);
 box(x,y,w,h,c,a);
 for(int j=0;j<3;j++){
 int z=j==0?0:j==1?2:6;U k=j==0?0x362131:j==1?0xeab461:0x945338;
 rect(x+z,y+z,w-z*2,2,k);rect(x+z,y+h-2-z,w-z*2,2,k);
 rect(x+z,y+z,2,h-2*z,k);rect(x+w-2-z,y+z,2,h-2*z,k);}
 for(int i=0;i<4;i++){int u=x+(i%2?w-5:4),v=y+(i<2?4:h-5);
 diamond(u,v,6,0x592634);diamond(u,v,4,GOLD);diamond(u,v,2,0xb94a2b);}
}
static void fog(int y,int h,U c,int a,int reverse){
 for(int j=0;j<h;j++)box(0,y+j,W,1,c,a*smooth((reverse?h-j:j)/(float)h));
}
enum {FABLE,HEARTH,LANE,PAGE,PAPER,BIRDS,CRICKETS,WIND,STONE,GRASS,BLADE,STRIKE,FIRE,MOO,BELL,CHIME,AURA,STORM,MARCH,RIVER,RUMBLE,PICK,TICK,GO,FALL,WIN,SOUNDS};
static char *files[]={"fable","hearth","lane","page","paper","birds","crickets","wind","stone","grass","blade","strike","fire","moo","bell","chime","aura","storm","march","river","rumble","pick","tick","go","fall","win"};
typedef struct{short*p;int n;} Clip;
typedef struct{int id,pos;float v,target;int loop;} Voice;
static Clip clips[SOUNDS];static Voice voices[24];
static void sound(int id,float v){static int next=4;voices[next++]=(Voice){id,0,v,v,0};if(next>=24)next=4;}
static void loop(int i,int id,float v){
 Voice *s=voices+i;if(s->id!=id&&s->v>.002){s->target=0;return;}
 if(s->id!=id||!s->loop)*s=(Voice){id,0,0,v,1};else s->target=v;
}
static void audio(short*out,int n){
 for(int i=0;i<n;i++){
 float x=0;
 each(j,voices){Voice*s=voices+j;if(!s->target&&!s->v)continue;
 Clip c=clips[s->id];if(!c.n)continue;
 if(s->pos>=c.n){if(!s->loop){s->v=s->target=0;continue;}s->pos=0;}
 if(s->loop){s->v+=clamp(s->target-s->v,-.000025,.000025);}
 x+=c.p[s->pos++]*s->v;
 }
 out[i]=muted?0:clamp(x,-32500,32500);
 }}
static void init(){
#ifndef _WIN32
 FILE*f=fopen("june.pak","rb");fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);assets=malloc(n);fread(assets,1,n,f);fclose(f);
#else
 assets=(Asset*)pack_data;
#endif
 char b[64];each(i,fonts){sprintf(b,"font%d.png",i);fonts[i]=load(b);sprintf(b,"font%d.dat",i);widths[i]=get(b)->data;}
 face=load("faces.png");people=load("people.png");icons=load("icons.png");seal=load("seal.png");
 maps[0]=load("keep.png");maps[1]=load("way.png");maps[2]=load("town.png");maps[3]=load("cave.png");
 masks[0]=load("keepm.png");masks[1]=load("waym.png");masks[2]=load("townm.png");
 cover=load("cover.png");sheet=load("sheet.png");desk=load("desk.png");
 each(i,files){sprintf(b,"%s.ogg",files[i]);Asset*g=get(b);int ch,sr;
 clips[i].n=stb_vorbis_decode_memory(g->data,g->size,&ch,&sr,&clips[i].p);
 if(ch!=1||sr!=24000||clips[i].n<=0){fprintf(stderr,"bad audio %s\n",b);exit(1);}}
}
enum {UP,DOWN,LEFT,RIGHT,ACT,HIT,DASH,ESC,TAB,SKIP,MUTE,FULL,KEYS};
static byte down[KEYS],key[KEYS];
enum {BOOK,GAME,ENDING};
static int mode,page,choice,hasSave;
static float turn;
#include "book.h"
typedef struct {
 int version,zone;
 float x,y;
 int face,hp,maxhp,mission,guard,shrine,bell,herb,potion,witness,tracks,thanks,cut,fallen,outcome,wind,scored;
} Save;
static Save g;
static int dialog,menu,nearby,focus,camx,camy,anim,walking,attackFace,startup;
static float msgTime,hitTime,inv,walkTime,stepTime,zoneTime,respawn,cutTime,stamp;
static char toast[128];
typedef struct{float x,y,baseX,baseY,sleep;int hp;} Enemy;
static Enemy e[3];
typedef struct{float x,y,vx,vy,life;U col;} Particle;
static Particle sparks[92];
static const char *locations[]={"The King's Hall","The King's Way","Mondu"};
static void save(int writing){
#ifdef _WIN32
 wchar_t path[600],temp[610];
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,500);
 if(!n||n>=500)return;
 wcscat(path,L"\\The Legend of Lord June");CreateDirectoryW(path,NULL);
 wcscat(path,L"\\chapter1.sav");wcscpy(temp,path);wcscat(temp,L".tmp");
 if(writing){
 FILE*f=_wfopen(temp,L"wb");if(!f)return;
 int ok=fwrite(&g,sizeof g,1,f)==1;if(fclose(f)||!ok)return;
 if(MoveFileExW(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))hasSave=1;
 }else{
 FILE*f=_wfopen(path,L"rb");if(!f)return;
 Save s={0};int ok=fread(&s,sizeof s,1,f)==1;fclose(f);
 if(ok&&s.version==107&&(unsigned)s.zone<3&&s.x>=0&&s.y>=0&&s.x<maps[s.zone].w&&s.y<maps[s.zone].h&&(unsigned)s.face<4&&s.maxhp>=3&&s.maxhp<=5&&s.hp>0&&s.hp<=s.maxhp&&s.mission>=0&&s.mission<=3&&s.outcome>=0&&s.outcome<=3&&s.potion>=0&&s.potion<=3&&s.scored>=0&&s.scored<=300){
 g=s;hasSave=1;}}
#else
 if(writing)hasSave=1;
#endif
}
static void say(char*s){snprintf(toast,sizeof toast,"%s",s);msgTime=2.65;}
static void burst(int x,int y,U c,int n){
 for(int i=0;i<n;i++){static int k=0;
 float a=rand()%630*.01f,v=25+rand()%93;
 sparks[k++%92]=(Particle){x,y,cosf(a)*v,sinf(a)*v-35,(rand()%22+15)*.01f,c};}}
static void spawn(){
 e[0]=(Enemy){683,215,683,215,0,2};e[1]=(Enemy){854,184,854,184,0,2};e[2]=(Enemy){782,293,782,293,0,2};
 each(i,e)if(g.fallen&(1<<i))e[i].hp=0;
}
static void zone(int z,int x,int y,int dir){
 g.x=x;g.y=y;g.zone=z;g.face=dir;spawn();hitTime=0;walking=0;zoneTime=0;nearby=0;anim=0;inv=1.0;
 msgTime=0;memset(sparks,0,sizeof sparks);
 if(z==2)sound(MOO,.22);
 save(1);}
static void play(int fresh){
 mode=GAME;age=0;choice=0;menu=0;dialog=0;startup=fresh;respawn=0;
 if(fresh){g=(Save){.version=107,.hp=3,.maxhp=3};zone(0,270,198,2);sound(CHIME,.34);}
 else{zone(g.zone,g.x,g.y,g.face);age=4;}
}
static void end(){
 mode=ENDING;age=0;dialog=0;choice=0;
 sound(BELL,.33);save(1);
}
enum {KING=1,CHIEF,GUARD,MARA,ELSA,LEFTGUARD,SHRINE,LOST,BOARD,TRACE,WELL,HERB,WAYSIGN,TOWNSIGN,DOOR,PEN};
typedef struct{int id,z,x,y,sprite;char*tag;} NPC;
static NPC obj[]={
 {KING,0,270,130,1,"The King"},{GUARD,0,357,198,3,"Sir Alden"},{LEFTGUARD,0,185,198,3,"Royal Guard"},
 {SHRINE,1,326,120,-1,"Pray"},{LOST,1,820,319,-1,"Look closer"},{HERB,1,232,149,-1,"Gather sunwort"},
 {BOARD,1,122,186,-1,"Read sign"},{WAYSIGN,1,990,178,-1,"Read sign"},
 {CHIEF,2,437,236,2,"Chief Kirodu"},{MARA,2,218,335,4,"Mara"},{ELSA,2,610,261,5,"Dame Elsin"},
 {TRACE,2,242,397,-1,"Study the tracks"},{WELL,2,348,271,-1,"Draw water"},
 {TOWNSIGN,2,112,262,-1,"Read sign"},{DOOR,0,270,438,-1,"South gate"},{PEN,2,313,350,-1,"Read note"}};
static int visible(NPC p){
 if(p.z!=g.zone)return 0;
 if(p.id==LOST&&g.bell)return 0;
 if(p.id==HERB&&g.herb)return 0;
 return 1;}
static int nearest(){
 float best=41;int k=0;
 each(i,obj){NPC p=obj[i];if(!visible(p))continue;
 float d=dist(g.x,g.y,p.x,p.y);
 if(d<best){best=d;k=p.id;focus=i;}}
 return k;
}
static void talk(int j){dialog=j;choice=0;walking=0;msgTime=0;hitTime=0;stamp=0;sound(GO,.123);}
static void closeTalk(){dialog=choice=0;save(1);}
typedef struct{int who;const char *s,*a,*b,*c;} Speech;
#define S(w,...) return(Speech){w,__VA_ARGS__}
static Speech lines(int n){
 switch(n){
 case 90:S(3,"Lord June! His Grace hath sent for thee. He has been waiting by the throne since first light.");
 case 91:S(0,"Then I shall not keep him waiting. [Walk north and speak to the King.]");
 case KING:
 if(g.mission)S(1,"Go south through the hall, then east across the bridge. Ask for Kirodu beneath the blue banners of Mondu.","Tell me of the herd.","I leave for Mondu.");
 S(1,"Lord June, I have summoned thee on a grave matter. Word of a strange disturbance comes from Mondu.");
 case 101:S(1,"Their cattle vanish in the night. Three barns stand empty, yet no gate was forced. Go to Mondu and find what troubles my people.");
 case 102:S(0,"My liege, I shall go.","I pledge my sword to the folk of Mondu.","Who first brought word of this?","Might I take provisions for the road?");
 case 103:S(1,"A true knight's oath. Take my blessing, June. Let it lend thee heart when the road grows dark.");
 case 104:S(1,"A herder named Mara. She ran all the way here with a torn leather strap. Her calf wore a little brass bell.");
 case 105:S(1,"Ask Mara what she heard. She waits beside the pens in Mondu. A kind ear may learn more than a dozen swords.");
 case 106:S(1,"Aye. Take this red cordial from my table. Drink it if thou art hurt. The King's Way has grown perilous of late.");
 case 107:S(1,"Chief Kirodu awaits thee beneath two blue banners. Leave by the south gate and follow the road east.");
 case 108:S(1,"Cows, oxen, even the smallest calf. Their ropes were cleanly parted. The watch heard neither hoof nor cry.");
 case GUARD:S(3,"The bridge to Mondu is choked with red thorns. Mind the little shades that haunt the far bank.","How shall I pass?","What are these shades?","Fare thee well.");
 case 201:S(3,"Cut the thorns with thy sword. [Space] will strike. Keep moving as thou fightest, and hold [Shift] to run.");
 case 202:S(3,"Knots of spite with eyes like coals. Two good blows will scatter one. If thou art hurt, pray at the roadside shrine.");
 case LEFTGUARD:S(3,g.mission?"One more thing, my lord. I heard a bell ring off the southward path, just beyond the bridge.":"His Grace bade us admit no one else this morn. Go to him, my lord.");
 case SHRINE:S(6,"A shrine of Omnia. Someone has left a handful of yellow flowers at her feet.","Pray for strength.","Read the carving.","Leave quietly.");
 case 301:S(6,"The stone is warm beneath thy hand. Thy wounds are healed, and a golden star shines upon thy sleeve.");
 case 302:S(6,"'Where the last light falls, Amina keeps the gate.' A child has scratched a tiny sun beneath the words.");
 case LOST:S(6,"A little brass bell lies in the grass. The name Clover is cut into its rim. A strip of leather still clings to it.");
 case 303:S(0,"A cowbell, this far from Mondu? The cut is clean. No beast hath teeth so sharp.");
 case HERB:S(6,"Sunwort, bright as a drop of noon. A village healer might make good use of it.");
 case BOARD:S(6,"East to Mondu across the old bridge. North to the shrine of Omnia. Yellow sunwort grows along the shrine path.");
 case WAYSIGN:S(6,"Mondu lies just to the east. A note is pinned here. 'Lost, a brown calf named Clover. Pray tell Mara if thou hast seen her.'");
 case TOWNSIGN:S(6,"Welcome to Mondu. The chief holds court beneath the blue banners. The cattle pens lie south of the well.");
 case MARA:
 if(g.bell==2)S(4,"I shall keep Clover's bell beside my bed. If she comes home in the night, I want her to hear it.");
 if(g.bell==1)S(4,"Why, that is Clover's bell! She was the last calf taken. May I hold it, my lord?","Of course. Keep it safe.","I need it as proof. What didst thou hear?");
 if(g.mission==2)S(4,"The King sent thee? Then he believed me after all! I heard a voice the night they took Clover.","Tell me what it said.","Where did Clover vanish?");
 S(4,"Have you seen my calf? Her name is Clover. I used to hear her little bell from halfway across the village.","What happened that night?","Where might I find her bell?","I shall keep watch.");
 case 401:S(4,"Oh, how I missed that sound. Take my red cordial in thanks. There is something else I must tell thee.");
 case 402:S(4,"I heard my own voice calling her, sweet as honey. Only I was in bed, my lord. And the voice came from under the ground.");
 case 403:S(4,"A carter heard it beyond the bridge. Search the little path south of the road on the Mondu side. Please bring it back.");
 case 404:S(4,"From the pen just south of here. Look for her little hoofprints in the straw. They stop ever so suddenly.");
 case ELSA:
 if(g.thanks)S(5,"Use the cordial when the road draws blood. [Q] will let thee drink it.");
 if(g.herb)S(5,"Sweet sunwort! It will make a fine cordial. Shall I brew it for thee?","Aye, if thou wilt.","I shall keep the flower.");
 S(5,"I mend cuts and bruises. For a good red cordial, bring me sunwort from the path to Omnia's shrine, west of the bridge.");
 case 501:S(5,"There. I steeped it with a little honey. Take one draught when thou art hurt. [Q] will let thee drink it.");
 case TRACE:S(6,"Small hoofprints lead straight into the pen. The last pair sink deep, as if a great weight pulled the calf down. No tracks lead out.");
 case WELL:S(6,"A draught of cool well water restores thy strength. From far below comes a sound like a bell.");
 case PEN:S(6,"A note is tied to the fence. It reads, 'Gone to the pens. If Clover comes home, let her in.'");
 case DOOR:S(3,"His Grace is waiting at the far end of the red carpet, my lord. I dare not let thee leave before thy audience.");
 case CHIEF:S(2,"L-Lord June? Oh, praise Omnia! I am Kirodu, chief of Mondu. Forgive my shaking hands. I have scarcely slept in a fortnight.");
 case 601:S(2,"At first we blamed the local beasts for taking our cattle. Wolves, we thought. Or a hungry bear. But then we noticed something queer.");
 case 602:S(2,"Even the beasts will not come near our village now. The wolves flee from our very scent, as if something here frightens them.");
 case 603:S(0,"What shall I ask the chief?",g.witness?"Mara heard a voice beneath the earth.":g.bell?"I found a calf's bell by the bridge.":g.tracks?"The hoofprints stop inside the pen.":"What didst thou see that night?",g.shrine?"Omnia's light is with us. Speak freely.":"Take heart, Kirodu. I shall guard thy folk.","Give me time to speak with thy people.");
 case 604:S(2,"A voice? Then I did hear it! It called my name from the well. My own mother's voice, and she has been dead these twenty years.");
 case 605:S(2,"Clover's bell! The old cattle trail runs from that bridge to a hollow hill. My father sealed the trail when I was a boy.");
 case 606:S(2,"Aye, the ground sank beneath my feet there too. There are tunnels under the pens. Only one place leads down to them.");
 case 607:S(2,"A pale light on the hillside. Then all the dogs hid under the tables. Even now, I see that light when I shut my eyes.");
 case 608:S(2,"Bless thee, my lord. I shall gather everyone in the hall and set a watch. I was afeared to act alone.");
 case 609:S(2,"Aye, my lord. Find Mara by the pen or look at the tracks thyself. I shall be here when thou art ready.");
 case 610:S(2,"There is one place to begin thy search. Beyond the last field, where the hill opens like a mouth, lies the Cave of Lorkarada.");
 case 611:S(0,"The Cave of Lorkarada, then. Keep thy folk together, good Kirodu. I shall go at first light.");
 }
 S(6,"The wind falls still.");
}
#undef S
static void next(){
 int n=dialog,j=choice;choice=0;stamp=0;sound(TICK,.105f);
 switch(n){
 case 90:dialog=91;return;
 case KING:dialog=g.mission?(j?0:108):101;return;
 case 101:dialog=102;return;
 case 102:g.mission=j+1;
 if(!j){g.maxhp++;g.hp=g.maxhp;sound(PICK,.25);dialog=103;}
 else if(j==1)dialog=104;else{g.potion++;sound(PICK,.25);dialog=106;}return;
 case 104:dialog=105;return;
 case 103:case 105:case 106:dialog=107;return;
 case 107: say(g.mission==1?"Royal blessing   +1 heart":g.mission==2?"New lead   Find Mara by the pens":"Red cordial   +1");break;
 case GUARD:if(j<2){dialog=201+j;g.guard=1;return;}break;
 case SHRINE:if(!j){if(!g.shrine)g.maxhp++;g.hp=g.maxhp;g.shrine=1;dialog=301;sound(AURA,.3);return;}if(j==1){dialog=302;return;}break;
 case LOST:g.bell=1;sound(BELL,.24);dialog=303;return;
 case 303:say("Found   Clover's bell");break;
 case HERB:g.herb=1;sound(PICK,.23);say("Gathered   Sunwort");break;
 case MARA:
 if(g.bell==2)break;
 if(g.bell==1){if(j==0){g.bell=2;g.potion++;sound(BELL,.22);dialog=401;}else{dialog=402;g.witness=1;}return;}
 if(j<2){dialog=j?(g.mission==2?404:403):402;if(!j)g.witness=1;return;}break;
 case 401:g.witness=1;dialog=402;return;
 case 402:say("New lead   A voice beneath the earth");break;
 case ELSA:if(g.herb&&!g.thanks&&!j){g.thanks=1;g.potion++;g.herb=2;dialog=501;sound(PICK,.25);return;}break;
 case TRACE:g.tracks=1;say("New lead   Sunken hoofprints");break;
 case WELL:g.hp=g.maxhp;sound(PICK,.21);break;
 case CHIEF:dialog=601;return;
 case 601:dialog=602;return;
 case 602:dialog=603;return;
 case 603:
 if(j==2){dialog=609;return;}
 g.outcome=j?2:g.witness||g.bell||g.tracks?3:1;
 dialog=j?608:g.witness?604:g.bell?605:g.tracks?606:607;return;
 case 604:case 605:case 606:case 607:case 608:dialog=610;return;
 case 610:dialog=611;return;
 case 611:end();return;
 }
 closeTalk();
}
static int solid(float x,float y){
 Img m=masks[g.zone];
 if(x<6||x>=m.w-6||y<8||y>=m.h-3)return 1;
 if(g.zone==0&&y>419&&(!g.mission||x<222||x>318))return 1;
 if(g.zone==1&&!g.cut&&fabsf(x-465)<16&&y>174&&y<271)return 1;
 if(g.zone==1&&x<22&&(y<184||y>233))return 1;
 if(g.zone==1&&x>1077&&(y<182||y>242))return 1;
 if(g.zone==2&&x<22&&(y<270||y>330))return 1;
 each(i,obj){NPC p=obj[i];if(p.z==g.zone&&p.sprite>=0&&dist(x,y,p.x,p.y)<17)return 1;}
 for(int i=-4;i<=4;i+=4)if(m.p[(int)x+i+(int)y*m.w]&255)return 1;
 return 0;
}
static void move(float x,float y){
 if(!solid(g.x+x,g.y))g.x+=x;
 if(!solid(g.x,g.y+y))g.y+=y;
}
static void slash(){
 hitTime=.32f;attackFace=g.face;sound(BLADE,.33);if(g.zone!=1)return;
 if(!g.cut&&fabsf(g.x-465)<50&&fabsf(g.y-222)<48){
 g.cut=1;cutTime=.4f;sound(STRIKE,.28);burst(465,213,0xff9e59,46);say("The bridge is clear");save(1);
 }
 each(i,e){
 Enemy*p=e+i;if(p->hp<=0||dist(g.x,g.y,p->x,p->y)>49)continue;
 p->sleep=.47f;p->hp--;sound(STRIKE,.29);burst(p->x,p->y-9,0xfa7794,20);
 if(!p->hp){g.fallen|=1<<i;g.scored+=100;say("Shade vanquished   +100");burst(p->x,p->y-8,GOLD,19);sound(PICK,.14);
 if(g.hp<g.maxhp)g.hp++;save(1);}
 else{p->x=clamp(p->x+(p->x-g.x)*.42f,648,967);p->y+=(p->y-g.y)*.38f;}
 }}
static void enemies(){
 each(i,e){
 Enemy*p=e+i;if(!p->hp)continue;
 float d=dist(g.x,g.y,p->x,p->y);p->sleep-=dt;
 if(p->sleep>0)continue;
 float x=p->baseX+17*sinf(now*1.76+i*3),y=p->baseY+15*cosf(now+i*2),v=24;
 if(d<97&&g.x>637&&dist(g.x,g.y,p->baseX,p->baseY)<135){x=g.x;y=g.y;v=42;}
 float t=lo(1,v*dt/hi(.1f,dist(x,y,p->x,p->y)));
 p->x+=(x-p->x)*t;p->y+=(y-p->y)*t;
 if(d<16&&inv<=0){
 inv=1.28;g.hp--;p->sleep=.6;sound(FALL,.35);burst(g.x,g.y-14,0xf44044,12);
 if(g.hp<=0){respawn=1.55;return;}
 }
 }}
static void cursor(int n){
 if(key[UP]||key[LEFT]){choice=(choice+n-1)%n;sound(TICK,.13);}
 if(key[DOWN]||key[RIGHT]){choice=(choice+1)%n;sound(TICK,.13);}}
static void update(){
 now+=dt;age+=dt;
 if(key[MUTE])muted=!muted;
 if(mode==BOOK){
 loop(0,FABLE,.32f);loop(1,FIRE,.135f);loop(2,WIND,.07f);loop(3,RIVER,0);
 if(key[TAB]&&page){play(1);return;}
 if(turn>0){turn+=dt*1.17;
 if(turn>=1){turn=0;page++;age=0;
 if(page==2)sound(MARCH,.14);if(page==4)sound(STORM,.19);if(page==5)sound(AURA,.27);}
 return;}
 if(!page&&hasSave)cursor(2);
 if(key[ESC]){if(!page)quit=1;else{page=0;age=0;choice=0;}return;}
 if(key[ACT]||key[HIT]){
 if(!page&&hasSave&&!choice){play(0);return;}
 if(page==5){play(1);return;}
 sound(page%2?PAGE:PAPER,.39);turn=.001;
 }
 return;
 }
 if(mode==ENDING){
 loop(0,FABLE,.25);loop(1,CRICKETS,.13);loop(2,WIND,.18);loop(3,RIVER,0);
 if(age>1.8&&age-dt<=1.8)sound(RUMBLE,.23);
 if(age>4&&age-dt<=4)sound(WIN,.28);
 if(age>4){cursor(2);if(key[ACT]||key[ESC]){if(!choice&&!key[ESC]){play(0);say("Returned to Mondu");}else{mode=BOOK;page=choice=0;age=0;}}}
 return;}
 zoneTime+=dt;msgTime-=dt;stamp+=dt;
 loop(0,g.zone?LANE:HEARTH,dialog?.16:.26);loop(1,g.zone?BIRDS:FIRE,g.zone?.19:.13);
 loop(2,WIND,g.zone?.08:0);loop(3,RIVER,g.zone==1?.28f*clamp(1-fabsf(g.x-540)/190,0,1):0);
 if(startup){
 if(age>3.2f||key[ACT]||key[HIT]){startup=0;talk(90);}
 return;}
 if(respawn>0){respawn-=dt;if(respawn<=0){g.hp=g.maxhp;zone(1,411,228,1);say("Omnia has led thee back to the bridge");}return;}
 if(dialog){
 Speech s=lines(dialog);if(s.a)cursor(s.c?3:s.b?2:1);
 if(key[ACT]||key[HIT])next();return;}
 if(menu){
 if(key[ESC]||key[TAB]){menu=choice=0;return;}
 cursor(4);
 if(key[ACT]){
 if(choice==1){muted=!muted;return;}
 if(choice==2){save(1);mode=BOOK;page=0;age=0;turn=0;}
 if(choice==3){save(1);quit=1;}
 menu=choice=0;}
 return;}
 if(key[ESC]||key[TAB]){menu=1;choice=0;sound(PAPER,.22);save(1);return;}
 if(key[SKIP]){
 if(!g.potion)say("No cordials in thy satchel");
 else if(g.hp==g.maxhp)say("Thy hearts are full");
 else{g.hp=g.maxhp;g.potion--;sound(PICK,.29);say("Strength restored");save(1);}
 }
 inv-=dt;stepTime-=dt;hitTime-=dt;cutTime-=dt;
 each(j,sparks){Particle*p=sparks+j;if(p->life>0){p->x+=dt*p->vx;p->y+=dt*p->vy;p->vy+=dt*233;p->life-=dt;}}
 nearby=nearest();
 if(key[ACT]&&nearby){
 if(nearby==DOOR&&g.mission){zone(1,48,208,1);return;}
 talk(nearby);return;}
 float x=down[RIGHT]-down[LEFT],y=down[DOWN]-down[UP],v=dt*(down[DASH]?143:94);
 if(x&&y)v*=.7071f;
 walking=x||y;
 if(walking){
 if(x)g.face=x>0?1:3;else g.face=y>0?0:2;
 move(x*v,y*v);
 walkTime+=v*.07f;anim=(int)walkTime%4;
 if(stepTime<=0){stepTime=down[DASH]?.18:.26;sound(g.zone==0||(g.zone==1&&g.x>455&&g.x<630)?STONE:GRASS,.108);}
 }else anim=0;
 if((key[HIT]||down[HIT])&&hitTime<=0)slash();
 if(g.zone==0&&g.y>448)zone(1,48,208,1);
 else if(g.zone==1&&g.x<12)zone(0,270,399,2);
 else if(g.zone==1&&g.x>1088)zone(2,43,300,1);
 else if(g.zone==2&&g.x<12)zone(1,1050,213,3);
 if(g.zone==1)enemies();
 nearby=nearest();}
static void person(int who,int x,int y,int dir,int step){
 int col=(dir==3?1:dir)*4+step;
 oval(x,y-1,who==2?27:22,7,0x171128,106);
 if(!step)y+=2*(sin(now*3.2+x*.005)>0);
 sprite(people,x-40,y-80,80,88,col*40,who*44,40,44,dir==3,0);}
static void flame(int x,int y){
 int k=sin(now*9+x)*3+sin(now*13+y)*2;
 glow(x,y-4,86+k,0xff8d36,103);oval(x,y,12,8,0xe8451b,240);
 for(int j=0;j<5;j++){
 int t=(int)(now*37+j*7)%29;diamond(x+sin(j*5+now*9)*7+k*t/28,y-t/2,10-t/4,j%2?0xff9725:0xff5719);}
 oval(x,y-2,6,7,0xffef5e,255);diamond(x+k,y-8,5,0xfff0ae);
 rect(x+k*2,y-24+3*k,3,3,GOLD);}
static int X(float x){return 2*((int)x-camx);}
static int Y(float y){return 2*((int)y-camy);}
static void ground(int z){
 Img m=maps[z];for(int y=0;y<H/2;y++){
 U*q=m.p+(y+camy)*m.w+camx,*p=pix+2*y*W;
 for(int x=0;x<W/2;x++)p[2*x]=p[2*x+1]=q[x];
 memcpy(p+W,p,W*4);}
}
static void environment(){
 if(!g.zone){
 int braziers[][2]={{177,145},{363,145},{164,230},{376,230},{164,343},{376,343},{198,432},{342,432}};
 each(i,braziers)flame(X(braziers[i][0]),Y(braziers[i][1]-36));
 for(int i=0;i<4;i++){
 int x=X((int[]){94,201,339,446}[i]);
 for(int y=Y(62);y<Y(258);y++)if(y>=0&&y<H){
 float t=(y-Y(62))/392.f;box(x-32-158*t,y,56+91*t,1,0xffebb3,(1-t)*24);}}
 }else{
 if(g.zone==1){
 for(int i=0;i<110;i++){
 int y=(int)(now*28+i*89)%430;
 if(y>173&&y<263)continue;
 int x=545+(int)(14*sinf(y*.031)+7*cosf(y*.064))+i*47%88-44;
 box(X(x),Y(y),10+sin(i+now*2)*9,2,0xaffbf2,118);
 if(i%21==0)sparkle(X(x),Y(y),4+3*sin(now*4+i),0xcafffe);}
 if(!g.cut){for(int j=0;j<4;j++)icon(4,X(465),Y(190+18*j),58);}
 else if(cutTime>0)glow(X(465),Y(211),69,0xffbc55,cutTime*215);
 for(int j=0;j<3;j++){
 Enemy p=e[j];if(p.hp<=0)continue;
 int x=X(p.x),y=Y(p.y);oval(x,y,20,6,INK,95);
 y-=27+6*sin(now*4+j);glow(x,y,46,0xee3d69,49);
 icon(5,x,y,53);if(p.sleep>.3)glow(x,y,33,0xffceb9,174);}
 }else{
 int smoke[][2]={{227,90},{478,83},{697,89},{675,325}};
 each(i,smoke)for(int j=0;j<6;j++){
 float t=fmodf(now*.3f+j*.166f,1);
 oval(X(smoke[i][0])+t*39+sin(now*2+t*8)*5,Y(smoke[i][1])-t*84,7+t*14,7+t*13,0xfff9df,113-110*t);}
 for(int j=0;j<7;j++){int x=X(232+j*3),y=Y(388+j*2);oval(x+(j%2)*11,y,4,3,0x654332,186);}
 }
 each(i,obj){NPC p=obj[i];if(!visible(p))continue;
 int x=X(p.x),y=Y(p.y)-18+3*sin(now*4);
 if(p.id==PEN){int u=X(p.x),v=Y(p.y)-13;rect(u-12,v-11,26,27,0x633632);rect(u-11,v-11,23,24,0xffda90);rect(u-1,v-13,4,5,0x6c3731);for(int a=0;a<3;a++)rect(u-7,v-4+a*4,15-a*2,2,0xae6938);}
 if(p.id==HERB||p.id==LOST){glow(x,y,42,0xffce48,91);icon(p.id==LOST?1:2,x,y,36);}
 if(p.id==LOST||p.id==HERB||p.id==SHRINE||(p.id==TRACE&&!g.tracks)){sparkle(x+10,y-20,6+5*sin(now*3),0xffffd9);}
 }}
}
static void sword(int x,int y){
 if(hitTime<=.06)return;
 float a=(.32f-hitTime)/.26f,b=PI*(.5f-attackFace*.5f)+3.8f*(a-.5f);
 for(int i=0;i<36;i++){
 float t=b-.035*i;
 int k=(35-i)/5;float v=66-i*.35;
 line(x+(v-k)*cosf(t),y+(v-k)*sinf(t)*.78f,x+(v+k)*cosf(t),y+(v+k)*sinf(t)*.78f,i<13?0xfff7c3:i<24?0x97ffea:0x6dbac7,3);}
 float u=cosf(b),v=sinf(b)*.78f;
 line(x+12*u,y+12*v,x+72*u,y+72*v,0x423252,10);
 line(x+22*u,y+22*v,x+71*u,y+71*v,0xb5eeff,7);
 line(x+22*u,y+22*v,x+71*u,y+71*v,0xfffae2,3);
 line(x+24*u-13*v,y+24*v+13*u,x+24*u+13*v,y+24*v-13*u,GOLD,6);diamond(x+24*u,y+24*v,4,0xcc3543);
}
static void world(){
 camx=clamp(roundf(g.x)-240,0,maps[g.zone].w-480);camy=clamp(roundf(g.y)-151+(dialog?19:0),0,maps[g.zone].h-270);
 if(inv>1.05&&zoneTime>1.3){camx=clamp(camx+sin(now*67)*2,0,maps[g.zone].w-480);}
 ground(g.zone);environment();
 int x=X(g.x),y=Y(g.y);
 for(int pass=0;pass<2;pass++){
 each(i,obj){NPC p=obj[i];if(!visible(p)||p.sprite<0||(p.y>g.y)!=pass)continue;
 person(p.sprite,X(p.x),Y(p.y),0,0);
 if(!dialog&&p.id!=nearby&&((p.id==KING&&!g.mission)||p.id==CHIEF||(p.id==MARA&&g.mission==2&&!g.witness))){
 int u=X(p.x),v=Y(p.y)-88+4*sin(now*3);
 diamond(u,v,15,INK);diamond(u,v,12,GOLD);center(0,u,v,"!",INK);}
 }
 if(!pass){
 if(inv<=0||zoneTime<=1.2||((int)(inv*12)&1)==0)person(0,x,y,g.face,anim);
 sword(x,y-24);}}
 each(j,sparks){Particle*p=sparks+j;if(p->life>0)rect(X(p->x),Y(p->y),5,5,p->col);}
 for(int i=0;i<52;i++){
 int x1=(int)(117*i+41*sin(i+now*.38)+138-camx*.4+960)%960;
 int y1=540-((int)(i*78+now*(9+i%8)+camy*.37)%540);
 int a=124+114*sinf(i+now*2);box(x1,y1,3,3,0xfff6b9,a);
 if(i%14==0)sparkle(x1,y1,1+a/55,0xffdf78);}
 fog(0,88,0x100e25,108,1);fog(439,101,0x120c24,90,0);
}
static char*goal(){
 if(!g.mission)return "Speak to the King";
 if(!g.zone)return "Leave by the south gate";
 if(g.zone==1)return g.cut?"Follow the road east to Mondu":"Cut the thorns at the bridge";
 if(g.outcome)return "Chapter complete   Explore Mondu";
 return "Speak to Chief Kirodu";
}
static void label(int x,int y,const char*s,U color){
 int w=len(0,s)+38;
 box(x-w/2,y-17,w,35,INK,225);
 rect(x-w/2,y-17,w,1,0xe6b563);rect(x-w/2,y+17,w,1,0xe6b563);
 diamond(x-w/2,y,4,GOLD);diamond(x+w/2,y,4,GOLD);center(0,x,y-1,s,color);
}
static void hud(){
 int z=g.zone;char b[130];
 box(0,0,960,65,0x100b1e,94);rect(0,64,960,1,0xae7949);
 for(int j=0;j<g.maxhp;j++)icon(0,33+j*32,31,35);
 if(g.hp<g.maxhp)box(17+g.hp*32,14,(g.maxhp-g.hp)*32,35,INK,184);
 if(g.potion){icon(3,48+g.maxhp*32,30,34);sprintf(b,"x %d",g.potion);text(0,67+g.maxhp*32,30,b,MILK);}
 int wid=len(2,locations[z])/2+24;
 title(2,480,31,locations[z],MILK);diamond(480-wid,31,5,GOLD);diamond(480+wid,31,5,GOLD);
 title(0,868,32,"Tab   Journal",GOLD);
 if(nearby){NPC p=obj[focus];int u=X(p.x),v=Y(p.y);
 sprintf(b,"E    %s",p.tag);
 if((nearby==KING||nearby==CHIEF)&&v>172)label(u,v-95,b,MILK);
 else label(clamp(u,len(0,b)/2+30,W-len(0,b)/2-30),clamp(v-90,98,439),b,MILK);}
 char *s=goal();
 if(!g.mission&&age<18&&!nearby)s="WASD / Arrows   Move       E   Speak";
 if(z==1&&!g.cut&&g.x>314)s="Space    Cut the red thorns";
 if(z==1&&g.cut&&g.x>591&&g.x<962&&g.fallen!=7)s="Space    Swing sword       Shift    Run";
 if(msgTime>0)s=toast;
 label(480,501,s,msgTime>0?MINT:MILK);
 if((g.mission&&z==0&&g.y>297)||(z==1&&g.x>887)){
 int x=z==0?X(270):905,y=z==0?438:Y(213),b=5*sin(now*5);
 for(int i=0;i<2;i++){
 int k=i*10+b;
 if(z==0){line(x-10,y+k,x,y+10+k,GOLD,5);line(x,y+10+k,x+10,y+k,GOLD,5);}
 else{line(x+k,y-10,x+k+10,y,GOLD,5);line(x+k+10,y,x+k,y+10,GOLD,5);}}}
}
static const char*names[]={"Lord June","The King","Chief Kirodu","Sir Alden","Mara","Dame Elsin","Melior"};
static int wrap(int f,int x,int y,const char*s,int w,int h,U c,int show){
 int n=0;
 while(*s){
 char b[512];int last=0,j=0,l=0;
 while(s[j]&&s[j]!='\n'&&j<510){
 l+=widths[f][s[j]-32];
 if(s[j]==' ')last=j;
 if(l>w&&last){j=last;break;}j++;}
 memcpy(b,s,j);b[j]=0;if(show)text(f,x,y,b,c);s+=j;
 if(*s==' '||*s=='\n')s++;
 y+=h;n++;}
 return n;
}
static void speech(){
 Speech m=lines(dialog);
 int n=m.c?3:m.b?2:m.a?1:0;
 int w=660,rows=wrap(1,0,0,m.s,w,33,MILK,0),h=hi(195,(n?78:93)+33*rows+31*n);
 int y=516-h;
 frame(29,y,902,h,0x18152b,247);
 int top=y+(h-152)/2;
 frame(50,top,152,152,0x2e2238,255);
 if(m.who<6)sprite(face,59,top+9,134,134,m.who%3*512+3,m.who/3*512+3,506,504,0,0);
 else sprite(seal,77,top+27,98,98,0,0,40,40,0,0);
 char *name=(char*)names[m.who];
 if(dialog==LEFTGUARD||dialog==DOOR)name="Royal Guard";
 text(2,226,y+30,name,GOLD);
 int x1=226+len(2,name)+21;
 line(x1,y+31,n?640:886,y+31,0x7f523a,2);diamond(x1,y+31,4,GOLD);diamond(n?640:886,y+31,4,GOLD);
 wrap(1,226,y+67,m.s,w,33,MILK,1);
 if(n){
 const char *items[]={m.a,m.b,m.c};
 for(int i=0;i<n;i++){
 int v=y+74+rows*33+31*i;
 if(choice==i){box(220,v-14,665,29,0x814036,185);diamond(235,v,6,GOLD);}
 text(0,253,v,items[i],i==choice?GOLD:MILK);}
 text(0,670,y+29,"Up / Down    E   Choose",0xe6b97b);
 }else{
 int v=490+3*sinf(now*6);text(0,779,489,"E   Next",GOLD);line(870,v-4,877,v+3,GOLD,3);line(877,v+3,884,v-4,GOLD,3);}
}
static void journal(){
 box(0,0,W,H,INK,160);frame(80,38,800,464,0x171628,249);
 title(3,480,84,"June's Journal",GOLD);rule(480,122,677);
 text(2,124,159,"The Silent Herd",GOLD);text(1,124,198,goal(),MILK);
 char buf[128];sprintf(buf,"Shades vanquished   %d / 3       Score   %d",g.scored/100,g.scored);text(0,124,234,buf,MINT);
 int y=273;char *items[]={g.bell==2?"Clover's bell returned":g.bell?"Clover's bell":"",g.witness?"Mara heard a voice below":g.tracks?"The prints sink into the pen":"",g.herb==1?"Sunwort":g.thanks?"Sunwort brewed":"",g.shrine?"Omnia's blessing":"",g.potion?"Red cordial":""};
 each(i,items)if(*items[i]){icon((int[]){1,1,2,6,3}[i],140,y,29);text(0,167,y,items[i],MILK);y+=28;}
 if(y==273)text(0,124,278,"Thy satchel is empty.",0xcfaf89);
 rect(543,147,1,260,0x985639);
 char *opt[]={"Resume",muted?"Sound   Off":"Sound   On","Save and close book","Save and quit"};
 each(i,opt){int v=161+35*i;if(i==choice)diamond(580,v,6,GOLD);text(1,600,v,opt[i],i==choice?GOLD:MILK);}
 text(0,580,316,"WASD / Arrows    Walk",0xf7c179);text(0,580,343,"E / Enter    Speak or inspect",MILK);
 text(0,580,370,"Space    Sword      Shift    Run",MILK);text(0,580,397,"Q    Drink cordial",MILK);
 rule(480,431,676);center(0,480,463,"Esc   Back          F11   Full screen          M   Sound          Enter   Choose",0xefbb74);
}
static void ending(){
 camx=camy=0;ground(3);
 for(int j=0;j<16;j++){
 int x=480+144*sinf(j*5.1f+now*.5f),y=292-(int)(j*43+now*14)%195;
 sparkle(x,y,3+3*sin(j+now*2),0x98ebef);}
 glow(474,222,96,0x64c6c2,46+26*sin(now*2));
 person(0,480,358,2,0);
 fog(0,145,INK,233,1);title(3,480,55,"The Cave of Lorkarada",MILK);
 if(age>1.3){fog(333,89,INK,246,0);box(0,422,W,118,INK,246);
 title(2,480,390,(char*[]){"","From the dark came the faint ring of a bell.","Behind him, the doors of the hall closed. His people were safe.","Beneath the hill, a voice whispered the knight's name."}[g.outcome],MILK);
 rule(480,419,460);title(2,480,449,"End of Chapter I",GOLD);}
 if(age>4){
 center(0,350,495,"Return to Mondu",choice?MILK:GOLD);center(0,648,495,"Close the book",choice?GOLD:MILK);
 diamond(choice?553:243,495,6,GOLD);center(0,480,523,"Left / Right      Enter",0xc19a6f);}
 if(age<.7)box(0,0,W,H,INK,(1-age/.7)*255);
}
static void draw(){
 if(mode==BOOK)book();
 else if(mode==ENDING)ending();
 else{
 world();
 if(startup){
 box(0,0,W,H,0x160f23,165);title(2,480,193,"Chapter I",GOLD);rule(480,225,354);title(5,480,284,"The Silent Herd",MILK);
 }else if(menu)journal();
 else if(respawn>0){box(0,0,W,H,INK,153);title(3,480,265,"Rise again, Lord June",MILK);}
 else if(dialog)speech();else hud();
 if(zoneTime<.26)box(0,0,W,H,INK,(1-zoneTime/.26)*255);
 }}

#ifdef _WIN32
static HWND win;static int cw,ch,active=1;
static RECT prior;
static void redraw(HDC dc){
 BITMAPINFO b={0};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);b.bmiHeader.biWidth=W;b.bmiHeader.biHeight=-H;b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;b.bmiHeader.biCompression=BI_RGB;
 int w=lo(cw,ch*W/H),h=w*H/W,u=(cw-w)/2,v=(ch-h)/2;
 if(u>0){PatBlt(dc,0,0,u,ch,BLACKNESS);PatBlt(dc,u+w,0,cw-u-w,ch,BLACKNESS);}
 if(v>0){PatBlt(dc,0,0,cw,v,BLACKNESS);PatBlt(dc,0,v+h,cw,ch-v-h,BLACKNESS);}
 SetStretchBltMode(dc,COLORONCOLOR);
 StretchDIBits(dc,u,v,w,h,0,0,W,H,pix,&b,DIB_RGB_COLORS,SRCCOPY);
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM k,LPARAM l){
 switch(m){
 case WM_DESTROY:quit=1;return 0;
 case WM_CLOSE:quit=1;return 0;
 case WM_PAINT:{PAINTSTRUCT p;HDC dc=BeginPaint(w,&p);redraw(dc);EndPaint(w,&p);return 0;}
 case WM_ERASEBKGND:return 1;
 case WM_SIZE:cw=LOWORD(l);ch=HIWORD(l);return 0;
 case WM_ACTIVATEAPP:active=!!k;memset(down,0,sizeof down);memset(key,0,sizeof key);return 0;
 case WM_KEYUP:case WM_KEYDOWN:{
 int j=-1;
 switch(k){
 case VK_UP:case 'W':j=UP;break;case VK_DOWN:case 'S':j=DOWN;break;
 case VK_LEFT:case 'A':j=LEFT;break;case VK_RIGHT:case 'D':j=RIGHT;break;
 case VK_RETURN:case 'E':case 'Z':j=ACT;break;case VK_SPACE:case 'X':j=HIT;break;
 case VK_SHIFT:j=DASH;break;case VK_ESCAPE:j=ESC;break;case VK_TAB:j=TAB;break;
 case 'Q':j=SKIP;break;case 'M':j=MUTE;break;case VK_F11:j=FULL;break;}
 if(j>=0){if(m==WM_KEYDOWN&&!down[j]&&!(l&(1L<<30)))key[j]=1;down[j]=m==WM_KEYDOWN;}
 return 0;}}
 return DefWindowProcW(w,m,k,l);}
static void fullscreen(){
 fs=!fs;
 if(fs){
 GetWindowRect(win,&prior);MONITORINFO info={sizeof(MONITORINFO)};
 GetMonitorInfoW(MonitorFromWindow(win,MONITOR_DEFAULTTONEAREST),&info);
 RECT r=info.rcMonitor;SetWindowLongW(win,GWL_STYLE,WS_POPUP|WS_VISIBLE);
 SetWindowPos(win,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
 }else{
 SetWindowLongW(win,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
 SetWindowPos(win,HWND_TOP,prior.left,prior.top,prior.right-prior.left,prior.bottom-prior.top,SWP_FRAMECHANGED);}
}
static HWAVEOUT device;
#define BS 480
static short samples[5][BS];
static WAVEHDR blocks[5];
static void pump(){
 static int pos=0;
 if(!device)return;
 for(int i=0;i<5;i++){
 WAVEHDR *b=blocks+pos;if(b->dwFlags&WHDR_INQUEUE)break;
 if(active)audio(samples[pos],BS);else memset(samples[pos],0,sizeof samples[pos]);
 waveOutWrite(device,b,sizeof *b);pos=(pos+1)%5;
 }}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR cmd,int show){
 SetProcessDPIAware();
 init();save(0);
 WNDCLASSW wc={0};wc.style=CS_OWNDC;wc.hInstance=inst;wc.lpfnWndProc=proc;wc.lpszClassName=L"LordJune";wc.hIcon=LoadIconW(inst,MAKEINTRESOURCEW(1));wc.hCursor=LoadCursorW(NULL,MAKEINTRESOURCEW(32512));
 RegisterClassW(&wc);
 int sx=GetSystemMetrics(SM_CXSCREEN),sy=GetSystemMetrics(SM_CYSCREEN);
 float sc=lo(1.5f,lo((sx-36)/960.f,(sy-100)/540.f));if(sc>=1&&sc<1.5)sc=1;
 RECT r={0,0,(int)(W*sc),(int)(H*sc)};AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
 int w=r.right-r.left,h=r.bottom-r.top;
 win=CreateWindowExW(0,wc.lpszClassName,L"The Legend of Lord June",WS_OVERLAPPEDWINDOW,(sx-w)/2,(sy-h)/2,w,h,NULL,NULL,inst,NULL);
 if(!win)return 1;
 draw();ShowWindow(win,SW_SHOW);UpdateWindow(win);
 WAVEFORMATEX format={WAVE_FORMAT_PCM,1,24000,48000,2,16,0};
 if(waveOutOpen(&device,WAVE_MAPPER,&format,0,0,CALLBACK_NULL)==MMSYSERR_NOERROR){
 each(i,blocks){blocks[i].lpData=(char*)samples[i];blocks[i].dwBufferLength=sizeof samples[i];waveOutPrepareHeader(device,&blocks[i],sizeof(WAVEHDR));}
 }else device=NULL;
 timeBeginPeriod(1);
 LARGE_INTEGER f,last,t;QueryPerformanceFrequency(&f);QueryPerformanceCounter(&last);
 while(!quit){
 MSG m;while(PeekMessageW(&m,NULL,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}
 if(quit)break;
 QueryPerformanceCounter(&t);dt=lo(.045f,(double)(t.QuadPart-last.QuadPart)/f.QuadPart);
 if(!active||IsIconic(win)){pump();Sleep(24);last=t;continue;}
 if(dt<.0162f){pump();Sleep(1);continue;}
 last=t;
 if(key[FULL])fullscreen();
 update();memset(key,0,sizeof key);draw();
 HDC dc=GetDC(win);redraw(dc);ReleaseDC(win,dc);pump();
 }
 if(mode==GAME&&!dialog&&!startup&&g.hp>0)save(1);
 if(device){waveOutReset(device);each(i,blocks)waveOutUnprepareHeader(device,&blocks[i],sizeof(WAVEHDR));waveOutClose(device);}
 timeEndPeriod(1);DestroyWindow(win);return 0;
}
#endif
