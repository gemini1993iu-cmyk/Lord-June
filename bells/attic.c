// Offline tile composition pass. Build against the base pack and LPC sheets.
#include "main.c"
#include <assert.h>
static Img sheetFile(char *path){
 FILE *f=fopen(path,"rb");assert(f);
 fseek(f,0,SEEK_END);int n=ftell(f);rewind(f);byte *buf=malloc(n);assert(fread(buf,1,n,f)==n);fclose(f);
 int k;Img a;a.p=(U*)stbi_load_from_memory(buf,n,&a.w,&a.h,&k,4);free(buf);assert(a.p);
 for(int i=0;i<a.w*a.h;i++){U c=a.p[i];a.p[i]=(c&0xff00ff00u)|((c>>16)&255)|((c&255)<<16);}
 return a;
}
static U floorplan[640*448],solidPlan[640*448],depthPlan[640*448];
static void footprint(int x,int y,int w,int h){
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)solidPlan[j*640+i]=255;
}
static void place(Img a,int u,int v,int w,int h,int x,int y,int dw,int dh,int base){
 assert(u>=0&&v>=0&&u+w<=a.w&&v+h<=a.h&&x>=0&&y>=0&&x+dw<=640&&y+dh<=448);
 for(int j=0;j<dh;j++)for(int i=0;i<dw;i++){
  int q=(j+y)*640+x+i;
  U c=a.p[u+w*i/dw+(v+h*j/dh)*a.w];
  if(c>>24){floorplan[q]=mix(floorplan[q],c,(c>>24)+1);if(base&&c>>31)depthPlan[q]=base;}
 }
}
static void oak(int x,int y,int w,int h){
 rect(x-2,y-1,w+4,h+3,0x150f16);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int t=w>h?j:i,l=w>h?i:j;
  dot(x+i,y+j,mix(0x392223,0xac6e43,t==1?197:t==0?98:(int)(8+86*rng(t*153+l/24))));
 }
 for(int j=6;j<h;j+=64)for(int i=5;i<w;i+=52){rect(x+i,y+j,3,3,0x281723);rect(x+i,y+j,2,1,0x987451);}
}
static void dumpMap(char *path,U *src){
 FILE*f=fopen(path,"wb");assert(f);assert(fwrite(src,4,640*448,f)==640*448);fclose(f);
}
int main(){
 init();rw=640;rh=448;targetPixels=floorplan;
 Img inn=maps[17],tavern=sheetFile("pipeline/sheets/11-tavern-deco.png"),house=sheetFile("pipeline/sheets/5-city_inside.png"),deco=sheetFile("pipeline/sheets/6-interior.png"),small=sheetFile("pipeline/sheets/19-Clutter.png"),tables=sheetFile("pipeline/sheets/20-Tables.png"),bed=sheetFile("pipeline/sheets/27-Beds, Single A.png");
 for(int y=0;y<448;y++)for(int x=0;x<640;x++){
  int q=y*640+x,inside=x>=76&&x<564&&y>=37&&y<386;
  solidPlan[q]=(inside&&y>=132)||(y>=380&&x>=270&&x<370)?2:255;
  floorplan[q]=inn.p[(37+x%48)+640*(2+y%86)];
  if(y>=126)floorplan[q]=tint(inn.p[236+x%128+640*(240+y%80)],.78f,.69f,.64f);
  if(!inside)floorplan[q]=tint(floorplan[q],.18,.18,.25);
 }
 for(int i=0;i<2;i++){
  int x=i?366:260;
  oak(x,380,14,68);
  oak(i?380:69,384,191,18);
 }
 for(int j=0;j<7;j++){
  int y=379+10*j;
  oak(275,y,90,8);box(273,y,94,10,0x050712,43+j*29);
 }
 oak(75,113,490,13);oak(75,30,490,16);
 for(int x=0;x<2;x++){
  oak(x?555:69,30,16,351);oak(x?400:222,44,13,84);
  for(int j=0;j<68;j++)rect(x?490+j:134-j,45+j,17,2,0x52312a);
 }
 // Inn number, pegs, single window, lantern and a hook for the room key.
 place(house,417,109,32,49,280,45,56,77,0);
 for(int y=52;y<118;y++)for(int x=281;x<333;x++){
  int q=y*640+x;
  if((floorplan[q]&255)>200)floorplan[q]=mix(0x5c789b,0xa7d3dd,(y-52)*3);
 }
 oak(270,118,76,7);
 place(deco,288,0,32,32,181,58,44,46,0);
 place(tavern,416,448,32,32,384,56,44,44,0);
 oak(349,73,29,19);
 for(int i=0;i<3;i++)rect(355+i*7,77,2,10,0xe1ac56);
 // Cot, mended wool, a single small travelling chest and the marked hide.
 oval(151,199,58,45,0x140d16,109);
 place(deco,448,0,32,96,98,81,78,146,220);
 place(bed,4,20,56,40,102,99,70,39,220);
 place(bed,6,70,52,58,102,138,70,75,220);
 footprint(99,132,75,92);
 oval(130,277,39,11,0x0f0a13,123);
 place(deco,96,257,32,33,100,225,61,57,281);footprint(102,249,57,33);
 place(tavern,320,1168,96,64,104,314,96,64,0);
 // Traveller's wash stand with ewer and basin.
 oval(241,173,40,11,0x140f19,117);
 place(tables,103,180,82,46,197,126,85,50,175);
 place(small,67,35,25,25,205,113,33,30,175);
 place(deco,320,66,16,29,248,106,20,35,175);footprint(198,133,83,42);
 // Two papers on pine. The table is approached from the left.
 oval(506,240,62,15,0x140d16,135);
 place(tables,103,116,82,46,458,177,94,71,244);
 place(deco,288,64,32,33,469,173,30,31,244);
 place(tavern,32,352,32,32,500,162,41,41,244);
 place(small,138,0,16,28,525,157,19,35,244);
 footprint(462,194,86,49);
 oval(505,301,24,10,0x0f0a13,137);
 place(tables,0,63,32,32,486,264,39,40,300);footprint(489,280,33,23);
 // A packed satchel, boots against a borrowed stool, travelling provisions.
 oval(506,363,45,11,0x140d16,120);
 place(small,129,66,29,28,487,320,55,49,364);footprint(489,343,52,24);
 place(small,160,64,29,24,452,335,35,31,362);footprint(455,344,30,19);
 for(int y=0;y<448;y++)for(int x=0;x<640;x++){
  int q=y*640+x;U c=floorplan[q];
  float l=1.f/(1+sq((x-406)/88.f)+sq((y-79)/96.f));
  float t=1.f/(1+sq((x-476)/112.f)+sq((y-202)/114.f));
  float cold=1.f/(1+sq((x-307-(y-80)*.30)/76.f)+sq((y-82)/202.f));
  float a=.82f-.40f*sq((x-320)/294.f)-.34f*sq((y-180)/260.f);
  a=clamp(a,.20f,.90f);if(x<66||x>572||y<28||((x<258||x>382)&&y>403))a=.20f;
  if(x>279&&x<337&&y<=118)c=tint(c,.71,.82,.90);
  c=mix(c,tint(0xeeeeee,((c>>16)&255)/255.f,((c>>16)&255)/255.f,((c>>16)&255)/255.f),39);
  c=tint(c,a*(.63+.62*l+.83*t+.06*cold),a*(.68+.40*l+.59*t+.79*cold),a*(.91+.14*l+.15*t+1.96*cold));
  floorplan[q]=mix(0x0b0b19,c,241);
 }
 glow(406,86,91,0xff9c3d,78);glow(520,174,66,0xff913d,71);glow(308,77,89,0x77beff,37);
 dumpMap("zone4.raw",floorplan);dumpMap("solid4.raw",solidPlan);dumpMap("depth4.raw",depthPlan);
}
