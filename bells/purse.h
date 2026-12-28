// Exact change. The legacy purse field held small units, never floats.
enum {SILVER_IN_COPPER=12, GOLD_IN_COPPER=240, DAY_PAY=12, HART_FEE=4, BELL_FEE=2};
static const char *money(int n){
 static char fmt[8][40];static unsigned idx;
 char *s=fmt[idx++%8];int p=0;
 if(n>=240)p+=sprintf(s,"%dg ",n/240);
 if((n/12)%20)p+=sprintf(s+p,"%ds ",n/12%20);
 if(n%12||!p)sprintf(s+p,"%dc",n%12);else s[p-1]=0;
 return s;
}
static void wallet(int x,int y,int step,int h){
 int v[]={g.copper/240,g.copper/12%20,g.copper%12};
 each(i,coins){
  Img a=coins[i];int u=x+i*step;
  int frame=(int)(now*7+i)%8;
  sprite(a,u-h/2,y-h/2,h,h,32*frame+5,0,23,23,0,0);
  char s[12];sprintf(s,"%d",v[i]);
  text(11,u+h/2+4,y,s,((U[]){GOLD,0xe3eeff,0xffac78})[i]);
 }
}
