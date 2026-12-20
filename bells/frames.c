#include "grab.h"
#include <assert.h>
int main(){
 init();for(int j=0;j<countof(cuts);j++){page=j;age=cuts[j].t*.59;now+=cuts[j].t;draw();grab(100+j);
 assert(len(6,cuts[j].top)<1110&&len(6,cuts[j].bottom)<1110);}
 for(int k=0;k<7;k++){page=3;age=.13*k;now=10+age;draw();grab(430+k);}
}
