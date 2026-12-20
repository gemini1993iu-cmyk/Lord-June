#include "grab.h"
int main(){init();now=3.7;int cast[]={0,1,2,3,4,5,6,7,8,16,17,18,19,20,21,22,23,24,25,26,27,28,29};
for(int i=0;i<countof(cast);i++){
 int n=cast[i];rect(0,0,W,H,0x898998);
 closeup(n,0,1);closeup(n,1,0);
 camera(160,216,vec(0,.9,0),.4,.04,4,370,0);portraitView=2;actor3(n,vec(0,0,0),1,.05,0,0,0,0,n==0?1:0);
 composite(335,0,3,0,139);grab(n+300);}
}
