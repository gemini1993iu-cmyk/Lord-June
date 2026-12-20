static void instruments(){
 char money[32];sprintf(money,"%d",g.gold);
 bubbleRound(820,13,310,54,14,0x0d1522,227);
 for(int i=0;i<3;i++){
  int x=840+i*41;
  Img h=icons[5];sprite(h,x,26,34,29,0,0,h.w,h.h,0,0x51414a);
  int w=clamp((3*g.hp-i*g.maxhp)*34/g.maxhp,0,34);
  if(w)sprite(h,x,26,w,29,0,0,hi(1,w*h.w/34),h.h,0,0);
 }
 Img c=icons[6];int w=4+28*fabsf(cosf(now*2.7));
 sprite(c,996-w/2,24,w,32,0,0,c.w,c.h,cosf(now*2.7)<0,0);
 text(1,1024,40,money,GOLD);
 if(g.potion){icon(0,1082,40,28);text(0,1102,40,((char*[]){"","1","2","3"})[g.potion],CREAM);}
 int x=1087,y=574;
 oval(x,y,53,53,0x160e19,227);oval(x,y,50,50,GOLD,235);oval(x,y,47,47,0x172531,256);
 for(int i=0;i<4;i++){
  int dx=(int[]){0,-1,0,1}[i],dy=(int[]){-1,0,1,0}[i];
  center(0,x+34*dx,y+34*dy,((char*[]){"N","W","S","E"})[i],i==g.face?GOLD:CREAM);
  line(x,y,x+21*dx,y+21*dy,i==g.face?0xff7660:0xa29273,i==g.face?5:2);
 }
 diamond(x,y,5,GOLD);
 if(received>0&&!menu&&!dialog){glow(576,160,78,GOLD,112);icon(gift,576,157+5*sin(now*5),64);}
}
static int reading(){
 const char *head=NULL,*body=NULL;
 int sign=dialog==SIGN||dialog==ROAD,book=dialog==31||dialog==30;
 if(dialog>=37&&dialog<=46){
  int n=(dialog-37)%5;
  box(0,0,W,H,INK,144);ribbon(256,143,640,352,250);
  title(3,576,189,obj[dialog].label,GOLD);icon(ware[n],576,262,83);
  title(1,576,334,offer[n],CREAM);
  char b[50];sprintf(b,"Buy for %d gold",cost[n]);
  for(int i=0;i<2;i++)title(1,576,395+i*36,i?"Leave":b,i==choice?GOLD:SILVER);
  diamond(460,395+choice*36,6,GOLD);return 1;
 }
 switch(dialog){
 case SIGN:head="Order of Chief Kirodu";body="Cave of Lorkarada   /   North beyond the fields\nNo herd shall graze upon the hill.";break;
 case ROAD:head="Mondu    East";body="LOST    A brown calf, called Clover.\nBring word to Mara at the cattle shed.";break;
 case 35:head="Bellfounder stamp";body="Bell of Mondu    Recast twice";break;
 case 27:head="A knight's rule";body="A knight may sleep at noon if he calls it a vigil.\n                                  Lord June";break;
 case 29:head="In remembrance";body="To the man who held the ford.\nA silver coin rests behind the brass.";break;
 case 30:head="Prayer at the ford";body="D     F sharp     A     E\nUp   Left   Right   Down";break;
 case 31:head="Kitchen accounts";body="Seven loaves for the hall.\nOne for the nameless traveller.";break;
 case 33:head="Royal decree   I";body="By mine own hand, let no man put turnips in a pie.\n                             The King";break;
 case 47:head="The royal clock";body="At the sixth bell the east gate opens.\nAt dusk the watch changes hands.";break;
 case 48:head="The spring register";body="Mondu paid no cattle tithe this week.\nThe collector found the pens locked from within.";break;
 case 49:head="The smith's order";body="One axle pin for Edrin. No charge.\nKeep a sample of the red clay on the wheel.";break;
 case 50:head="Water of Aster";body="Travellers may draw freely from this spring.";break;
 case 51:head="The hayrick";body="Straw for twelve head. Eleven portions untouched.";break;
 default:return 0;}
 box(0,0,W,H,INK,155);
 U ink=sign?CREAM:0x442818;
 rect(216,155,720,320,0x351c15);
 for(int i=0;i<300;i++)rect(226,165+i,700,1,mix(sign?0x603520:0xefd59e,0x422312,11*rng(i)+32*sq((i-150)/150.f)));
 if(sign){for(int i=0;i<3;i++)rect(226,239+84*i,700,3,0x392316);for(int i=0;i<4;i++)diamond(247+i%2*658,185+i/2*258,6,GOLD);}
 if(book){rect(573,165,6,300,0xac875e);for(int i=0;i<8;i++)box(240,224+i*29,670,1,INK,42);center(2,400,209,head,ink);wrap(1,265,267,body,269,34,ink,1);center(2,747,209,"Marginalia",ink);wrap(1,604,267,dialog==31?"Each eighth loaf is his. Keep the old custom.":"Let the last note linger until the glass sings.",283,33,ink,1);}
 else{center(3,576,211,head,ink);wrap(1,270,281,body,621,58,ink,1);if(!sign)oval(850,415,23,23,0x933422,245);}
 if(dialog==29)title(1,576,518,choice?"Leave it       > Turn the coin":"> Leave it       Turn the coin",GOLD);
 else title(1,576,518,"E    Close",CREAM);
 return 1;
}
