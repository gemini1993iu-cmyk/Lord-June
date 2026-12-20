// Staged gameplay clips, captured through the game's input, renderer and mix.
#include "main.c"
#include <assert.h>
static FILE *mixdown;
static void take(int n,int k){
 if(k>=0)key[k]=1;
 for(int j=0;j<n;j++){
  update();memset(key,0,sizeof key);
  short samples[2000];audio(samples,1000);draw();
  fwrite(pix,4,W*H,stdout);fwrite(samples,2,2000,mixdown);
 }
}
static void at(int z,int x,int y){zone(z,x,y,2);headtime=0;take(22,-1);}
int main(){
 init();dt=1.f/24;play(1);g.watch=1;g.guard=2;g.toll=1;g.mission=2;
 mixdown=fopen("pasture.pcm","wb");assert(mixdown);
 at(13,102,238);take(34,ACT);assert(menu==4&&tending<0);
 take(25,ACT);take(14,DOWN);take(22,ACT);take(6,ESC);
 down[RIGHT]=1;take(28,-1);down[RIGHT]=0;down[DOWN]=1;take(9,-1);down[DOWN]=0;
 take(12,-1);take(41,ACT);assert(menu==4&&tending==0);take(57,ACT);
 at(10,330,428);take(21,ACT);assert(menu==4&&tending==5);
 take(13,DOWN);take(9,ACT);for(char *p="Pip";*p;p++){petType(*p);take(5,-1);}
 take(22,ACT);take(9,UP);take(47,ACT);
 at(8,343,307);take(30,-1);
 at(6,379,309);take(30,-1);
 at(18,366,325);take(25,-1);
 at(10,1034,497);down[DOWN]=1;take(69,-1);down[DOWN]=0;assert(g.y>760);take(50,-1);
 fclose(mixdown);
}
