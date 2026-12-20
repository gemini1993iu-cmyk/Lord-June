#include "main.c"
void grab(int n){
 char name[50];sprintf(name,"img%d.ppm",n);FILE*f=fopen(name,"wb");
 fprintf(f,"P6\n%d %d\n255\n",W,H);
 for(int i=0;i<W*H;i++){fputc(pix[i]>>16,f);fputc(pix[i]>>8,f);fputc(pix[i],f);}fclose(f);
}
int main(){init();now=3;
 for(int i=0;i<13;i++){shot(i,now);grab(i);}
}

