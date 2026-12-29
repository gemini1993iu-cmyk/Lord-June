#include "hunt_art.h"
// World draws at 2x then resolves into the same 768 x 384 camera as Aster.
// Sample only the existing wooden leaves and the engraved bull. The stone
// surround and the actors stay fixed. Only the lower hinges can move.
static void gateLight(){
 int cx=X(600);
 if(cx < -276||cx>=rw+276||Y(333)<0||Y(33)>=rh)return;
 sprite(morada,cx-276,Y(67),552,516,0,0,morada.w,morada.h,0,0);
 box(cx-2,Y(113),4,420,0x090610,203);
 float open=(menu==GATE_ANSWER||mode==ENDING)?(g.finished==2?smooth(parting/.92f):0):
  (g.finished==2&&menu!=LAST_DOOR&&menu!=GATE_VOW);
 int gap=roundf(92*open);
 if(!gap)return;
 for(int y=hi(0,Y(134));y<Y(325);y++){
  if(y<0||y>=rh)continue;
  for(int side=-1;side<=1;side+=2){
   for(int k=191;k>=0;k--){
    int x=cx+side*k,from=cx+side*(k-gap)*192/(192-gap);
    if((unsigned)x>=rw||(unsigned)from>=rw)continue;
    U c=k<gap?0x070511:targetPixels[y*rw+from];
    if(k<gap){
     float rim=powf(k/(float)gap,6);
     c=rgb(8+rim*164,4+rim*57,13+rim*18);
    }
    targetPixels[y*rw+x]=c;
   }
  }
 }
 glow(cx,Y(305),gap*2,0xeb4f24,96*open);
 if(open>.63f)figure(0,cx,Y(284+33*open),0,open<1?2+(int)(now*9)%8:0,0);
}
static void deepActor(int i,int pass){
 if(!pass&&i==5)gateLight();
 if(!pass){
  for(int j=0;j<6;j++)if(j!=4){
   int x=X(deepSites[i][j][0]),y=Y(deepSites[i][j][1]);
   int done=(j==1?g.glyphs:j==2?g.bones:j==3?g.hoard:0)>>i&1;
   U c=j==0?0xb3c8ff:j==2?0xffb254:j==3?0xf2df9c:hue[i];
   int yy=y-(int[]){0,154,88,80,0,69}[j];
   if(j==5&&i==5)continue;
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
   int lit=(g.solved>>j)&1;
   glow(X(600+172*cosf(a)),Y(231+172*sinf(a)),lit?79:41,hue[j],lit?103+24*sinf(clockgame*2-j):18);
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
#include "projection.h"
static int chartX(int i,float x,float y){return roundf(projection[i][0]+(x-y)*projection[i][2]);}
static int chartY(int i,float x,float y){
 float z=0;for(int j=0;j<3;j++)z+=43*clamp((y-(int[]){720,1020,1320}[j])/60,0,1);
 return roundf(projection[i][1]+(x+y)*projection[i][2]*.5+z);
}
static void mapJewel(int x,int y,U c,int radius){
 diamond(x,y,radius+2,0x2c1a17);diamond(x,y,radius+1,0xe7d3a3);diamond(x,y,radius,c);
 diamond(x-1,y-2,1,MILK);
}
static void bestiary(int floor){
 int k=habitat[floor][pit.specimen];
 Denizen d=kin[k];
 defocus();box(0,0,W,H,0x030812,211);
 ribbon(56,51,1040,544,228);
 glow(326,327,305,d.light,45);
 text(21,98,97,"LORKARADA    /    FIELD JOURNAL",GOLD);
 text(20,599,99,places[34+floor],SILVER);
 int alive=0,total=0;
 for(int j=0;j<patrolCount(floor);j++)if(scouts[j].kind==k){total++;alive+=!!scouts[j].hp;}
 if(k==CINDER)plate(tracks[k][(int[]){0,1,2,3,4,3,2,1}[(int)(now*5)%8]],329,314,344);
 else plate(shades[k],323,313,385);
 for(int j=0;j<19;j++){
  float t=fmodf(now*.16+rng(41*j),1);
  glow(137+366*rng(8*j+51)+12*sinf(7*t),497-t*334,7,d.light,129*sinf(t*PI));
 }
 text(3,596,169,d.name,MILK);
 char b[96];sprintf(b,"%s    /    %d of %d remain",d.ranged?"Ranged":"Close quarters",alive,total);
 text(20,599,216,b,d.light);rect(599,246,425,1,0x886341);
 wrap(23,599,286,d.note,417,32,CREAM,1);
 for(int j=0;j<4;j++){
  int x=641+j*107,id=habitat[floor][j];
  if(j==pit.specimen){glow(x,473,70,d.light,67);rect(x-36,521,72,2,d.light);}
  plate(tracks[id][0],x,474,82);
 }
 center(0,576,557,"Left / Right    Turn page          C    Return to chart          J    Close",GOLD);
}
static void deepChart(int i){
 const Below *b=below+i;char buf[128];int mask=1<<i;
 sprite(charts[i],0,0,822,H,0,0,822,H,0,0);
 fog(0,110,0x111217,196,1);fog(546,102,0x111217,209,0);
 rect(820,0,332,H,0x151921);
 for(int x=0;x<50;x++)box(770+x,0,1,H,0x151921,x*4);
 rect(822,0,1,H,0xbca678);rect(827,0,1,H,0x706149);
 text(21,32,29,"THE DEPTHS OF LORKARADA",GOLD);
 sprintf(buf,"%s    /    %s",b->roman,places[34+i]);text(19,31,61,buf,MILK);
 title(19,987,59,"Field journal",MILK);
 rect(856,87,266,1,0xb49266);diamond(989,87,5,GOLD);
 const U cols[]={0x509bc4,0x168c80,0xde801c,0x974aab,0xb02b24,0x534c3d};
 const char *rows[]={"Ascent","Wall script",b->find,b->secret,b->enemy,i==5?"Carved door":"Descent"};
 for(int j=0;j<6;j++){
  int found=((unsigned[]){0,g.glyphs,g.bones,g.hoard,g.slain,g.solved})[j]&mask;
  if(j==3&&!found)continue;
  int x=deepSites[i][j][0],y=deepSites[i][j][1];
  mapJewel(chartX(i,x,y),chartY(i,x,y)+5,cols[j],6);
  y=116+(j-(j>3&&!(g.hoard&mask)))*35;
  mapJewel(862,y,cols[j],6);text(20,885,y,rows[j],found?MINT:MILK);
  if(j==4){sprintf(buf,"Lv %d",levelAt(i));text(20,1071,y,buf,GOLD);}
  else if(found)sparkle(1106,y,5,MINT);
 }
 for(int j=0;j<2;j++)if(g.coffers>>(i*2+j)&1){
  int x=stores[i][j][0],y=stores[i][j][1];mapJewel(chartX(i,x,y),chartY(i,x,y),0xe98821,4);
 }
 for(int j=0;j<patrolCount(i);j++){
  Scout p=scouts[j];if(!p.hp||dist(p.x,p.y,g.x,g.y)>325||!clearShot(g.x,g.y,p.x,p.y))continue;
  mapJewel(chartX(i,p.x,p.y),chartY(i,p.x,p.y),0xc94324,4);
 }
 int x=chartX(i,g.x,g.y),y=chartY(i,g.x,g.y);
 glow(x,y,29,0x50eedf,170);diamond(x,y,12,INK);diamond(x,y,10,0x00cabc);sparkle(x,y,8,0xffffff);
 rect(855,311,266,1,0x8d784e);
 sprintf(buf,"June    /    Lv %d     %d XP",caveRank(),caveXP());text(23,856,338,buf,GOLD);
 sprintf(buf,"Words %d / 6",bitCount6(g.solved));text(20,856,366,buf,SILVER);
 for(int k=0;k<4;k++){
  int y=398+k*32,r=gradeOf(k);sprintf(buf,"%s  %d",schoolName[k],r);text(20,856,y,buf,MILK);
  rect(945,y-2,65,5,0x3c3c43);rect(945,y-2,65*g.practice[k]/nextGrade(k),5,r==3?GOLD:MINT);
  sprintf(buf,"%d / %d XP",g.practice[k],nextGrade(k));text(20,1025,y,buf,r==3?GOLD:SILVER);
 }
 rect(855,516,266,1,0x8d784e);
 wrap(20,856,542,deepGoal(i),261,23,MILK,1);
 mapJewel(145,610,0xc94324,6);
 sprintf(buf,"Nearby patrols     /     %d of %d slain",clearedCount(i),patrolCount(i));
 text(20,162,610,buf,MILK);
 mapJewel(46,610,0x00cabc,8);text(20,67,610,"June",MILK);
 center(20,653,610,"C     Cave bestiary",GOLD);
 text(20,856,611,"J     Close chart",GOLD);
}
static void deepHud(int i){
 char buf[180];const Below *b=below+i;
 if(menu==CHART){deepChart(i);return;}
 if(menu==BESTIARY){bestiary(i);return;}
 if(menu==RECORD){
  box(0,0,W,H,0x070919,180);
  sprite(vellum,192,72,768,484,0,0,vellum.w,vellum.h,0,0);
  center(10,576,185,"A scrap of oilcloth",0x682316);
  wrap(9,335,284,records[pit.view],498,37,0x351c11,1);
  if(!pit.view)plate(findings[BRASS_KEY],316,425,204);
  if(pit.view==5)plate(findings[GOLD_PILE],350,429,152);
  if(pit.view==6)plate(findings[FLOWER],359,425,242);
  if(pit.view==9)firelight(299,417,207);
  center(0,576,591,"E    Continue       Esc    Fold the scrap",SILVER);return;
 }
 if(menu==CAVE_HELP){
  deepFrame(120,70,912,505);title(3,576,140,"The Descent",GOLD);
  center(0,576,190,"CHAPTER II      /      LORKARADA",MINT);
  wrap(1,191,245,"Brindle knows Mara's whistle. I heard it in the cave just now. Mara is a mile behind me, tending a calf with a broken leg.",770,31,CREAM,1);
  text(1,191,343,"J    Chart and clues       E    Inspect       I    Gear",GOLD);
  text(1,191,389,"Space    Strike     F    Parry     Shift    Dodge     Q    Drink",MILK);
  wrap(1,191,440,"B   Bow       C   Target       V   Focus       E   Soul       R   Withdraw",766,28,CREAM,1);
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
  if(j==3)text(0,572,452,g.hoard==63?"Vitality restored":"Cache found   /   Copper and healing",MINT);
  text(0,572,496,"E    Continue       Esc    Close",SILVER);return;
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
 if(menu==GATE_VOW){
  conversation(0,"June",choice?
   "It's June. Your boy. If there's anything of you left behind that door, let me see you once.":
   g.moth?"You learned the pause. You heard me say it through the door. You never heard what he whispered after.":
   "I know that cough. I heard it through the wall every winter. God help me, I nearly answered.",NULL,0,NULL);
  return;
 }
 if(menu==LAST_DOOR||menu==GATE_ANSWER){
  if(menu==GATE_ANSWER){gateAnswer();return;}
  fog(0,128,INK,164,1);fog(310,338,0x03060e,252,0);
  center(0,576,35,"VI      /      MORADA",GOLD);
  wrap(1,175,428,g.hoard==63?
   "Six bolts draw back. The seventh is in your hand. The oath forbids you to give your name. Then comes your father's cough. 'Pip? Is that you?'":
   "Behind the oak, a man coughs twice and struggles for air. 'It's dark in here, lad. Tell me your name so I know it's you.'",812,31,MILK,1);
  for(int j=0;j<2;j++){
   int y=514+43*j;
   if(choice==j){box(181,y,790,42,0xa06d32,78);diamond(210,y+21,6,GOLD);}
   center(1,576,y+21,j?"Tell him your name and lift the bolt.":"Keep silent and bar the door.",choice==j?GOLD:CREAM);
  }
  center(0,576,624,"Arrows    Choose       E    Speak       Esc    Step away",SILVER);return;
 }
 rect(0,0,W,70,0x0a121d);
 sprintf(buf,"%s    /    %s",b->roman,places[g.zone]);
 text(2,26,25,buf,hue[i]);text(0,27,54,deepGoal(i),MILK);
 if(skillFlash>0)sprintf(buf,"%s   Rank %d",schoolName[raisedSchool],gradeOf(raisedSchool));
 else sprintf(buf,"Lv %d    %d XP",caveRank(),caveXP());
 text(1,527,26,buf,GOLD);text(0,526,54,"J   Chart    I   Gear",SILVER);
 int j=deepNear(i);
 const char *action=j==0?(i?"Climb back":"Return to Mondu"):j==1?"Read the wall":j==2?b->find:j==3?b->secret:j==4?"Take guardian loot":i==5?(g.finished?"Revisit the last watch":"Gate of Morada"):"Descend";
 int repeat=g.beastHP&&(g.slain>>i&1)&&landmark(i,4)<(i==3?124:146)&&clearShot(g.x,g.y,pit.x,pit.y);
 if(pit.cold>0&&notice<=0&&j<0&&!repeat){
  static const char *echo[]={
   "The spirits fall silent. A hoof scrapes stone.",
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
  int pos=i==5&&j==5?90:574;
  int mid=pos==90?90+w/2:556;
  deepFrame(mid-w/2,pos,w,49);center(1,mid,pos+25,buf,GOLD);
 }
}
