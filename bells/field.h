static void instruments(){
 bubbleRound(728,13,402,54,14,0x0d1522,227);
 icon(5,754,40,27);char life[28];sprintf(life,"%d / %d",g.hp,g.maxhp);text(11,776,40,life,MILK);
 wallet(858,40,72,24);
 icon(0,1082,40,28);text(0,1102,40,((char*[]){"0","1","2","3"})[g.potion],CREAM);
 // A fixed lubber mark frames a heading-up dial, with upright letters on the rim.
 // Keep the compass clear of June near a room's south-east corner.
 int x=hudX(g.x)>946&&hudY(g.y)>469?87:1065,y=560,r=72;
 float cs=cosf(bearing),sn=sinf(bearing);
 oval(x+3,y+6,76,76,0x090e18,157);
 for(int v=-r;v<=r;v++)for(int u=-r;u<=r;u++){
  int a=80+roundf((cs*u+sn*v)*80/r),b=80+roundf((cs*v-sn*u)*80/r);
  if((unsigned)a>=160||(unsigned)b>=160)continue;
  U c=mariner.p[b*160+a];if(c>>24>100)dot(x+u,y+v,c);
 }
 for(int i=0;i<4;i++){
  int u=x+roundf(43*sinf(bearing-i*PI/2)),v=y-roundf(43*cosf(bearing-i*PI/2));
  center(0,u,v,((char*[]){"N","W","S","E"})[i],i?MILK:0xffac84);
 }
 for(int i=0;i<15;i++)rect(x-10+i*2/3,y-79+i,21-2*(i*2/3),1,i<3?GOLD:0xffebae);
 if(received>0&&!menu&&!dialog){bubbleRound(807,76,322,75,12,0x0d1522,224);icon(gift,854,111+4*sin(now*5),54);text(1,901,114,((char*[]){"Red cordial","Sword","Oak shield","Amber mantle","Supper"})[gift],GOLD);}
}
static void showArt(Img a,int x,int y,int n){
 int w=a.w*n/hi(a.w,a.h),h=a.h*n/hi(a.w,a.h);
 sprite(a,x-w/2+5,y-h/2+7,w,h,0,0,a.w,a.h,0,0x100f18);
 sprite(a,x-w/2,y-h/2,w,h,0,0,a.w,a.h,0,0);
}
static void replies(Speech s){
 if(!s.a){title(1,576,585,"E    Continue",CREAM);return;}
 const char *opts[]={s.a,s.b,s.c};
 for(int j=0;j<3&&opts[j];j++){
  answerArea(307,492+43*j,538,41);
  if(j==choice)ribbon(307,492+43*j,538,41,240);
  title(1,576,512+43*j,opts[j],choice==j?GOLD:MILK);
 }
}
static int reading(){
 int n=dialog;
 const char *head=0,*body=0,*margin=0;
 int ex=-1,item=-1;
 if(n>=37&&n<=46){
  int k=(n-37)%5;
  char b[50];sprintf(b,"Buy for %d copper",retailPrice(k));
  const char *opts[]={b,"Leave"};
  const char *line=n==42?"Rose cordial. Drink it when you are hurt.":n==45?"A hot roast will put the strength back in you.":n==40?"Fresh bread and curds. A full meal will set you right.":offer[k];
  conversation(merchantFace(),keepers[storeId].name,line,opts,2,reply[0]?reply:NULL);
  wallet(46,51,78,24);return 1;
 }
 if(n==62||n==63){
  ex=16;head=places[g.zone];body=n==62?"A sprig of wild rose lies between the sheets. For a few hours, no whispers.":"Someone has scratched a name into the bedpost, then cut it away. Sleep comes late.";
 }else if(n>=52&&n<=61){
  ex=13+(n-52)%5;
  head=places[g.zone];
  body=((const char*[]){
   "A blue flame burns under the copper. The steam smells of winter mint.",
   "A line of horseshoe nails cools in the ash. One is bent into a ring.",
   "The dyer keeps a strand of each colour, knotted in the order of the seasons.",
   "The surgeon binds my wounds and sends me back to the gallery. These beds are for the wounded watch.",
   "Crown marks on the blades. Every last one is bound for the east gate.",
   "A bitter brew of willow bark. Enough here for a dozen sleepless herders.",
   "Red clay clings to the horn of the anvil. The same clay lies on the forest road.",
   "Coarse wool, spun twice. A shepherd has sewn a dead lamb's fleece into the hem.",
   "An empty bed. The last guest left his boots and went barefoot into the fields.",
   "The rack bears twelve hooks. The village has only two men at arms."
  })[n-52];
 }else switch(n){
 case SIGN:head="By order of Kirodu";body="Cave of Lorkarada, north beyond the fields.\nNo herd shall graze upon the hill.";break;
 case ROAD:head="East to Mondu";body="Lost, a brown calf called Clover.\nBring word to Mara at the cattle shed.";break;
 case 27:head="A warning";body="If I come back wet, keep the door barred. Ask me what Father called me.\n\n          June";break;
 case 33:head="Royal decree";body="Seal the ford at dusk. Record the missing. Bury no body without a name.\n\n          The King";break;
 case 49:head="The smith's order";body="One axle pin for Edrin. No charge.\nKeep a sample of the red clay on the wheel.";break;
 case 30:head="At the Ford";body="D     F sharp     A     E";margin="Press P in the chapel to play the organ. Try 1, 3, 5, 2.";break;
 case 31:head="Burial roll";body="Seven crossed alive. The eighth held the ford until the water took him.";margin="His silver token lies between two lamps in Aster market. Lower it into the well at Mondu.";break;
 case 48:head="Spring tally";body="Mondu paid no cattle tithe this week. The collector found the pens locked from within.";margin="Send no man alone. The dogs refuse the road after dusk.";break;
 case 47:head="The Brass Hart";body="June, hired tracker\nThree days at one silver a day.\nAttic and oil, four copper paid.\nBalance, two silver and eight copper.";break;
 case 895:head="The attic bed";ex=16;body="A straw tick, a blanket and one measure of lamp oil. The man below coughs in his sleep. Something in the rafters coughs back.";break;
 case 28:head="The charter leaf";ex=1;break;
 case 29:case 829:head="The ferryman's coin";item=6;break;
 case 32:head="A broken blade";item=22;break;
 case 34:head="The silver token";item=6;break;
 case 35:head="The dealer's scales";ex=2;break;
 case 36:head="The eighth stroke";ex=10;break;
 case 50:head="Water of Aster";ex=5;body="Iven of the Ford stands to the west. Dame Nerys stands to the east. In their honour, all may drink here for free.";break;
 case 51:head="The hayrick";ex=7;body="Straw for twelve head. Eleven portions untouched.";break;
 case SHRINE:case 301:case 302:ex=5;head="Omnia's spring";break;
 case CART:ex=4;head="The abandoned wagon";break;
 case 303:item=6;head="Clover's key";break;
 case WELL:case 840:case 841:ex=6;head="The well at Mondu";break;
 case TRACE:head="The cattle shed";ex=7;break;
 default:return 0;
 }
 box(0,0,W,H,0x060d18,193);
 if(n==47){
  sprite(vellum,189,73,772,471,0,0,vellum.w,vellum.h,0,0);
  center(10,576,172,head,0x722412);wrap(9,344,241,body,502,42,0x341b11,1);
  showArt(coins[1],898,301,88);showArt(coins[2],932,357,60);
 }else if(margin){
  sprite(codex,133,80,886,459,0,0,codex.w,codex.h,0,0);
  center(10,363,174,head,0x782612);center(10,785,174,"In the margin",0x782612);
  wrap(9,219,242,body,288,32,0x381c10,1);
  wrap(9,642,242,margin,288,32,0x381c10,1);
  if(n==30){
   for(int i=0;i<5;i++)rect(233,296+i*13,260,2,0x74422a);
   for(int i=0;i<4;i++){int x=253+i*69,y=348-(int[]){0,13,26,6}[i];oval(x,y,8,6,INK,255);rect(x+5,y-28,3,29,INK);}
   center(0,363,386,"Up      Left      Right      Down",INK);
  }
 }else if(n==ROAD||n==SIGN){
  Img a=exhibit[19];
  sprite(a,227,123,698,373,0,0,a.w,a.h,0,0);
  title(10,576,242,head,GOLD);
  title(9,576,321,body,CREAM);title(9,576,364,strchr(body,'\n')+1,CREAM);
 }else if(item<0&&ex<0){
  sprite(vellum,242,102,668,421,0,0,vellum.w,vellum.h,0,0);
  center(10,575,194,head,0x722412);wrap(9,350,262,body,454,34,0x341b11,1);
 }else{
  glow(576,244,254,0xc3975a,54);
  if(n==303)plate(findings[BRASS_KEY],576,226,316);
  else if(n==34)showArt(coins[1],576,226,168);
  else if(n==TRACE){plate(findings[STRAW],526,232,246);plate(findings[BRASS_KEY],653,244,236);}
  else showArt(ex>=0?exhibit[ex]:icons[item],576,226,222);
  if(ex==0){
   int px=576+12*sin(now*3.14);
   line(576,210,px,282,0xbb8945,4);oval(px,282,8,9,GOLD,255);oval(px-2,280,3,3,MILK,255);
  }
  title(10,576,372,head,GOLD);
  if(!body)body=lines(n).s;
  wrap(1,251,411,body,656,30,CREAM,1);
 }
 replies(lines(n));return 1;
}
