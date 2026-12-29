// Native routing checks. With a path, verify a game exported by the studio.
#include "main.c"
#include <assert.h>
static int activeCue(void){
 return voices[0].target?voices[0].id:voices[2].target?voices[2].id:-1;
}
static void render(void){
 static short buf[48000];
 audio(buf,24000);
}
// A two-song fixture with constant energy on opposite sides makes a missing
// sample, skipped intro, dip, hard cut or premature wrap easy to spot.
static void checkQueue(void){
 enum {FRAMES=120000, LENGTH=4*FRAMES, FOOT=FOOTER_BYTES+16};
 static U words[(4+3*LENGTH+FOOT)/4];
 byte *data=(byte*)words;size_t bytes=sizeof words;
 U *sizes=words+1+3*FRAMES;
 sizes[TALE_CUE]=sizes[CUES]=sizes[CUES+1]=LENGTH;
 sizes[CUES+2]=2;sizes[CUES+3]=24000;
 memcpy(data+bytes-8,"BELLPCM2",8);
 short *a=(short*)(words+1+FRAMES),*b=a+2*FRAMES;
 for(int i=0;i<FRAMES;i++){a[2*i]=8000;b[2*i+1]=8000;}
 sizes[CUES+2]=MAX_QUEUE+1;assert(!readScore(data,bytes));
 sizes[CUES+2]=2;sizes[CUES+3]=0;assert(!readScore(data,bytes));
 sizes[CUES+3]=24000;sizes[CUES]=0;assert(!readScore(data,bytes));
 sizes[CUES]=LENGTH;assert(readScore(data,bytes));
 assert(playlist.count==2&&playlist.overlap==24000);
 for(int i=0;i<FRAMES+FRAMES-24000;i++){
  float l,r;queueFrame(&l,&r);
  assert(fabsf(sq(l)+sq(r)-64000000)<24);
  if(i==FRAMES-12000||i==2*FRAMES-36000)assert(fabsf(l-r)<1);
  if(i==FRAMES-1)assert(playlist.index==1&&playlist.pos==24000);
 }
 assert(playlist.index==0&&playlist.pos==24000);
 memset(voices,0,sizeof voices);volume[0]=4;
 titlepage();update();assert(activeCue()==PLAYLIST_ID);
 render();assert(playlist.pos==48000);
 cutTo(1);update();assert(activeCue()==SOUNDS+TALE_CUE);
 render();int pos=playlist.pos;assert(pos==66000);
 for(int i=2;i<=17;i++){
  cutTo(i);update();render();
  assert(activeCue()==SOUNDS+TALE_CUE&&playlist.pos==pos);
 }
 play(1);g.watch=1;update();render();
 assert(activeCue()==PLAYLIST_ID&&playlist.pos==pos+24000);
 scoreLoop(10,2,.35);render();assert(playlist.pos==pos+48000);
 pit.fighting=0;cavernMix(0);assert(activeCue()==PLAYLIST_ID);
 pit.fighting=1;cavernMix(5);assert(activeCue()==PLAYLIST_ID);
 playlist.count=1;playlist.index=0;playlist.pos=FRAMES-1;
 float l,r;queueFrame(&l,&r);
 assert(playlist.index==0&&playlist.pos==24000&&l>7999);
 puts("PASS playlist order, equal power, wrap, single track, title, opening priority, pause, resume, depth, guardian and bad metadata");
}
static void effectsCheck(){
 static short v[48000];
 memset(voices,0,sizeof voices);
 // Compare the two buses in the actual sample mixer, including the
 // cave return and the release after an eighteen-voice steel cluster.
 caveSend=.21;caveTail=.76;room=1;
 for(int i=0;i<6;i++){sound(11,.67);sound(12,.62);sound(41,.42);}
 audio(v,24000);int peak=0;
 each(i,v)peak=hi(peak,abs(v[i]));
 assert(peak<=12500&&peak>4000);
 caveSend=0;memset(voices,0,sizeof voices);
 for(int j=0;j<4;j++)audio(v,24000);
 sound(76,.64);audio(v,24000);int steps=0;
 each(i,v)steps+=abs(v[i]);
 assert(steps>40000);
 memset(voices,0,sizeof voices);for(int j=0;j<5;j++)audio(v,24000);
 // A constant left-only custom cue must not appear in the right ear
 // or bleed into the effects return when its fader is down.
 static short monoSide[48000];for(int j=0;j<24000;j++)monoSide[2*j]=8000;
 clips[SOUNDS]=(Clip){monoSide,24000,2};
 voices[0]=(Voice){SOUNDS,0,.5,.5,1};
 audio(v,24000);assert(v[11000]==4000);
 for(int j=0;j<24000;j++)assert(!v[2*j+1]);
 volume[0]=0;audio(v,24000);each(i,v)assert(!v[i]);
 volume[0]=4;memset(voices,0,sizeof voices);clips[SOUNDS]=(Clip){0};
 printf("PASS independent music bus, steps and eighteen effect peaks %d\n",peak);
}
int main(int argc,char**argv){
 init();dt=1.f/24;
 if(argc>1){
  FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);
  long n=ftell(f);rewind(f);byte *p=malloc(n);assert(fread(p,1,n,f)==n);fclose(f);
  assert(readScore(p,n));
  printf("Playlist %d, overlap %d\n",playlist.count,playlist.overlap);
  for(int k=0;k<playlist.count;k++){
   Clip c=playlist.tracks[k];int hits=0;
   for(int i=1;i<c.n;i++)if(c.p[2*i-2]<0&&c.p[2*i]>=0)hits++;
   printf("song %d, frames %d, frequency %d\n",k,c.n,(int)round(hits*24000./c.n));
  }
  for(int k=0;k<CUES;k++)if(clips[SOUNDS+k].n){
   memset(voices,0,sizeof voices);render();render();scoreLoop(k,1,.35);
   short v[48000];audio(v,24000);
   int hits=0,peak=0;
   for(int i=1201;i<=22800;i++){
    if(v[2*i-2]<0&&v[2*i]>=0)hits++;
    if(abs(v[2*i])>peak)peak=abs(v[2*i]);
   }
   printf("cue %d, frames %d, frequency %d, peak %d\n",k,clips[SOUNDS+k].n,(int)round(hits/0.90),peak);
  }
  return 0;
 }
 effectsCheck();
 static short buf[2+2400*2*CUES+FOOTER_BYTES/2];
 size_t n=sizeof buf;
 byte *data=(byte*)buf;
 U *sizes=(U*)(data+n-FOOTER_BYTES);
 for(int i=0;i<CUES;i++)sizes[i]=2400*4;
 assert(!readScore(data,n));
 memcpy(data+n-8,"BELLPCM1",8);
 assert(!readScore(data,7));
 sizes[0]=0xffffffff;assert(!readScore(data,n));
 sizes[0]=9604;assert(!readScore(data,n));
 sizes[0]=9600;
 for(int i=2;i<2+4800*CUES;i++)buf[i]=(i&1)?-2000:2000;
 assert(readScore(data,n));
 titlepage();update();assert(activeCue()==SOUNDS+TITLE_CUE);render();
 for(int i=1;i<=17;i++){
  cutTo(i);update();assert(activeCue()==SOUNDS+TALE_CUE);
  if(i==4)assert(voices[2].pos||voices[0].pos);
  render();
 }
 play(1);g.watch=1;fade=0;update();assert(activeCue()==SOUNDS+4);
 render();assert(voices[1].id==133||voices[3].id==133);
 int ix=voices[0].target?0:2;
 talk(90);update();assert(voices[ix].target<.3&&voices[ix].target>0);closeTalk();
 duel=1;update();assert(activeCue()==SOUNDS+DUEL_CUE);duel=0;
 for(int i=0;i<6;i++){
  pit.fighting=0;cavernMix(i);assert(activeCue()==SOUNDS+34+i);render();
  pit.fighting=1;cavernMix(i);assert(activeCue()==SOUNDS+GUARDIAN_CUE+i);render();
 }
 memset(voices,0,sizeof voices);scoreLoop(4,1,.35);
 short sample[20000];audio(sample,10000);
 assert(sample[18000]>0&&sample[18001]<0);
 volume[0]=0;render();render();audio(sample,10000);each(i,sample)assert(!sample[i]);
 sound(11,.3f);audio(sample,10000);int audible=0;each(i,sample)if(sample[i])audible++;assert(audible);
 clips[SOUNDS+4]=(Clip){0};scoreLoop(4,1,.35);assert(activeCue()==1);
 puts("PASS custom score, bad trailers, both music voices, stock fallback, ducking, FX, 6 guardian and depth pairs");
 checkQueue();
}
