#include "main.c"
void grab(int n){
 if(getenv("NO_STILLS"))return;
#ifndef _WIN32
 if(getenv("WEBP_STILLS")){
  char cmd[144];
  snprintf(cmd,sizeof cmd,"convert -size %dx%d -depth 8 bgra:- -alpha off -quality 90 out/still%d.webp",W,H,n);
  FILE *pipe=popen(cmd,"w");
  if(!pipe||fwrite(pix,4,W*H,pipe)!=W*H||pclose(pipe))exit(1);
  return;
 }
#endif
 char name[50];sprintf(name,"img%d.ppm",n);FILE*f=fopen(name,"wb");
 fprintf(f,"P6\n%d %d\n255\n",W,H);
 for(int i=0;i<W*H;i++){fputc(pix[i]>>16,f);fputc(pix[i]>>8,f);fputc(pix[i],f);}fclose(f);
}
