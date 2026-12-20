#include "grab.h"
int main(int argc,char**argv){init();int n=argc>1;FILE *f=fopen(n?"intro.pcm":"check.pcm","wb");dt=1.f/24;short s[2000];
for(int i=0;i<24*130&&mode==TALE;i++){
 if(i==49)key[ACT]=1;update();memset(key,0,sizeof key);if(mode!=TALE)break;
 if(n|| (age<1.05&&age>=1)){draw();if(age<1.05&&age>=1)grab(100+page);}
 if(n){audio(s,1000);fwrite(s,2,2000,f);fwrite(pix,4,W*H,stdout);}}
 fclose(f);return 0;}
