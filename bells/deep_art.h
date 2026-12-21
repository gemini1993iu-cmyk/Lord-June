// World draws at 2x then resolves into the same 768 x 384 camera as Aster.
static void deepActor(int i,int pass){
 if(!pass){
  if(pit.wind>0||pit.debris>0)for(int p=0;p<dangerSpots(i);p++){
   float a,b;dangerPoint(p,&a,&b);
   int x=X(a),y=Y(b),r=2*dangerRadius(i,p);
   float t=pit.wind>0?1-pit.wind/below[i].tell:1;
   oval(x,y,r,r,0xf83528,37+62*t);
   for(int j=0;j<74;j++){
    float a=j*.0849;
    diamond(x+r*cosf(a),y+r*sinf(a),3,j<74*t?0xffdb92:0xff5e48);
   }
  }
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
  if(shooting&&blade>.2&&g.beastHP&&pit.fighting){
   float t=clamp((.39-blade)/.19,0,1);
   icon(55,X(g.x+t*(pit.x-g.x)),Y(g.y+t*(pit.y-g.y))-44-14*sin(t*PI),38);
  }
 }
 if(!g.beastHP||pass!=(pit.y>g.y))return;
 int x=X(pit.x),y=Y(pit.y),fly=i==0||i==5;
 int f=(int)(clockgame*(i==0?11:6))%6;
 if(i==5)f=(int[]){0,1,2,3,4,3,2,1}[(int)(clockgame*8)%8];
 if(i==0)f=(int[]){0,1,2,1}[(int)(clockgame*10)%4];
 int lift=fly?38+12*sinf(clockgame*6):0;
 int u=x,v=y;
 if(pit.debris>0&&i!=3){
  float jump=.37*sin(PI*pit.debris/.29);
  u+=jump*(X(pit.aimX)-x);v+=jump*(Y(pit.aimY)-y);
 }
 oval(x,y,69,19,0x080512,120);glow(x,y-55,125,0xef5032,pit.wind>0?125:22);
 if(i==2&&pit.wind>.25){
  for(int j=0;j<19;j++)diamond(x+55*sinf(j*2.3),y-4-16*fabsf(sinf(j*3+clockgame*6)),4,0x94745d);
  return;
 }
 if(i==3&&pit.wind>0){
  float t=1-pit.wind/below[i].tell;
  line(x,y-61,x+(X(pit.aimX)-x)*t,y-61+(Y(pit.aimY)-y+61)*t,0xb3d349,5);
 }
 foot=pit.y;
 sprite(fiends,u-128,v-lift-246,256,256,f*128,i*128,128,128,0,pit.shock>.08?0xffe2b1:0);
 foot=0;
 if(pit.fighting){
  int top=v-lift-(int[]){103,142,179,210,192,194}[i];
  top=hi(34,top);
  rect(x-59,top,118,13,INK);rect(x-56,top+3,112*g.beastHP/below[i].hp,7,pit.open>0?MINT:0xf77853);
 }
}
static void deepGlow(int i){
 int x=X(g.x),y=Y(g.y)-54;
 glow(x,y,270,0xffb757,33+4*sinf(now*4));
 if(parry>0||(down[PARRY]&&fitted(GUARDIAN)))glow(x,y,84,MINT,87);
 for(int j=0;j<112;j++){
  int u=fmodf(rng(j+924)*2400+19*sin(clockgame*.6+j),2400)-camx*2;
  int v=fmodf(rng(j+85)*2304+2304-fmodf(clockgame*(10+13*rng(j)),2304),2304)-camy*2;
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
 int ox=83,oy=145,w=476,h=w*a.h/a.w;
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
  if(found)text(0,925,y,j==4?"Slain":"Recorded",SILVER);
 }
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
 if(menu==CAVE_HELP){
  deepFrame(120,70,912,505);title(3,576,140,"The Descent",GOLD);
  center(0,576,190,"CHAPTER II      /      LORKARADA",MINT);
  wrap(1,191,245,"Brindle knows Mara's whistle. I heard it in the cave just now. Mara is a mile behind me, tending a calf with a broken leg.",770,31,CREAM,1);
  text(1,191,343,"J    Chart and clues       E    Inspect       I    Gear",GOLD);
  text(1,191,389,"Space    Strike     F    Parry     Shift    Dodge     Q    Drink",MILK);
  wrap(1,191,440,"Step clear of the red circle or parry as its rim fills. Press B to fire an equipped bow. The beasts here are flesh and bone.",766,28,CREAM,1);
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
  center(0,576,87,"THE FIRST MARK     /     A READING",GOLD);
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
 const char *action=j==0?(i?"Climb back":"Return to Mondu"):j==1?"Read the wall":j==2?b->find:j==3?b->secret:i==5?"The Horn Gate":"Descend";
 if(notice>0||j>=0||pit.fighting){
  if(notice>0)snprintf(buf,sizeof buf,"%s",toast);
  else if(pit.snare>0)sprintf(buf,"Snared!    Shift and move to break free.");
  else if(pit.fighting)sprintf(buf,"%s    /    %s",b->enemy,pit.wind>0?"Dodge or parry":pit.open>0?"Strike!":"Space    Strike     F    Parry");
  else sprintf(buf,"E     %s",action);
  int w=len(1,buf)+64;
  deepFrame(556-w/2,574,w,49);center(1,556,599,buf,GOLD);
 }
}
