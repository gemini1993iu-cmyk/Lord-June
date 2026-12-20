#include "grab.h"
int main(){
 init();dt=1.f/24;play(1);age=3;now=4;fade=0;
 g.watch=1;draw();grab(0);talk(90);since=1;draw();grab(1);
 int ids[]={1,2,3,4,5,6,7,8,17,18,19,20,21,22,23,24,25,26,27};
 for(int i=0;i<countof(ids);i++){int n=ids[i];NPC o=obj[n];zone(o.z,o.x-22,o.y+44,0);talk(n);since=1;fade=0;draw();grab(n+1);if(n==1){dialog=102;draw();grab(40);}}
 zone(0,352,242,0);dialog=0;fade=0;draw();grab(301);
 for(int i=0;i<14;i++){zone(i,i==5?427:i==10?687:i==12||i==13?448:i==0?352:320,i==5?250:i==0?245:283,0);dialog=0;fade=0;draw();grab(60+i);}
 for(int i=0;i<850;i++){Speech s=lines(i);if(s.a){for(int j=0;j<3;j++){const char*t=j==0?s.a:j==1?s.b:s.c;if(t&&len(0,t)>441)fprintf(stderr,"long %d %d %s\n",i,len(0,t),t);}}}
}
