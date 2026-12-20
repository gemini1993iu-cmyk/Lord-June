#include "grab.h"
int main(){
 init();for(int j=0;j<29;j++){page=j;age=cuts[j].t*.59;now+=cuts[j].t;draw();grab(100+j);}
 for(int k=0;k<7;k++){page=4;age=cuts[4].t*(k+.5)/7;now=13+age;draw();grab(430+k);}
 for(int k=0;k<8;k++){page=8;age=k*.15;now=23+age;draw();grab(450+k);}
}
