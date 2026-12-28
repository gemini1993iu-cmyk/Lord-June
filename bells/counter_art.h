// Copper rules, cloth panels and the same actor atlas as the shop floor.
static void ledgerBox(int x,int y,int w,int h,int active){
 U ink=active?0xe8c184:0x685849;
 box(x,y,w,h,ink,active?241:199);
 rect(x+2,y+2,w-4,h-4,active?0x563426:0x191924);
 if(active){glow(x+w/2,y+h/2,w/2,0xc97223,42);diamond(x,y+h/2,6,GOLD);}
}
static void ledgerTitle(const char *name){
 box(0,0,W,H,0x060910,141);
 ribbon(84,42,984,564,247);
 box(94,50,964,547,0x111720,231);
 for(int i=0;i<4;i++)diamond(i%2?1058:94,i<2?51:596,5,GOLD);
 glow(276,236,334,0x643844,74);
 text(12,135,81,name,CREAM);
 wallet(760,80,78,23);center(12,1031,80,"x",GOLD);
 rect(130,103,882,1,0x836446);
}
static void ledgerGrid(){
 int browse=sheet==STOCK,idx=browse?cursorLot:bagSlot;
 ledgerTitle(viewCargo()?"June's trade bag":places[14+storeId]);
 if(viewCargo())text(11,150,127,"ROAD GOODS    /    8 STRAPS",GOLD);
 else{
  center(11,233,127,"Shop stock",browse?GOLD:SILVER);center(11,423,127,"Trade bag",browse?SILVER:GOLD);
  rect(browse?170:365,141,120,2,GOLD);
 }
 for(int j=0;j<(browse?16:8);j++){
  int x=153+j%4*96,y=155+j/4*96;
  int id=browse?storeId*64+idx/16*16+j:(int)g.cargo[j]-1;
  ledgerBox(x,y,87,87,j==idx%16);
  if(id>=0)showArt(lots[id],x+43,y+42,68);
  else diamond(x+43,y+43,3,0x534744);
 }
 if(browse){
  for(int i=0;i<4;i++){
   int x=183+76*i;char b[8];sprintf(b,"%d",i+1);
   ledgerBox(x,547,66,33,idx/16==i);center(11,x+33,564,b,idx/16==i?GOLD:MILK);
  }
 }else{
  text(11,154,381,"PAID DELIVERIES",GOLD);
  if(g.parcel){
   showArt(lots[g.parcel-1],188,438,61);
   text(11,236,421,goods[g.parcel-1].name,CREAM);
   text(11,236,455,places[14+destination()],MINT);
   text(11,154,497,"Ask for work there to collect 1 silver.",SILVER);
  }else wrap(11,155,420,"Ask any shopkeeper for a parcel. Carry it across town for a day's pay.",361,30,SILVER,1);
  char b[52];sprintf(b,"Jobs signed    %d",g.deliveries);text(11,154,560,b,CREAM);
 }
 rect(565,127,1,445,0x765745);
 int id=browse?storeId*64+idx:(int)g.cargo[idx]-1;
 if(id<0){
  title(13,803,223,"Empty strap",GOLD);
  wrap(11,629,302,"Buy a sealed lot, carry it to the other town and sell at the matching counter. These lots travel separately from equipped gear.",352,31,CREAM,1);
  center(11,804,556,viewCargo()?"P    Return to gear":"Tab    Shop stock",SILVER);return;
 }
 int owner=id/64,value=goods[id].price;
 center(11,804,137,goods[id].kind,GOLD);
 title(len(13,goods[id].name)<393?13:12,804,183,goods[id].name,MILK);
 glow(804,287,120,0xad6b2a,93);showArt(lots[id],804,289+3*sin(now*2),142);
 char b[128];
 sprintf(b,"%s   /   %s",browse?"Price":"Paid",money(value));
 center(12,804,391,b,GOLD);
 sprintf(b,"%s pays %s",places[14+paired(owner)],money(value+freight(id)));
 center(11,804,426,b,MINT);
 int edible=owner%5==3||!strcmp(goods[id].kind,"Tinctures")||!strcmp(goods[id].kind,"Herbs");
 center(11,804,458,edible?"Use from your bag to restore 1 heart":"Sealed trade goods    /    For resale",SILVER);
 const char *action=browse?"Buy trade lot":viewCargo()?(edible?"Use now":"For resale"):owner==storeId?"Return for refund":paired(owner)==storeId?"Sell this lot":"Offer to merchant";
 ledgerBox(608,488,394,50,1);
 sprintf(b,"E    %s%s",confirmLot?"Confirm    /    ":"",action);
 center(11,805,513,b,CREAM);
 center(11,804,565,reply[0]?reply:viewCargo()?"P    Back to gear":"Arrows    Select      Tab    Switch      Esc    Back",reply[0]?MINT:SILVER);
}
static void drawCounter(){
 if(sheet==STOCK||sheet==TRADE_BAG||viewCargo()){ledgerGrid();return;}
 int job=sheet==JOB,inn=sheet==OUTSIDE,street=sheet==PRODUCE,k=dialog-64;
 int n=sheet==HELLO?5:2,y0=n==5?321:414;
 char b[128],request[176],label[128];
 const char *host=street?streetName[k]:keepers[storeId].name;
 const char *line=street?streetLine[k]:keepers[storeId].greeting;
 const char *first=keepers[storeId].service;
 ledgerTitle(street?places[g.zone]:places[storeId+14]);
 if(inn){
  line=dialog==930?"Four copper for the attic, June. Fresh water, a fire and both bolts on the door. Leave the Hart and I'll let the room again.":"Two copper for a bed behind a barred door. Stay as long as you like, but once you walk out I need the key back.";
  sprintf(label,"Pay %d copper and enter",rent());first=label;
 }else if(street){
  sprintf(label,"Buy for %d copper",portionCost(k));first=label;
 }else if(job){
  int id=consignment();
  if(!g.parcel){
   sprintf(request,"Take this to %s. They owe me a favour. Ask for your pay at the counter. A silver on delivery.",places[14+destination()]);
   first="Take the parcel";
  }else if(destination()==storeId){
   strcpy(request,"I know that seal. You kept your end of the bargain. A full day's wage for you, June.");first="Deliver and earn 1 silver";
  }else{
   sprintf(request,"That parcel is for %s. The seal must stay whole.",places[14+destination()]);
   first=id/64==storeId?"Return the parcel":"Understood";
  }
  line=request;
 }
 glow(276,300,165,0x99814c,75);
 if(job)showArt(lots[consignment()],268,283,140);
 else if(street)icon(item(PEAR+k).art,268,283,132);
 else{
  Img im=folk[storeId+27];
  oval(263,396,79,15,INK,185);
  sprite(im,93,86,344,344,64*((int)(now*1.1)%2),128,64,64,0,0);
 }
 center(job&&len(12,goods[consignment()].name)>292?11:12,270,438,job?goods[consignment()].name:host,GOLD);
 center(11,270,482,job?"Sealed parcel":street?"Market counter":storeId%5==3?"Innkeeper":"Guild member",SILVER);
 text(11,441,146,host,GOLD);
 wrap(12,441,197,line,551,34,MILK,1);
 if(reply[0])text(11,441,370,reply,MINT);
 const char *opts[]={first,"Browse trade goods","Sell or return goods",g.parcel?"Discuss the parcel":"Ask for paid work","Leave"};
 for(int j=0;j<n;j++){
  int y=y0+j*46;
  ledgerBox(433,y,567,41,j==choice);
  text(11,457,y+21,n==2&&j?"Decline":opts[j],j==choice?CREAM:SILVER);
  if(j==choice)text(11,967,y+21,"E",GOLD);
 }
 sprintf(b,"12 copper = 1 silver      /      20 silver = 1 gold           Esc    %s",job?"Back":"Leave");
 center(11,578,576,b,SILVER);
}
