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
int main(int argc,char**argv){
 init();dt=1.f/24;
 if(argc>1){
  FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);
  long n=ftell(f);rewind(f);byte *p=malloc(n);assert(fread(p,1,n,f)==n);fclose(f);
  assert(readScore(p,n));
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
}
