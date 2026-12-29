static void riverLight(void){
 // Broken reflections and flotsam flow below the deck.
 for(int j=0;j<255;j++){
  int y=(int)fmodf(rng(j)*512+clockgame*(17+9*rng(j*13)),512);
  int x=523+358*rng(43*j)+8*sin(clockgame+2*j);
  if(y>=227&&y<=386)continue;
  box(X(x),Y(y),6+24*rng(j*7),2,0x89bfb6,62+35*sinf(now*1.9+j));
 }
 for(int i=0;i<7;i++)for(int j=0;j<2;j++){
  int x=X(470+78*i),y=Y(j?335:210);
  // The hawser sags between each pair of posts. Near posts occlude
  // boots through the same depth plane as the walkable deck.
  if(i!=6)for(int u=0;u<156;u+=2){
   int h=y+16+14*sinf(PI*u/156);
   box(x+u,h,2,6,0x130f14,221);
   box(x+u,h+1,2,2,u%8?0x826452:0x503731,222);
  }
  oval(x,y+5,14,6,0x1f1514,255);oval(x,y+3,12,4,0x7e6351,255);
  for(int b=0;b<3;b++)box(x-14,y+12+5*b,28,3,0x9a794d,187);
  if(i!=0&&i!=6)continue;
  glow(x,y,77,0xf4a247,74+11*sin(now*5+i));oval(x,y,4,8,0xffcd72,225);
 }
 for(int k=0;k<2;k++)glow(X(178+126*k),Y(190),88,0xeaa552,66);
 for(int j=0;j<26;j++){
  float t=fmodf(now*.14+j*.382f,1);
  int x=X(470+475*rng(j)+16*sinf(j+t*5)),y=Y((j%2?476:214)-95*t);
  glow(x,y,24,0x68edca,88*sinf(t*PI));oval(x,y,2,3,0x90ffdb,197*sinf(t*PI));
 }
}
static void guildLight(void){
 glow(X(320),Y(111),154,0xffbd66,78);
 sprite(folk[45],X(310)-64,Y(184)-121,128,128,64*((int)(now*1.1)%2),128,64,64,0,0);
 sprite(maps[HALL],X(219),Y(175),405,86,219,175,202,43,0,0);
 icon(71,X(277),Y(181),45);icon(54,X(359),Y(181),32);
 glow(X(333),Y(194),110,0xffad42,67);
}
static void huntHud(void){
 char s[125];sprintf(s,"June   Lv %d    /    %d XP",caveRank(),caveXP());
 if(skillFlash>0)sprintf(s,"%s   Rank %d",schoolName[raisedSchool],gradeOf(raisedSchool));
 text(0,455,66,s,MINT);
 if(g.zone==REACH&&hudX(241)>130&&hudX(241)<1020&&gateNear()<0)
  mark(hudX(241),hi(116,hudY(95)),"Merchants' Guild");
 if(headtime>0&&gateNear()<0&&notice<=0&&g.zone==REACH)mark(576,581,"Space   Strike      F   Guard      B   Bow      C   Aim");
}
static void drawGuild(void){
 box(0,0,W,H,0x050712,152);
 ribbon(84,55,984,538,247);
 glow(820,311,301,lot[guildRow].colour,18);
 int bag=menu==TROPHY_BAG;
 title(2,576,100,bag?"Monster trophies":"Merchants' Guild",GOLD);
 wallet(138,99,62,21);text(0,973,100,"Esc   x",SILVER);
 center(0,576,144,bag?"The Drowned Reach    /    West bank":"Maud    /    Weigher of the drowned",MINT);
 rect(132,165,881,1,0x866750);
 char s[132];
 each(i,lot){
  int y=225+60*i;
  box(130,y-26,497,53,i==guildRow?0x604131:0x11161f,208);
  if(guildRow==i)rect(130,y-26,3,53,GOLD);
  diamond(156,y,8,lot[i].colour);diamond(156,y,4,INK);
  text(0,177,y,lot[i].grade,lot[i].colour);text(0,309,y,lot[i].name,MILK);
  sprintf(s,"x %u",g.trophies[i]);text(0,605-len(0,s),y,s,GOLD);
 }
 int i=guildRow;
 center(2,839,223,lot[i].name,lot[i].colour);
 sprintf(s,"%s each",money(lot[i].price));center(0,839,265,s,GOLD);
 wrap(0,667,310,lot[i].story,339,26,MILK,1);
 if(bag){
  wrap(0,144,525,"Sell to Maud at the Merchants' Guild, between the King's Way and Mondu.",464,25,MILK,1);
  center(0,839,456,"Up / Down    Inspect",SILVER);
  center(0,839,522,"V    Return to gear",GOLD);return;
 }
 center(0,839,408,"Left / Right     or     Space for all",SILVER);
 ribbon(679,432,320,48,227);
 sprintf(s,"-          %u of %u          +",g.trophies[i]?guildUnits:0,g.trophies[i]);center(0,839,456,s,MILK);
 sprintf(s,"E    %s   %s",confirmTrophy?"Confirm":"Sell for",money(guildUnits*lot[i].price));
 if(!g.trophies[i])strcpy(s,"None to sell");
 ribbon(679,502,320,50,244);center(0,839,527,s,confirmTrophy?MINT:GOLD);
 wrap(0,139,523,guildWord[0]?guildWord:"Up / Down    Choose a trophy",487,26,MILK,1);
}
