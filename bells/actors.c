#include "grab.h"
int main(){init();play(1);fade=0;now=3;clockgame=1;
 for(int i=0;i<=26;i++)if(!i||human(i)){
 int n=i>8?i-7:i;
 figure(i,75+(n%8)*140,161+180*(n/8),2,0,0);center(7,75+(n%8)*140,187+180*(n/8),names[i],CREAM);}
 grab(351);}
