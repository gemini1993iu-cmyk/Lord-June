#include "hunt_art.h"
// World draws at 2x then resolves into the same 768 x 384 camera as Aster.
static void deepActor(int i,int pass){
 if(!pass){
  for(int j=0;j<6;j++)if(j!=4){
   int x=X(deepSites[i][j][0]),y=Y(deepSites[i][j][1]);
   int done=(j==1?g.glyphs:j==2?g.bones:j==3?g.hoard:0)>>i&1;
   U c=j==0?0xb3c8ff:j==2?0xffb254:j==3?0xf2df9c:hue[i];
   int yy=y-(int[]){0,154,88,80,0,69}[j];
   if(j==5&&i==5)yy=y-310;
   glow(x,yy,92,c,done?14:38+9*sinf(now*3));
   if(!done&&j!=3){
    int v=yy-9*sinf(now*3);
    if(j==5||!j){
     int a=j?1:-1;
     for(int u=-1;u<=1;u+=2)line(x,v+8*a,x+13*u,v-6*a,c,4);
    }else sparkle(x,v,11,MILK);
   }
   if(j==3&&!done)sparkle(x,yy,5+4*sinf(now*2),MILK);
  }
 }
 patrolArt(i,pass);
 if(pass!=(pit.y>g.y))return;
 if(g.spoils){
  int x=X(pit.x),y=Y(pit.y);
  glow(x,y-40,100,GOLD,100);icon(item(spoilsAt(i)).art,x,y-48,73);
  for(int k=0;k<4;k++)icon(6,x-32+k*18,y-8-6*(k%2),23);
  sparkle(x+26,y-65+5*sin(now*4),9,MILK);return;
 }
 if(!g.beastHP)return;
 int x=X(pit.x),y=Y(pit.y),fly=i==0||i==5;
 int lift=fly?38+12*sinf(clockgame*6):0;

 oval(x,y,69,19,0x080512,120);glow(x,y-55,125,0xef5032,27);
 foot=pit.y;
 if(i>=4)hunter(i==4?7:6,x,y,i==4?310:376,clipFrame(0,0,0,1,0,0,clockgame),2.35,0);
 else beastArt(i,x,y-lift,212,clockgame,PI/2,0,0,0,0,0);
 foot=0;
}
static void deepGlow(int i){
 caveLight(i);
 int x=X(g.x),y=Y(g.y)-54;
 glow(x,y,270,0xffb757,33+4*sinf(now*4));
 if(parry>0||(down[PARRY]&&fitted(GUARDIAN)))glow(x,y,84,MINT,87);
 for(int j=0;j<112;j++){
  int u=fmodf(rng(j+924)*3840+19*sin(clockgame*.6+j),3840)-camx*2;
  int v=fmodf(rng(j+85)*3840+3840-fmodf(clockgame*(10+13*rng(j)),3840),3840)-camy*2;
  if(u<1||v<1||u>=rw||v>=rh)continue;
  sparkle(u,v,2+2*sinf(clockgame*1.8+j),hue[i]);
 }
 if(i==5){
  for(int j=0;j<6;j++){
   float a=(205+j*26)*PI/180;
   glow(X(600+172*cosf(a)),Y(231+172*sinf(a)),56,hue[j],51+24*sinf(clockgame*2-j));
  }
  glow(X(600),Y(216),204,0xff8134,30+19*sin(clockgame*2));
 }
}
static void deepFrame(int x,int y,int w,int h){
 box(x,y,w,h,0x08121c,240);
 for(int k=0;k<2;k++){
  rect(x,y+k*(h-1),w,1,0x966d47);
  for(int l=0;l<2;l++)diamond(x+l*w,y+k*h,4,GOLD);
 }
}
static void deepPaper(int i,int j,int x,int y,int w){
 sprite(deeps,x-w/2,y-w/3,w,2*w/3,(j-1)*480,320*i,480,320,0,0);
}
static void deepChart(int i){
 const Below *b=below+i;char buf[128];int mask=1<<i;
 deepFrame(49,42,1054,566);
 text(3,89,93,"Lorkarada",CREAM);text(2,425,93,places[34+i],hue[i]);
 Img a=masks[i+34];
 int ox=112,oy=145,w=412,h=w*a.h/a.w;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int u=x*a.w/w,v=y*a.h/h;U c=a.p[u+a.w*v]&255;
  dot(ox+x,oy+y,c==255?0x09111a:mix(0x172735,hue[i],56));
 }
 const U cols[]={0xb3c8ff,hue[i],GOLD,0xe9c6f5,0xff6c52,MILK};
 const char *rows[]={"Ascent","Wall script",b->find,b->secret,b->enemy,i==5?"Carved door":"Descent"};
 for(int j=0;j<6;j++){
  int found=((unsigned[]){0,g.glyphs,g.bones,g.hoard,g.slain,g.solved})[j]&mask;
  if(j!=3||found)diamond(ox+w*deepSites[i][j][0]/a.w,oy+h*deepSites[i][j][1]/a.h,6,cols[j]);
  int y=176+j*39;
  diamond(618,y,5,cols[j]);text(1,638,y,j==3&&!found?"Hidden cache":rows[j],found?MINT:MILK);
  if(j==4){sprintf(buf,"Lv %d   %s",levelAt(i),g.spoils?"Loot":g.beastHP?(found?"Returned":""):"Slain");text(0,902,y,buf,GOLD);}
  else if(found)text(0,925,y,"Recorded",SILVER);
 }
 for(int j=0;j<2;j++)if(g.coffers>>(i*2+j)&1)
  diamond(ox+w*stores[i][j][0]/a.w,oy+h*stores[i][j][1]/a.h,5,GOLD);
 int x=ox+w*g.x/a.w,y=oy+h*g.y/a.h;
 oval(x,y,10,10,INK,219);sparkle(x,y,9,MILK);
 sprintf(buf,"June    /    Level %d     %d XP",caveRank(),caveXP());
 text(2,612,427,buf,GOLD);
 sprintf(buf,"Words %d / 6      Caches %d / 6",bitCount6(g.solved),bitCount6(g.hoard));
 text(1,612,469,buf,SILVER);
 wrap(1,612,517,deepGoal(i),425,26,MILK,1);
 text(0,612,578,"J   Close chart         White star   June",GOLD);
}
static void deepHud(int i){
 char buf[180];const Below *b=below+i;
 if(menu==CHART){deepChart(i);return;}
 if(menu==RECORD){
  deepFrame(175,172,802,289);title(2,576,230,"A scrap of oilcloth",GOLD);
  wrap(2,237,282,records[pit.view],684,38,CREAM,1);
  center(0,576,407,"E    Fold the scrap",SILVER);return;
 }
 if(menu==CAVE_HELP){
  deepFrame(120,70,912,505);title(3,576,140,"The Descent",GOLD);
  center(0,576,190,"CHAPTER II      /      LORKARADA",MINT);
  wrap(1,191,245,"Brindle knows Mara's whistle. I heard it in the cave just now. Mara is a mile behind me, tending a calf with a broken leg.",770,31,CREAM,1);
  text(1,191,343,"J    Chart and clues       E    Inspect       I    Gear",GOLD);
  text(1,191,389,"Space    Strike     F    Parry     Shift    Dodge     Q    Drink",MILK);
  wrap(1,191,440,"B   Bow       C   Target       V   Focus       E   Bell       R   Withdraw",766,28,CREAM,1);
  center(0,576,538,"ENTER     Take the first step",MINT);return;
 }
 if(menu==EXAMINE){
  int j=pit.view;
  deepFrame(59,103,1034,436);
  text(0,103,151,"LORKARADA      /      FIELD NOTES",hue[i]);
  glow(321,318,219,hue[i],27);deepPaper(i,j,321,313,449);
  text(2,572,200,j==1?"Unknown script":j==2?b->find:b->secret,GOLD);
  wrap(1,572,253,j==1?b->etching:j==2?b->body:b->hidden,477,30,MILK,1);
  if(j==1&&(g.solved>>i&1))text(1,572,456,b->word,hue[i]);
  if(j==3)text(0,572,452,g.hoard==63?"All six recovered   /   Vitality restored":"Cache found   /   Gold and healing",MINT);
  text(0,572,496,"E    Close        J    Chart after closing",SILVER);return;
 }
 if(menu==DECIPHER){
  deepFrame(157,39,838,566);
  center(0,576,87,"THE CARVING     /     A READING",GOLD);
  deepPaper(i,1,576,185,349);
  if(pit.reply==2){
   title(3,576,314,b->word,hue[i]);
   wrap(1,249,380,b->reading,670,31,CREAM,1);
   center(1,576,551,i==5?"E    Face the door":"E    Descend to the next depth",GOLD);
  }else if(pit.reply){
   center(2,576,325,"The marks do not agree.",GOLD);
   wrap(1,236,388,b->etching,685,32,MILK,1);
   center(1,576,550,"E    Try again       Esc    Step back",MINT);
  }else{
   center(1,576,300,b->question,MILK);
   for(int j=0;j<3;j++){
    int y=342+j*49;
    box(267,y,618,44,j==choice?hue[i]:0x355066,j==choice?54:65);
    if(j==choice)diamond(301,y+22,6,GOLD);
    center(1,576,y+22,b->reply[j],j==choice?GOLD:CREAM);
   }
   center(0,576,550,"Arrows    Choose       Enter    Answer       Esc    Leave",SILVER);
  }
  return;
 }
 if(menu==LAST_DOOR){
  fog(0,175,INK,213,1);fog(316,332,0x03070c,255,0);
  title(3,576,74,"The Horn Gate",CREAM);
  center(0,576,28,"CHAPTER II     /     END",GOLD);
  deepFrame(101,430,950,173);
  wrap(1,147,466,g.hoard==63?
   "June holds his tongue, remembering the watchman's oath. Behind the stone, six bolts slide back. The seventh holds. In his own voice the prisoner asks, 'Who taught you to be silent?'":
   "The last stroke fits beneath the horns. June lays his palm on the carved door. From the far side comes a knock, then a whisper in his own voice. 'June, who is standing behind you?'",
   858,30,CREAM,1);
  center(0,576,572,"E    Remain at the sealed door      /      Progress saved",GOLD);return;
 }
 rect(0,0,W,70,0x0a121d);
 sprintf(buf,"%s    /    %s",b->roman,places[g.zone]);
 text(2,26,25,buf,hue[i]);text(0,27,54,deepGoal(i),MILK);
 sprintf(buf,"Lv %d    %d XP",caveRank(),caveXP());
 text(1,527,26,buf,GOLD);text(0,526,54,"J   Chart    I   Gear",SILVER);
 int j=deepNear(i);
 const char *action=j==0?(i?"Climb back":"Return to Mondu"):j==1?"Read the wall":j==2?b->find:j==3?b->secret:j==4?"Take guardian loot":i==5?"The Horn Gate":"Descend";
 int repeat=g.beastHP&&(g.slain>>i&1)&&landmark(i,4)<(i==3?124:146)&&clearShot(g.x,g.y,pit.x,pit.y);
 if(pit.cold>0&&notice<=0&&j<0&&!repeat){
  static const char *echo[]={
   "The bells stop. A single hoof keeps time.",
   "Something in the silk whistles for Brindle.",
   "Each time I stop, a man takes one more step.",
   "A root draws back from the light of my lamp.",
   "The cage is empty. The chain still strains.",
   "A voice at my ear says, 'Let me take thy watch.'"};
  int k=220*smooth(pit.cold/.58)*smooth((3.7-pit.cold)/.56);
  box(184,515,727,52,0x080718,k);
  center(1,547,541,echo[i],mix(0x120f19,0xf5e4ca,k));
 }
 int store=cacheNear(i);
 if(notice>0||j>=0||repeat||store>=0){
  if(notice>0)snprintf(buf,sizeof buf,"%s",toast);
  else if(store>=0)sprintf(buf,"E    %s",(g.coffers>>(2*i+store)&1)?"Read scrap":"Search coffer");
  else if(repeat&&j<0)sprintf(buf,"E    Challenge %s    /    Lv %d",b->enemy,levelAt(i));
  else sprintf(buf,"E     %s",action);
  int w=len(1,buf)+64;
  deepFrame(556-w/2,574,w,49);center(1,556,599,buf,GOLD);
 }
}
