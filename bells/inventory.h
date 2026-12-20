static void drink(){
 if(!g.potion)say("No cordial left");
 else if(g.hp==g.maxhp)say("Already at full health");
 else{g.potion--;g.hp=lo(g.hp+2,g.maxhp);sound(17,.27);say("Red cordial    Health restored");}
}
static void packInput(){
 if(key[ESC]||key[PACK]||key[TAB]){menu=choice=0;return;}
 cursor(4);
 if(!key[ACT])return;
 if(choice==3)drink();
 else{
  int bit=(int[]){4,2,8}[choice];
  if(!((g.gear|g.stowed)&bit)){sound(16,.15);return;}
  g.gear^=bit;g.stowed^=bit;sound(13,.26);
 }
 if(!duel&&!won)save(1);
}
static void inventory(){
 static const int item[]={2,1,3,0};
 static const char *name[]={"Oak shield","Tempered sword","Amber mantle","Red cordial"};
 static const char *desc[]={"Hold F against a light blow","Strike deeper in an opening","Run faster with Shift","Restore two health"};
 box(0,0,W,H,INK,171);ribbon(127,59,898,530,247);
 center(3,576,112,"Inventory",GOLD);rule(576,147,245);
 char buf[116];sprintf(buf,"Health    %d / %d             Gold    %d             Cordials    %d / 3",g.hp,g.maxhp,g.gold,g.potion);
 center(1,576,182,buf,CREAM);
 for(int i=0;i<4;i++){
  int y=248+69*i,bit=1<<item[i],equipped=g.gear&bit;
  int have=i==3?g.potion:((g.stowed|g.gear)&bit);
  box(173,y-31,806,62,i==choice?0x254744:0x101f2c,228);
  if(i==choice)diamond(190,y,5,GOLD);
  icon(item[i],232,y,48);
  text(1,276,y,name[i],have?MILK:SILVER);text(0,492,y,desc[i],SILVER);
  center(0,903,y,have?(i==3?"Use":equipped?"Equipped":"Stowed"):"Empty",equipped?MINT:GOLD);
 }
 int k=item[choice];
 center(1,576,535,k==0?(g.hp==g.maxhp?"Health is full":"E    Drink cordial"):(g.gear&(1<<k))?"E    Stow in pack":(g.stowed&(1<<k))?"E    Equip":"Find this item in town",GOLD);
 center(0,576,566,"Arrows    Choose          I or Esc    Close",SILVER);
}
