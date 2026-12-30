// Print the actual close-up, front and profile used by each speaking role.
// Pipe the 1920 x 4840 BGRA stream through ImageMagick as in BUILD630.md.
#include "../main.c"
enum {CW=480,CH=220,COLS=4,ROWS=22};
static U sheetPixels[CH*ROWS][CW*COLS];
static int cell;
static void finishCard(){
 rect(0,0,CW,2,0x544535);rect(0,0,2,CH,0x544535);
 for(int y=0;y<CH;y++)
  memcpy(&sheetPixels[CH*(cell/COLS)+y][CW*(cell%COLS)],pix+y*W,CW*sizeof(U));
 cell++;
}
static void card(int slot,const char *who,const char *role){
 int id=likeness[slot];
 rect(0,0,W,H,0x11141a);
 glow(113,86,225,0xac6342,164);glow(347,126,126,0x415c64,158);
 float scale=id>=75?portraitScale(id,560)*.39f:lo(1.12f,337.f/faces[id].w);
 perform(id,109,83,scale,anchor[id].left,1,(Pose){0});
 for(int x=150;x<310;x++)box(x,0,1,CH,0x11141a,smooth((x-150)/113.f)*255);
 fog(133,89,0x0c0d13,255,0);
 subtitle(23,243,41,who,0xffe2a7);
 subtitle(len(20,role)>215?0:20,243,71,role,0xbad2d2);
 for(int k=0;k<2;k++){
  int x=282+k*107;
  oval(x,199,40,7,0x05050a,130);
  sprite(folk[slot],x-64,77,128,128,0,(k?1:2)*64,64,64,0,0);
 }
 finishCard();
}
static void label(const char *a,const char *b){
 rect(0,0,W,H,0x0e171d);glow(242,111,218,0x24453e,155);
 diamond(240,53,6,GOLD);center(2,240,103,a,GOLD);center(23,240,145,b,MILK);
 finishCard();
}
int main(void){
 init();
 label("The Soul Tithe","The people of Melior   /   6.3.0");
 each(i,obj)if(human(i))card(obj[i].who,i>=CHAMBERLAIN?obj[i].label:names[i],places[obj[i].z]);
 label("The traders","Aster and Mondu");
 each(i,keepers)card(FIRST_SHOP+i,keepers[i].name,places[14+i]);
 each(i,stands)card(FIRST_VENDOR+i,stands[i].name,places[obj[stands[i].id].z]);
 label("The witnesses","From the hall to the ford");
 each(i,ward)card(FIRST_WALKER+i,ward[i].name,ward[i].trade);
 if(cell!=ROWS*COLS)return 1;
 return fwrite(sheetPixels,sizeof sheetPixels,1,stdout)!=1;
}
