// A quote never transfers money. Only an explicit action on a priced offer can.
enum {HELLO, SERVICE, STOCK, TRADE_BAG, JOB, OUTSIDE, PRODUCE, PACK_BAG};
static int sheet,storeId,cursorLot,bagSlot,confirmLot;
static char reply[128];
static const struct {const char *name,*greeting,*service;} keepers[]={
 {"Maelin","Hold the glass to the light. See that red thread? Winter rose. A clear vial is just ditch water.","Fill a cordial"},
 {"Torr","Show me your sword hand. See where the grip rubs? I'll cut the tang to fit. Choose the metal and the mark.","Commission a weapon"},
 {"Ysra","The wind comes off the river like a knife. Try the amber mantle. I stitched down inside the lining.","Try the amber mantle"},
 {"Ansel","Your room is paid for, June. If a man asks for you, I'll tell him you've gone. Can you stomach a hot meal?","Order supper"},
 {"Bryn","The levy took the long spears. I've kept a few good blades back for folk who have to walk home alone.","Buy and equip arms"},
 {"Sorrel","The well has tasted of iron since the cattle went. I boil spring water for every draught. You can watch me.","Fill a cordial"},
 {"Cedric","I still find black grit in the iron from the hill. I'll strike a fresh billet for you. What shall I make?","Commission a weapon"},
 {"Iona","My sister dyes with onion skins. That shade of amber will outlast the rain. Mind the clasp.","Try the amber mantle"},
 {"Nell","The drovers stopped coming a week ago. Plenty of stew left. If you hear hooves after dark, leave the shutters closed.","Order supper"},
 {"Corin","A broad shield catches on the rock down there. I carry a buckler myself. Take your time with the weight.","Buy and equip arms"}
};
static const char *streetName[]={"Fenn","Bess","Merel"};
static const char *streetLine[]={"The storm shook half the orchard down. Pick a firm pear. It'll keep till the gate.","I cut the rind off for the watch. Shall I wrap a wedge in linen for you?","We used to press these for wine. With the road so quiet, I'll sell you a bunch."};
static void greet(int id){
 sheet=id>=930&&id<=931?OUTSIDE:id>=64&&id<=66?PRODUCE:HELLO;
 storeId=sheet==OUTSIDE?(id==930?3:8):id>=37&&id<=46?id-37:0;
 cursorLot=bagSlot=confirmLot=0;reply[0]=0;
}
static int atCounter(){
 return (dialog>=37&&dialog<=46&&sheet!=SERVICE)||dialog==930||dialog==931||(dialog>=64&&dialog<=66);
}
static int viewCargo(){return menu==2&&sheet==PACK_BAG;}
static int vacancy(){each(j,g.cargo)if(!g.cargo[j])return j;return -1;}
static int portionCost(int k){return k==1&&g.favour[2]>=2?1:item(PEAR+k).cost;}
static int rent(){return dialog==930?HART_FEE+2*(choice==1):MARE_FEE+(choice==1);}
static int paired(int i){return (i+5)%10;}
static int consignment(){return g.parcel?g.parcel-1:storeId*64+(g.deliveries*17+storeId*5+12)%64;}
static int destination(){
 // Every town has a paying circuit that never requires buying lodging.
 static const int next[]={2,4,1,0,0,7,9,6,5,5};
 return g.drop?g.drop-1:next[storeId];
}
static int freight(int id){return 3+goods[id].price/10;}
static void turnTo(int next){
 sheet=next;reply[0]=0;confirmLot=choice=0;sound(15,.16);
}
static void openCargo(){bagSlot=0;turnTo(PACK_BAG);}
static void tradeFeedback(const char *s){strcpy(reply,s);confirmLot=0;sound(18,.09);}
static void acceptEntry(){
 if(sheet!=OUTSIDE||choice<0||choice>=2||!((dialog==930&&storeId==3&&g.zone==10)||(dialog==931&&storeId==8&&g.zone==2))){closeTalk();return;}
 if(g.copper<rent()){tradeFeedback("Short of coin. Ask a nearby shop for a delivery.");return;}
 int i=gateNear();if(i<0||doors[i].to!=14+storeId){closeTalk();return;}
 Passage a=doors[i];g.roomKey=dialog==930?(choice?25:4):(choice?27:26);g.copper-=rent();sound(39,.24);dialog=choice=0;greet(0);
 zone(a.to,a.u,a.v,a.dir);sound(56,.27);say(g.roomKey==4?"Attic key    /    Left door":g.roomKey==25?"Rose key    /    Right door":g.roomKey==26?"Loft key    /    Left door":"Pilgrim key    /    Right door");
}
static void streetBuy(){
 int k=dialog-64,price=portionCost(k);
 if(g.snacks[k]>=3){tradeFeedback("No room for more. Eat from your pack first.");return;}
 if(g.copper<price){tradeFeedback("You need more coin.");return;}
 g.copper-=price;g.snacks[k]++;sound(39,.23);
 say(k==0?"Pear packed    I to eat":k==1?"Cheese packed    I to eat":"Grapes packed    I to eat");closeTalk();
}
static void delivery(){
 int dest=destination(),id=consignment();
 if(!g.parcel){
  g.parcel=id+1;g.drop=dest+1;
  sprintf(toast,"Deliver to %s   /   I then P for details",places[14+dest]);notice=4;
 }else if(dest==storeId){
  if(g.copper>9999-DAY_PAY){tradeFeedback("Make space in your purse first.");return;}
  g.copper+=DAY_PAY;if(g.deliveries<255)g.deliveries++;g.parcel=g.drop=0;
  sound(39,.32);say("Delivery signed    /    One silver earned");
 }else if(id/64==storeId){
  g.parcel=g.drop=0;say("Parcel returned to its owner");
 }else {turnTo(HELLO);return;}
 closeTalk();
}
static int inTrial(void);
// A fitting irreversibly breaks a sealed lot. Name the exact playable
// result before the second press. Other goods remain available for trade.
static int refit(int id){
 if(id<0||id>=countof(goods))return 0;
 const char *kind=goods[id].kind;
 char name[96];snprintf(name,sizeof name,"%s",goods[id].name);
 for(char *p=name;*p;p++)if(*p>='A'&&*p<='Z')*p+='a'-'A';
 if(!strcmp(kind,"Shields"))return strstr(name,"buckler")?BUCKLER:strstr(name,"wood")?OAK:KITE;
 if(!strcmp(kind,"Ranged"))return strstr(name,"long")?LONGBOW:SHORTBOW;
 if(!strcmp(kind,"Cloaks"))return MANTLE;
 if(!strcmp(kind,"Outfits"))return strstr(name,"plate")||strstr(name,"armour")?PLATE:strstr(name,"mail")?MAIL:HIDE;
 if(!strcmp(kind,"Jewels")||!strcmp(kind,"Rings"))return strstr(name,"green")?JADE:strstr(name,"blue")?STAR:RUBY;
 if(strcmp(kind,"Forged")&&strcmp(kind,"Arms"))return 0;
 if(strstr(name,"axe"))return AXE;
 if(strstr(name,"glaive")||strstr(name,"halberd")||strstr(name,"spear"))return GLAIVE;
 if(strstr(name,"greatsword"))return GREAT;
 if(strstr(name,"sword")||strstr(name,"falchion")||strstr(name,"cutlass"))return SCIMITAR;
 if(strstr(name,"dagger")||strstr(name,"rapier"))return ESTOC;
 return 0;
}
static void transactLot(){
 int bag=sheet!=STOCK,id=bag?(int)g.cargo[bagSlot]-1:storeId*64+cursorLot;
 if(id<0)return;
 int value=goods[id].price,origin=id/64;
 if(!bag){
  if(vacancy()<0){tradeFeedback("All eight straps are full.");return;}
  if(g.copper<value){tradeFeedback("Too little coin.");return;}
  if(!confirmLot){confirmLot=1;reply[0]=0;return;}
  g.copper-=value;g.cargo[vacancy()]=id+1;
  tradeFeedback("Packed for the road.");
 }else{
  int eat=(origin%5==3||!strcmp(goods[id].kind,"Tinctures")||!strcmp(goods[id].kind,"Herbs"));
  if(viewCargo()){
   if(duel||won||inTrial()){tradeFeedback("Wait until the road is safe.");return;}
   int arm=refit(id);
   if(arm){
    if(owns(arm)){tradeFeedback("Already owned. Lot kept sealed.");return;}
    if(!confirmLot){confirmLot=1;reply[0]=0;return;}
    grantKit(arm,1);g.cargo[bagSlot]=0;tradeFeedback("Refitted and equipped.");
    save(1);sound(39,.21);return;
   }
   if(!eat){tradeFeedback("Offer this lot at the other town's counter.");return;}
   if(g.hp>=g.maxhp){tradeFeedback("Already at full health.");return;}
   if(!confirmLot){confirmLot=1;reply[0]=0;return;}
   g.hp++;tradeFeedback("One heart restored.");sound(17,.2);
  }else{
   if(storeId!=origin&&storeId!=paired(origin)){tradeFeedback("This house does not buy that stock.");return;}
   if(storeId!=origin)value+=freight(id);
   if(g.copper>9999-value){tradeFeedback("Make space in your purse first.");return;}
   if(!confirmLot){confirmLot=1;reply[0]=0;return;}
   g.copper+=value;tradeFeedback(storeId==origin?"Order refunded.":"Sale settled.");
  }
  g.cargo[bagSlot]=0;
 }
 save(1);sound(39,.25);
}
static void counterKeys(){
 if(key[ESC]||key[PACK]||(viewCargo()&&key[PLAY])){
  if(confirmLot){confirmLot=0;return;}
  if(viewCargo()){turnTo(HELLO);return;}
  if(sheet==STOCK||sheet==TRADE_BAG||sheet==JOB)turnTo(HELLO);else closeTalk();
  return;
 }
 if(sheet==STOCK||sheet==TRADE_BAG||viewCargo()){
  int stockPage=sheet==STOCK;
  if(key[TAB]&&!viewCargo()){turnTo(stockPage?TRADE_BAG:STOCK);return;}
  int *idx=stockPage?&cursorLot:&bagSlot,limit=stockPage?64:8;
  int step=key[RIGHT]-key[LEFT]+4*(key[DOWN]-key[UP]);
  if(stockPage)for(int j=0;j<4;j++)if(key[NOTE+j])step=16*j-(*idx/16)*16;
  if(step){*idx=(*idx+limit+step)%limit;confirmLot=0;reply[0]=0;sound(18,.06);return;}
  if(key[ACT])transactLot();
  return;
 }
 cursor(sheet==HELLO?5:sheet==OUTSIDE?3:2);
 if(!key[ACT])return;
 if(sheet==HELLO){
  if(choice==4)closeTalk();
  else turnTo(((int[]){SERVICE,STOCK,TRADE_BAG,JOB})[choice]);
 }else if(sheet==OUTSIDE)acceptEntry();
 else if(choice){if(sheet==JOB)turnTo(HELLO);else closeTalk();}
 else if(sheet==PRODUCE)streetBuy();
 else delivery();
}
static void counterPoint(int x,int y){
 if(x>=1010&&x<1082&&y>=44&&y<114){key[ESC]=1;return;}
 if(sheet==STOCK||sheet==TRADE_BAG||viewCargo()){
  int rows=sheet==STOCK?4:2;
  if(!viewCargo()&&y>=103&&y<142&&x>=136&&x<536){
   if((x<336)!=(sheet==STOCK))key[TAB]=1;
  }else if(sheet==STOCK&&y>=540&&y<=587&&x>=182&&x<486)key[NOTE+(x-182)/76]=1;
  else if(x>=153&&x<537&&y>=155&&y<155+rows*96){
   int j=(x-153)/96+4*((y-155)/96);
   if(sheet==STOCK)cursorLot=cursorLot/16*16+j;else bagSlot=j;
   confirmLot=0;reply[0]=0;
  }else if(x>=606&&x<=1006&&y>=484&&y<=544)key[ACT]=1;
 }
}
