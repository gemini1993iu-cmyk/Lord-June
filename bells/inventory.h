static int cordialStrength(){return 2+(g.favour[1]>=2)+sealed(4);}
static void drink(){
 if(!g.potion)say("No cordial left");
 else if(g.hp==g.maxhp)say("Already at full health");
 else{g.potion--;g.hp=lo(g.hp+cordialStrength(),g.maxhp);sound(17,.27);say("Red cordial    Health restored");}
}
static void body(int,int,int,int,int,int);
static int previewDir=2;
static int tabFilter,sel,topRow,replaceAsk,recipe[3],packHelp;
static const char *response;
static int forge(){return dialog==38||dialog==43;}
static int trading(){return forge()||dialog==41||dialog==46;}
static void resetPack(){
 previewDir=2;tabFilter=sel=topRow=replaceAsk=packHelp=0;
 memset(recipe,0,sizeof recipe);response=NULL;
}
static int groupOf(int id){
 return (int[]){1,3,2,3,3,4,5,6}[stock[id].slot];
}
static int getList(int *out){
 int count=0;
 if(trading()){
  const int *src=dialog==41?capital:village;
  for(int j=0;j<(dialog==41?countof(capital):countof(village));j++)
   if(!tabFilter||groupOf(src[j])==tabFilter)out[count++]=src[j];
 }else for(int i=1;i<countof(stock);i++)if(owns(i)&&(!tabFilter||groupOf(i)==tabFilter))out[count++]=i;
 return count;
}
static void scrollTo(int n){
 sel=clamp(sel,0,hi(0,n-1));topRow=clamp(topRow,hi(0,sel/3-3),lo(sel/3,hi(0,(n-1)/3-3)));
}
static void cycle(int f){tabFilter=f;sel=topRow=replaceAsk=0;response=NULL;}
static int design(){return recipe[0]+3*recipe[1]+9*recipe[2];}
static void returnFromPack(int journal);
static void openCargo(void);
static void openTrophies(void);
static void packInput(){
 if(menu==2&&!packHelp&&key[FOCUS]){openTrophies();return;}
 if(key[PLAY]&&menu==2&&!packHelp){openCargo();return;}
 if(key[ESC]||key[PACK]){
  if(packHelp){packHelp=0;return;}
  if(trading())closeTalk();else returnFromPack(0);
  return;
 }
 if(key[AIM]&&!packHelp)previewDir=(previewDir+1)%4;
 if(key[SKIP]&&!packHelp){packHelp=1;return;}
 if(packHelp){if(key[ACT]||key[SKIP])packHelp=0;return;}
 int dx=key[RIGHT]-key[LEFT],dy=key[DOWN]-key[UP];
 if(dx||dy||key[TAB]){replaceAsk=0;response=NULL;sound(18,.06);}
 if(forge()){
  sel=(sel+dy+key[TAB]+3)%3;
  recipe[sel]=(recipe[sel]+dx+3)%3;
  if(!key[ACT])return;
  int cost=customItem(design()).cost-(g.favour[3]>=2?3:0);
  if(owns(CUSTOM)&&design()==g.pattern){response="Already forged";return;}
  if(g.copper<cost){response="Too little coin";return;}
  if(owns(CUSTOM)&&!replaceAsk){replaceAsk=1;response="E again to reforge your weapon";return;}
  g.copper-=cost;g.pattern=design();g.owned|=1u<<CUSTOM;
  if(!readyItem(CUSTOM))equipItem(CUSTOM);
  sound(12,.56);sound(39,.32);closeTalk();say("Weapon forged and equipped");return;
 }
 if(key[TAB])cycle((tabFilter+1)%(trading()?5:7));
 for(int j=0;j<(trading()?5:7);j++)if(key[NOTE+j])cycle(j);
 int list[32],n=getList(list);
 if(!n)return;
 scrollTo(n);
 int prev=sel;
 if(dy)sel=clamp(sel+dy*3,dy<0&&sel<3?sel:0,dy>0&&sel/3==(n-1)/3?sel:n-1);
 else if(dx)sel=clamp(sel+dx,0,n-1);
 scrollTo(n);if(prev!=sel)response=NULL;
 int id=list[sel];Item a=item(id);
 if(!key[ACT]&&!key[HIT])return;
 if(trading()){
  if(!key[ACT])return;
  if(owns(id)){
   if(readyItem(id)){response="Already equipped";return;}
   equipItem(id);sound(13,.19);response="Equipped";save(1);return;
  }
  if(g.copper<a.cost){response="Too little coin";return;}
  g.copper-=a.cost;
  grantKit(id,1);sound(39,.22);response="Bought and equipped";
 }else if(key[HIT]){
  if(id<CUSTOM||id>=STAFF||(a.slot!=HAND&&a.slot!=BOW)||(g.runes&(1u<<id)))return;
  if(g.copper<6){response="A rune costs 6 copper";return;}
  g.copper-=6;g.runes|=1u<<id;response="Edge rune set";sound(39,.29);
 }else if(id>=APPLE){response="Press E beside an animal";return;
 }else if(id>=PEAR){
  if(g.hp==g.maxhp){response="Already at full health";return;}
  g.snacks[id-PEAR]--;g.hp=lo(g.maxhp,g.hp+a.power);
  sound(17,.18);say("Health restored");response=NULL;scrollTo(getList(list));
 }else if(id==CORDIAL){
  drink();response=g.potion?toast:NULL;scrollTo(getList(list));
 }else if(a.slot<6){
  if(id==STAFF&&readyItem(id)){response="Default weapon";return;}
  equipItem(id);sound(13,.22);response=readyItem(id)?"Equipped":a.slot==HAND?"Stowed   /   Staff ready":"Stowed";
 }else{returnFromPack(id==LOGBOOK);return;}
 if(!duel&&!won)save(1);
}
static void packClick(int x,int y){
 if(packHelp){packHelp=0;return;}
 if(x>=1083&&x<1130&&y>=18&&y<65){key[ESC]=1;return;}
 if(x>=1026&&x<1073&&y>=18&&y<65){packHelp=1;return;}
 if(menu==2&&x>=676&&x<842&&y<63){key[FOCUS]=1;return;}
 if(menu==2&&x>=852&&x<=978&&y<63){key[PLAY]=1;return;}
 if(x>=96&&x<=280&&y>=231&&y<=472){key[AIM]=1;return;}
 if(!trading())for(int slot=0;slot<6;slot++){
  if(abs(x-75-114*(slot%3))>44||abs(y-(slot<3?161:516))>46)continue;
  int id=fitted(slot);
  if(!id){cycle((int[]){1,3,2,3,3,4}[slot]);return;}
  cycle(0);int items[32],n=getList(items);
  for(int k=0;k<n;k++)if(items[k]==id){sel=k;scrollTo(n);key[ACT]=1;return;}
  return;
 }
 if(x>=788&&x<1113&&y>=541&&y<583){key[ACT]=1;return;}
 if(x>=788&&x<1113&&y>=456&&y<=488&&!trading()){key[HIT]=1;return;}
 if(forge()){
  if(x>=402&&x<738&&y>=132&&y<550&&abs((x-402)%112-56)<=47&&abs((y-132)%140-51)<=47){
   sel=(y-132)/140;recipe[sel]=(x-402)/112;response=NULL;replaceAsk=0;
  }
  return;
 }
 if(x>=404&&x<747&&y>=68&&y<117){
  int f=(x-404)/49;if(!trading()||f<5)cycle(f);return;
 }
 if(x>=405&&x<741&&y>=121&&y<569&&abs((x-405)%112-54)<=49&&abs((y-121)%112-54)<=49){
  int a[32],n=getList(a),idx=3*(topRow+(y-121)/112)+(x-405)/112;
  // A grid click selects. Only the explicit action below the details
  // can spend coin, even when the first tile is selected on opening.
  if(idx<n){sel=idx;response=NULL;}
 }
}
static void rim(int x,int y,int size,U color){
 for(int i=0;i<4;i++){
  int dx=i&1,dy=i>>1;
  rect(x+dx*(size-26),y+dy*(size-4),26,4,color);
  rect(x+dx*(size-4),y+dy*(size-26),4,26,color);
 }
}
static void tile(int x,int y,int s,int art,int focus,int rare,int equipped,const char *tag){
 int u=x-s/2,v=y-s/2;
 box(u+3,v+4,s,s,0x090811,190);
 rect(u,v,s,s,focus?0xfffbeb:rare?0x65bba2:art>=0?0x847872:0x423e43);
 rect(u+2,v+2,s-4,s-4,0x111014);
 box(u+5,v+5,s-10,s-10,rare?0x185448:0x514344,120);
 if(art>=0){
  for(int j=6;j<s-6;j++)box(u+5,v+j,s-10,1,rare?0x039c82:0x998886,((s-j)*55)/s);
  icon(art,x,y-(tag?5:0),s*69/100);
 }else{
  line(x-15,y-15,x+15,y+15,0x3b3539,1);line(x-15,y+15,x+15,y-15,0x3b3539,1);
 }
 if(focus)rim(u-5,v-5,s+10,0xfffdec);
 if(equipped){diamond(u+s-12,v+13,8,MINT);diamond(u+s-12,v+13,3,0x205550);}
 if(tag){int l=len(11,tag);box(u+s-l-13,v+s-23,l+10,20,0x120f17,213);text(11,u+s-l-8,v+s-14,tag,MILK);}
}
// Preview from a copy of the entire loadout, including the old gift bits.
// No purchase, journal mutation or save is performed in the renderer.
static void heroPreview(int tryId,int smith){
 Save actual=g;
 if(tryId){
  if(smith)g.pattern=design();
  if(!owns(tryId))grantKit(tryId,1);
  else if(!readyItem(tryId))equipItem(tryId);
 }
 U buf[168*146];U *dest=targetPixels;
 int px=21,py=188+2*sin(now*2);
 for(int j=0;j<146;j++)for(int i=0;i<168;i++)buf[j*168+i]=dest[(py+2*j)*W+px+i*2];
 rw=168;rh=146;targetPixels=buf;
 body(0,84,128,previewDir,(int)(now*1.3)%2,0);
 g=actual;rw=W;rh=H;targetPixels=dest;
 for(int i=0;i<168*146;i++)buf[i]|=0xff000000u;
 sprite((Img){168,146,buf},px,py,336,292,0,0,168,146,0,0);
}
static void meter(int x,int y,const char *label,int value,int max){
 text(11,x,y,label,SILVER);
 rect(x,y+20,92,3,0x645962);rect(x,y+19,92*value/max,5,MILK);
 rect(x+92*value/max-2,y+16,4,11,GOLD);
}
static void inventory(){
 int list[32],n=getList(list),smith=forge(),store=trading();
 if(!smith)scrollTo(n);
 int id=smith?CUSTOM:n?list[sel]:0;
 Item a=smith?customItem(design()):item(id);if(smith&&g.favour[3]>=2)a.cost-=3;
 char t[96],u[96];
 for(int y=0;y<H;y+=18)for(int x=0;x<W;x+=18){
  U c=mix(0x14151e,0x522b25,195*sq(1-y/(float)H));
  rect(x,y,18,18,mix(c,pix[y*W+x],8+12*rng(x+y*W)));
 }
 glow(734,0,590,0xb8431c,78);glow(190,376,210,0x996543,58);
 glow(998,512,246,0x723486,48);
 wallet(39,40,62,24);
 icon(5,240,40,26);sprintf(t,"%d / %d",g.hp,g.maxhp);text(11,261,40,t,MILK);
 if(store){center(11,891,40,((const char*[]){"Torr   /   Name your steel.","Bryn   /   Try the balance.","Cedric   /   Iron or steel?","Corin   /   Mind that edge."})[(dialog>=43)*2+!smith],GOLD);}
 if(menu==2){ribbon(695,22,142,36,199);center(11,766,40,"V   Trophies",GOLD);ribbon(851,22,128,36,199);center(11,915,40,"P   Trade bag",GOLD);}
 title(12,575,37,store?places[g.zone]:"June's inventory",CREAM);
 for(int j=0;j<2;j++){rim(1032+j*57,24,34,j?SILVER:GOLD);center(12,1049+j*57,40,j?"x":"?",MILK);}
 int canTry=id&&a.slot<6&&(smith||!readyItem(id));
 int preview=canTry&&(down[DASH]||smith);
 heroPreview(preview?id:0,smith);
 center(11,189,88,preview?"Preview    /    C   Turn":canTry?"C   Turn     Shift   Try on":"C   Turn June",preview?MINT:SILVER);
 const char *slot[]={"Hand","Armour","Bow","Shield","Mantle","Charm"};
 for(int i=0;i<6;i++){
  int v=fitted(i),x=75+114*(i%3),y=i<3?161:516;
  tile(x,y,78,v?item(v).art:-1,0,v&&g.runes&(1u<<v),0,NULL);
  center(11,x,y+54,slot[i],SILVER);
 }
 for(int j=0;j<2;j++){
  int x=52+j*276;
  diamond(x,340,41,0x736863);diamond(x,340,38,0x16141b);
  center(11,x,329,j?"Power":"Guard",SILVER);
  sprintf(t,"%d",j?attackPower(fitted(HAND)):item(fitted(COAT)).power+item(fitted(GUARDIAN)).power);center(12,x,350,t,MILK);
 }
 if(smith){
  const char **options[]={forms,ores,marks};int art[]={59,35,46,53,49,54,48,50,51};
  for(int j=0;j<3;j++){
   int y=183+140*j;
   text(11,405,y-68,((char*[]){"I    Choose a pattern","II    Select a metal","III    Bind a rune"})[j],j==sel?GOLD:SILVER);
   for(int i=0;i<3;i++)tile(458+i*112,y,95,art[j*3+i],sel==j&&recipe[j]==i,recipe[j]==i,0,options[j][i]);
  }
  center(11,570,561,owns(CUSTOM)?"Reforge your commission":"One weapon, made to order",GOLD);
 }else{
  int tabs[]={70,59,34,65,48,0,71};
  for(int j=0;j<(store?5:7);j++){
   int x=428+j*49;
   if(j==tabFilter){box(x-20,62,41,43,0x241719,195);rect(x-18,105,36,3,GOLD);}
   icon(tabs[j],x,83,30);
  }
  for(int j=0;j<12;j++){
   int k=j+3*topRow,v=k<n?list[k]:0;
   if(v){
    if(store)strcpy(t,owns(v)?"Owned":money(item(v).cost));
    else if(v>=PEAR||v==CORDIAL)sprintf(t,"x%d",v==CORDIAL?g.potion:v>=APPLE?g.feed[v-APPLE]:g.snacks[v-PEAR]);
    else if(stock[v].slot==HAND||stock[v].slot==BOW)sprintf(t,"%d",attackPower(v));
    else t[0]=0;
   }else t[0]=0;
   tile(459+112*(j%3),175+112*(j/3),99,v?item(v).art:-1,k==sel&&n,v&&(v==CUSTOM||(g.runes&(1u<<v))),readyItem(v),*t?t:NULL);
  }
  int rows=hi(4,(n+2)/3);
  rect(751,125,5,436,0x474145);rect(750,125+436*topRow/rows,7,436*4/rows,0xb0a197);
  center(11,568,582,((char*[]){"All items","Melee","Ranged","Equipment","Charms","Supplies","Keepsakes"})[tabFilter],GOLD);
 }
 if(id){
  int atk=a.slot==HAND||a.slot==BOW,enchanted=!!(g.runes&(1u<<id));
  U grade=id==CUSTOM?MINT:a.cost>=12?0xa1cafa:CREAM;
  text(11,790,105,((char*[]){"MELEE","ARMOUR","RANGED","SHIELD","CLOTHING","CHARM","SUPPLY","KEEPSAKE"})[a.slot],grade);
  const char *quality=id==CUSTOM?"FORGED":a.cost>=12?"RARE":"COMMON";
  rect(1008,91,106,25,grade);center(11,1061,103,quality,0x221a20);
  text(len(13,a.name)>334?12:13,790,148,a.name,0x040407);text(len(13,a.name)>334?12:13,788,145,a.name,0xfff9e9);
  glow(1032,236,123,id==CUSTOM?0x288f77:0xc06738,79);
  icon(a.art,1033,238+4*sin(now*2),128);
  int power=smith?a.power+enchanted+(fitted(CHARM)==RUBY):powerOf(id);
  if(atk)sprintf(t,"%d damage",(int)lo(power,6));
  else if(a.slot==STORY)sprintf(t,"Quest item");
  else if(id>=APPLE)sprintf(t,"%d of 9",g.feed[id-APPLE]);
  else if(a.slot==PROVISION)sprintf(t,"%d of 3",id==CORDIAL?g.potion:g.snacks[id-PEAR]);
  else sprintf(t,"%s",readyItem(id)?"On June":owns(id)?"In pack":"In stock");
  diamond(799,216,8,grade);text(12,820,216,t,MILK);
  if(store)strcpy(u,money(a.cost));
  else if(atk)sprintf(u,id==CUSTOM?"%s rune":readyItem(id)?"On June":"In pack",marks[g.pattern/9]);
  else if(id>=APPLE)sprintf(u,"Animal feed");
  else if(id>=PEAR)sprintf(u,"+%d health",a.power);
  else if(id==CORDIAL)sprintf(u,"June   +%d HP",cordialStrength());
  else sprintf(u,"%s",id==LOGBOOK?"E to read":"June");
  text(11,820,254,u,GOLD);
  if(!store&&(atk||a.slot==GUARDIAN)){
   int k=school(id),r=gradeOf(k);
   sprintf(u,"%s %d   %d/%d XP",schoolName[k],r,g.practice[k],nextGrade(k));text(11,790,287,u,MINT);
  }
  wrap(11,790,322,id==CORDIAL&&cordialStrength()>2?(sealed(4)?g.favour[1]>=2?"Linnet and the Night Watch each restore one extra point.":"The Night Watch gives June one extra point of healing.":"Linnet blessed this cordial. June recovers one extra point."):a.story,324,22,CREAM,1);
  if(atk){
   meter(790,409,"Power",(int)lo(power,6),7);meter(902,409,"Speed",a.speed,6);meter(1014,409,"Reach",a.reach,6);
   int old=fitted(a.slot);
   if(old&&(smith||id!=old)){
    Item base=item(old);int stats[]={attackPower(old),base.speed,base.reach};
    for(int j=0;j<3;j++)rect(790+j*112+92*stats[j]/(j?6:7)-1,421,3,16,MINT);
   }
   int can=id>=CUSTOM&&id<STAFF;
   if(!store&&can&&!enchanted)center(11,949,471,"Space   Set edge rune   /   6 copper",0xe2c2ff);
   else center(11,949,471,smith?marks[recipe[2]]:enchanted?"Edge rune   +1":"Enchantments",0xe2c2ff);
   for(int j=0;j<3;j++){
    int x=892+j*57;diamond(x,506,24,0x917695);diamond(x,506,21,0x17131e);
    if(j==0&&id==CUSTOM)icon((int[]){48,50,51}[smith?recipe[2]:g.pattern/9],x,506,32);
    if(j==1&&enchanted)icon(66,x,506,32);
    if(j==2&&a.slot==HAND&&fitted(CHARM)==RUBY)icon(48,x,506,32);
   }
  }
  const char *action=smith?"E    Commission":store?(readyItem(id)?"Equipped":owns(id)?"E    Equip":"E    Buy and equip"):id>=APPLE?"Use by an animal":id>=PEAR?"E    Eat":id==CORDIAL?"E    Drink":id==LOGBOOK?"E    Open journal":a.slot==STORY?"E    Return":id==STAFF&&readyItem(id)?"Ready":readyItem(id)?"E    Stow":"E    Equip";
  rect(788,541,325,42,0xaf9072);rect(791,544,319,36,0x261e25);
  center(response?11:12,950,562,response?response:action,response?MINT:CREAM);
 }else center(12,946,280,"No items here",SILVER);
 rect(0,604,W,44,0x121218);
 center(11,576,625,smith?"Up / Down    Step          Left / Right    Design          E    Commission          Esc    Leave":store?"Arrows    Select          Tab    Filter          E    Buy and equip          Esc    Leave":"Arrows    Select          Tab    Filter          E    Confirm          P    Trade bag          Esc    Close",SILVER);
 if(packHelp){
  box(0,0,W,H,0x0c0b12,198);rect(240,184,672,280,0x94806b);rect(244,188,664,272,0x221c24);
  center(13,576,236,smith?"The smith's craft":"Outfit June",GOLD);
  wrap(12,288,288,smith?"Choose one tile in each row. The smith binds a single weapon to your name. Reforging replaces it and keeps its edge rune.":"E equips or stows an item. Click a worn piece to stow it. Hold Shift to preview. C turns June. V shows monster trophies. P opens trade goods.",585,30,CREAM,1);
  center(11,576,426,"E    Return",GOLD);
 }
}
