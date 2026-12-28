// The counter and animal views share the same keyboard and pointer actions.
static int tending,naming;
static char draft[16],answer[96];
static void tendOpen(int id){
 tending=petAt(id);menu=4;choice=naming=walking=0;answer[0]=0;
 if(tending<0){strcpy(answer,g.zone==13?"I feed the watch horses. A copper buys a scoop.":g.zone==10?"Let them smell the apples on your hand. One copper.":"A scoop for a copper. Keep the grain dry.");sound(15,.2);}
 else animalCall(tending,APPROACH);
 if(id==67&&g.pin==2)strcpy(answer,"The pin holds fast. The bay is ready.");
}
static void petType(int c){
 size_t n=strlen(draft);
 if(validPetLetter(c)&&n<15&&(c!=' '||(n&&draft[n-1]!=' '))){draft[n]=c;draft[n+1]=0;}
}
static void tendClick(int x,int y){
 if(x>=863&&x<=917&&y>104&&y<169){key[ESC]=1;return;}
 if(naming){if(x>=350&&x<805&&y>=352&&y<432)key[ACT]=1;return;}
 if(x>=488&&x<=885&&y>=221&&y<422){
  choice=(y-221)/67;if(choice<3)key[ACT]=1;
 }
}
static void tendInput(){
 int i=tending;
 if(key[ESC]){if(naming)naming=0;else menu=choice=0;return;}
 if(naming){
  int n=strlen(draft);
  if(key[ERASE]&&n)draft[--n]=0;
  if(key[ACT]){
   while(n&&draft[n-1]==' ')draft[--n]=0;
   strcpy(g.petName[i],draft);naming=0;save(1);sound(15,.18);
   strcpy(answer,n?"A name to remember.":"The former name is restored.");
  }
  return;
 }
 cursor(3);
 if(!key[ACT])return;
 if(i<0){
  Item a=item(APPLE+choice);
  if(g.feed[choice]>=9)strcpy(answer,"Nine portions will fill your pouch.");
  else if(g.copper<a.cost)strcpy(answer,"You have too little coin.");
  else{
   g.copper-=a.cost;g.feed[choice]++;save(1);sound(39,.24);
   sprintf(answer,"Packed %s    /    %d in your pouch",a.name,g.feed[choice]);
  }
 }else if(choice==0){
  int k=pens[i].food-APPLE;
  if(!g.feed[k])strcpy(answer,"Buy feed at the court, Aster or Mondu.");
  else if(herd[i].eating>0)strcpy(answer,"Give the beast a moment to eat.");
  else{
   g.feed[k]--;if(g.meals[i]<255)g.meals[i]++;
   herd[i].eating=3;herd[i].rest=0;herd[i].dir=g.x<herd[i].x?-1:1;
   animalCall(i,CHEW);save(1);say((char*)pens[i].reaction);menu=choice=0;
  }
 }else if(choice==1){naming=1;strcpy(draft,g.petName[i]);answer[0]=0;}
 else{
  int id=pens[i].id;
  say((char*)(id>=67&&id<=71?encounter[id-67]:"The beast watches you in peace."));
  herd[i].rest=1.8;menu=choice=0;animalCall(i,GREET);
 }
}
static void tendDraw(){
 int i=tending,shop=i<0;
 char b[128];
 box(0,0,W,H,0x0a0c15,153);
 ribbon(243,110,666,428,249);rule(576,192,289);
 title(6,576,155,shop?"The feed merchant":petTitle(i),GOLD);
 center(12,882,139,"x",SILVER);
 if(naming){
  center(2,576,243,"What will you call this creature?",MILK);
  ribbon(342,278,468,59,239);
  sprintf(b,"%s_",draft);center(6,576,307,b,MINT);
  center(2,576,390,"Enter    Keep this name",GOLD);
  center(11,576,452,"Type up to 15 letters. Leave empty to reset.",SILVER);
  center(11,576,498,"Backspace    Erase      Esc    Cancel",MILK);return;
 }
 if(shop){
  icon(stock[APPLE+choice].art,373,288,95);
  sprintf(b,"%s",money(g.copper));center(2,373,373,b,GOLD);
  center(11,373,406,"1 copper per portion",SILVER);
 }else{
  Img a=animals[i];int fw=a.w/life[i][3],w=154*fw/hi(fw,a.h),h=154*a.h/hi(fw,a.h);
  oval(372,350,w*.4,9,INK,161);
  sprite(a,372-w/2,350-h,w,h,petFrame(i)*fw,0,fw,a.h,!pens[i].facesRight,0);
  center(2,372,375,pens[i].kind,MILK);
  sprintf(b,"Fed %d times",g.meals[i]);center(11,372,407,b,SILVER);
 }
 for(int j=0;j<3;j++){
  int y=251+67*j,k=shop?j:pens[i].food-APPLE,sel=j==choice;
  box(488,y-29,386,58,sel?0x714430:0x17222a,236);
  if(sel){box(488,y-29,4,58,GOLD,255);diamond(509,y,5,GOLD);}
  if(shop||j==0){
   Item a=item(APPLE+k);icon(a.art,548,y,34);
   sprintf(b,"%s%s   x%d",shop?"":"Feed  ",a.name,g.feed[k]);
   text(12,577,y,b,sel?GOLD:MILK);
  }else text(2,535,y,j==1?(*g.petName[i]||pens[i].name?"Change name":"Give a name"):"Greet",sel?GOLD:MILK);
 }
 const char *forWhom[]={"For horses, cattle, sheep and pigs","For cats and hounds","For hens and wild birds"};
 center(11,576,454,*answer?answer:shop?forWhom[choice]:"Choose a way to greet the animal.",MINT);
 center(11,576,500,"Arrows    Choose       E    Select       Esc    Leave",MILK);
}
