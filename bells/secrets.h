#include "whispers.h"
#include "monuments.h"
#include "confessions.h"
_Static_assert(countof(traces)==48&&countof(thresholds)==6,"Book layout");
static int hudX(int),hudY(int);
static void mark(int,int,const char*);
static int leaf,row,readingId,phase,played;
enum {MEMORY,TRIAL,CONFIRM_LAW,KNOCK,LIFT};
static double knockAt;
static const char *gifts[]={
 "Clock glass    /    See distant marks",
 "Smith's rest    /    Longer parry",
 "River breath    /    Survive one fatal hit",
 "Hound's pace    /    Sprint faster on the road",
 "Night watch    /    Cordials heal 1 extra HP",
 "The decision at the ford"
};
static const char *results[]={
 "Anwen's ghost unlocks the clock. Through its glass I see the marks that spirits leave on stone. Talven knew the price of his son's life. He sent the bill to us.",
 "The iron splits. A soldier remembers his daughter and weeps. I can feel the stillness between a blow and its answer.",
 "I open the sluice. The dead pass the lamp alone. In the jar a little hand lets go of mine. I find I can breathe again.",
 "The hound sniffs my palm and tears into the oak. It dies screaming in my voice. The hound runs ahead. Somehow I can keep pace.",
 "The woman gulps air and pulls a black thread from her throat. She leaves me the bitter root the watchers chew to keep their souls awake.",
 "I tighten the knots. Every boat comes in. From the stone my father asks if I will keep an eye out for his son. Six years old. Answers to Pip.",
 "I cut the threads. Father mouths my name once and crosses alone. A boat breaks on the rocks. From the bank I throw a rope. It comes back slack.",
 "I hold the lamp till dawn. Father crosses alone. When Mara relieves me she has brought two cups of tea. I spill mine trying to take it."
};
static const char *trialOptions[][3]={
 {"The King's kin","Willing wardens","Those lost at sea"},
 {"Three quick blows","One, wait, then two","Two, wait, then one"},
 {"Out past the last lamp","To the royal mint","Into the grave"},
 {"Call louder","Offer him my hand","Throw him my cloak"},
 {0},
 {"Bind the spirits","Sever the threads","Share the watch"}
};
static const char *terms[]={
 "Keep the tithe. The boats will come in safely. Each crossing will strip another memory from a living soul.",
 "Free the dead. The tithe will end, but without the ward some boats will never make it through the fog.",
 "Keep the lamp on this bank until dawn. Each morning another living hand must take it freely, or the ward fails."
};
static char whisper[148];
static int traceCount(){
 int n=0;each(i,traces)n+=foundTrace(i);
 return n;
}
static int groupId(int i){return i<24?i/4:(i-24)/4;}
static int indexInBook(int p,int r){return 4*p+(r<4?r:20+r);}
static int unlocked(int k){
 return ((g.finds[0]>>(4*k))&15u)==15;
}
static int canShare(){
 for(int j=0;j<5;j++)if(!sealed(j))return 0;
 return foundTrace(46);
}
static void remember(int i){
 if(foundTrace(i))return;
 int hadTrail=pipTrail(&g);
 g.finds[i/32]|=1u<<(i%32);
 int k=groupId(i),award=i<24&&unlocked(k)?8:0;
 if(i>=24&&i%4==3)award=12;
 if(fullBook()){award+=48;g.hp=g.maxhp;g.potion=3;}
 g.copper=lo(9999,g.copper+award);
 if(!hadTrail&&pipTrail(&g))strcpy(whisper,"A knock beneath the white hide at the Brass Hart");
 else if(award)sprintf(whisper,"+%d copper     /     %s",award,i<24?"The threads draw together":gifts[k]);
 else strcpy(whisper,"Written in the Book of Souls");
 sound(award?46:15,award?.36:.19);save(1);
}
static void bookSelect(int i){
 leaf=groupId(i);row=i%4+(i>=24?4:0);
}
static int entryAt(int page,int line){
 for(int j=0;j<8;j++)if(foundTrace(indexInBook(page,j))&&!line--)return j;
 return -1;
}
static void pageBy(int d){
 for(int i=1;i<6;i++){
  int p=(leaf+6+d*i)%6,r=entryAt(p,0);
  if(r>=0){leaf=p;row=r;sound(15,.18);return;}
 }
}
static void openBook(){
 if(bookmarkZone!=g.zone||!foundTrace(indexInBook(leaf,row))){
  int first=-1;
  each(i,traces)if(foundTrace(i)){if(first<0)first=i;if(traces[i].z==g.zone){first=i;break;}}
  if(first>=0)bookSelect(first);
 }
 bookmarkZone=g.zone;menu=6;walking=0;sound(15,.2);
}
static void traceClick(int x,int y){
 if(menu==7){key[ACT]=1;return;}
 if(menu==6){
  if(x>=500&&x<=1060&&y>=155&&y<530)key[ACT]=1;
  if(y>=192&&y<504&&x>=83&&x<=476){int r=entryAt(leaf,(y-192)/39);if(r>=0){row=r;sound(16,.10);}}
  if(y>=142&&y<=186&&x>=80&&x<=478)key[x<280?LEFT:RIGHT]=1;
  if(y>=553&&y<=598){
   if(x<391)key[LEFT]=1;else if(x>750)key[ESC]=1;else key[RIGHT]=1;
  }
  return;
 }
 if(phase==MEMORY||phase==LIFT){key[ACT]=1;return;}
 if(phase==KNOCK){if(y>=452&&y<=508)key[ACT]=1;return;}
 if(phase==CONFIRM_LAW){
  if(y>=505&&y<=555&&x>=310&&x<=840)key[x<576?ACT:ESC]=1;
  return;
 }
 if(groupId(readingId)==4){
  if(x>=384&&x<768&&y>=393&&y<=471)key[NOTE+(x-384)/96]=1;
 }else if(x>=343&&x<809&&y>=381&&y<510&&(y-381)%43<40){
  choice=(y-381)/43;key[ACT]=1;
 }
}
static void traceInput(){
 if(key[ESC]||key[JOURNAL]){
  if(menu==5&&phase==CONFIRM_LAW){phase=TRIAL;return;}
  menu=choice=0;return;
 }
 if(menu==7){if(key[ACT])reflect(stoneThought[carving],0);return;}
 if(menu==6){
  if(key[LEFT]||key[RIGHT])pageBy(key[RIGHT]?1:-1);
  if(key[UP]||key[DOWN])for(int j=1;j<8;j++){
   int r=(row+8+(key[DOWN]?j:-j))%8;
   if(foundTrace(indexInBook(leaf,r))){row=r;sound(16,.11);break;}
  }
  if(key[ACT]&&traceCount())reflect(answerTrace(indexInBook(leaf,row)),6);
  return;
 }
 int k=groupId(readingId);
 if(phase==LIFT){
  if(key[ACT]){remember(3);phase=MEMORY;visionStart=now;sound(15,.24);}
  return;
 }
 if(phase==MEMORY){if(key[ACT])reflect(answerTrace(readingId),0);return;}
 if(phase==KNOCK){
  if(!key[ACT]&&!key[HIT])return;
  sound(57,.38);
  if(played==2&&now-knockAt<.62){played=0;strcpy(whisper,"Too soon. Let the second knock fade first.");return;}
  knockAt=now;whisper[0]=0;
  if(++played==3){g.moth=1;phase=MEMORY;strcpy(whisper,"Pip's light    /    The green moth will follow you.");save(1);chime(7);}
  return;
 }
 if(phase==CONFIRM_LAW){
  if(!key[ACT])return;
  g.soulLaw=choice+1;
 }else if(k==4){
  static const int melody[]={2,4,1,3};
  int i=0;while(i<4&&!key[NOTE+i])i++;
  if(i==4)return;
  chime(i*2);
  if(melody[played]!=i+1){played=0;strcpy(whisper,"The sleeper stirs. Read the wooden beds again.");return;}
  whisper[0]=0;if(++played<4)return;
 }else{
  cursor(3);
  if(!key[ACT])return;
  if(k==5){
   if(!canShare()&&choice==2){strcpy(whisper,"Seek the white thread and free the wardens first.");return;}
   phase=CONFIRM_LAW;return;
  }
  if(choice!=((int[]){1,2,0,1})[k]){
   strcpy(whisper,((const char*[]){"The west desk tells a different tale.","The blue ore bears a smith's mark.","Read the jar beside the steps.","Read the words on the fallen log."})[k]);
   sound(21,.18);return;
  }
 }
 remember(readingId);phase=MEMORY;visionStart=now;
}
// Search around the actual mark. Gates retain first use. A person standing
// directly in front of June also takes precedence over a secret behind them.
static int nearestTrace(){
 int best=-1;float reach=53;
 each(i,thresholds)if(g.zone==thresholds[i].z){
  float d=dist(g.x,g.y,thresholds[i].x,thresholds[i].y);
  if(d<reach){best=48+i;reach=d;}
 }
 each(i,traces)if(g.zone==traces[i].z){
  float d=dist(g.x,g.y,traces[i].x,traces[i].y);
  if(d<reach){best=i;reach=d;}
 }
 each(i,stonesOfMelior)if(stonesOfMelior[i].z==g.zone){
  float d=dist(g.x,g.y,stonesOfMelior[i].x,stonesOfMelior[i].y);
  if(d<reach){best=FIRST_STONE+i;reach=d;}
 }
 if(best<0)return -1;
 int n=nearest();
 if(n&&(dist(g.x,g.y,obj[n].x,obj[n].y)<reach+10||n==CAVE))return -1;
 return best;
}
static int atSteps(){return g.zone>=28&&fabsf(g.x-320)<56&&g.y>366;}
static int useTrace(){
 if(atSteps()){
  if(g.zone>=34)return 0;
  Trace a=thresholds[g.zone-28];if(!palaceAllowed(&g,a.z)||!lodgingAllowed(&g,a.z)){checkAccess(&g);zone(g.zone,g.x,g.y,0);return 1;}
  zone(a.z,a.x,a.y,2);sound(56,.25);return 1;
 }
 int i=nearestTrace();
 if(i<0)return 0;
 if(i>=FIRST_STONE){
  menu=7;carving=i-FIRST_STONE;walking=choice=0;
  soundAt(144,.12f,stonesOfMelior[carving].x<g.x?-.24f:.24f);return 1;
 }
 if(i>=48){
  if(!palaceAllowed(&g,i-20)||!lodgingAllowed(&g,i-20)){say("You have no leave to enter.");return 1;}
  g.hollows|=1u<<(i-48);zone(i-20,320,331,0);sound(56,.37);soundAt(42,.21,-.33);
  return 1;
 }
 bookmarkZone=g.zone;readingId=i;bookSelect(i);choice=played=walking=0;menu=5;phase=MEMORY;whisper[0]=0;
 visionStart=now;
 if(i==3)phase=LIFT;
 else if(!i&&pipTrail(&g)&&!g.moth)phase=KNOCK;
 else if(i>=24&&i%4==3&&!foundTrace(i))phase=TRIAL;
 else remember(i);
 return 1;
}
static void petal(int x,int y,int size,U c){
 for(int k=0;k<6;k++){
  float t=k*PI/3;
  int dx=cosf(t)*size,dy=sinf(t)*size;
  line(x,y,x+dx,y+dy,c,1);diamond(x+dx,y+dy,hi(2,size/4),c);
 }
 diamond(x,y,3,INK);diamond(x,y,1,MILK);
}
static int traceMarks(int portal){
 int z=g.zone;
 each(i,thresholds)if(z==thresholds[i].z){
  Trace a=thresholds[i];
  int x=hudX(a.x),y=hudY(a.y)-16;
  if(dist(a.x,a.y,g.x,g.y)<(sealed(0)?224:97)&&x>20&&x<W-20&&y>97&&y<H-18){
   glow(x,y,34,0xf9be54,80);petal(x,y,10,(g.hollows>>i&1)?MINT:GOLD);
  }
 }
 each(i,traces)if(traces[i].z==z&&(!foundTrace(i)||(!i&&pipTrail(&g)&&!g.moth))){
  Trace a=traces[i];
  int x=hudX(a.x-(i==3?39:0)),y=hudY(a.y)-(i==3?64:19);
  if(dist(a.x,a.y,g.x,g.y)<(sealed(0)?195:88)&&x>23&&x<W-23&&y>101&&y<H-12){
   glow(x,y,22,0x66eac5,80);
   sparkle(x,y,6+2*sinf(now*3+i),MINT);
  }
 }
 each(i,stonesOfMelior)if(stonesOfMelior[i].z==z){
  const Trace *a=&stonesOfMelior[i];int x=hudX(a->x),y=hudY(a->y)-7;
  if(x>16&&x<W-16&&y>96&&y<H-18&&dist(g.x,g.y,a->x,a->y)<165){
   diamond(x,y,6,INK);diamond(x,y,4,GOLD);diamond(x,y,2,INK);
  }
 }
 if(portal>=0)return 0;
 if(atSteps()){mark(576,512,"E    Return to the surface");return 1;}
 int i=nearestTrace();
 if(i<0)return 0;
 char b[100];snprintf(b,sizeof b,"E    %s",i>=FIRST_STONE?stonesOfMelior[i-FIRST_STONE].title:i>=48?((g.hollows>>(i-48))&1)?thresholds[i-48].title:"Press the six petals":traces[i].title);
 mark(576,hudY(g.y)>546?412:585,b);
 return 1;
}
static void token(int i,int x,int y,int d){
 sprite(tokens,x-d/2+3,y-d/2+6,d,d,i%6*64,i/6*64,64,64,0,0x090a10);
 sprite(tokens,x-d/2,y-d/2,d,d,i%6*64,i/6*64,64,64,0,0);
}
static const char *memoryText(int i){
 static char b[270];
 if(i==0&&g.moth)return "A letter under the hide. 'Pip, I pulled you out. Something else came up wearing my face. I have seen it practise my knock. Keep the door barred. Father.'";
 if(i==36&&g.meals[5]){
  snprintf(b,sizeof b,"A drop of milk vanishes. A familiar paw print. %s has followed me all the way from Aster. I know that purr even in the dark.",petTitle(5));return b;
 }
 if(i>=24&&i%4==3&&foundTrace(i))return results[groupId(i)+(i==47&&g.soulLaw?g.soulLaw-1:0)];
 return traces[i].story;
}
static void doll(int x,int y,int d){
 // The doll rests on the ribbon. Leave the seal and both curled ends visible.
 plate(lots[373],x+d/10,y+d/4,d*4/5);
 token(3,x-d/12,y-d/5,d*4/5);
}
static void discovery(int i,int x,int y,int d){
 int offset=d/4;
 switch(i){
  case 0:plate(findings[MOTH_PIN],x,y,d*4/5);break;
  case 1:plate(shades[IMPOSTOR],x-12,y-9,d);plate(findings[AXE_HEAD],x+offset,y+offset,d);break;
  case 2:
   token(2,x,y,d);
   sprite(folk[3],x-d/4,y-d/5+2*sinf(now*7),d/2,d/2,64*((int)(now*6)%2),128,64,64,0,0x492114);
   break;
  case 3:doll(x,y,d);break;
  case 5:plate(findings[STRAW],x-9,y-8,d);plate(findings[BRASS_KEY],x+offset,y+offset,d);break;
  case 6:plate(findings[CHAIN_COAT],x,y,d*4/5);break;
  case 7:case 24:case 25:case 26:
   plate(findings[i==25?RED_SCROLL:BLACK_BOOK],x-10,y-6,d*3/4);
   plate(i==26?findings[GOLD_PILE]:lots[373],x+offset,y+offset,d*3/5);break;
  case 9:token(6,x-10,y-8,d*4/5);token(9,x+offset,y+10,d*2/3);break;
  case 11:plate(findings[SILVER_KEY],x-6,y+8,d*2/3);plate(findings[FLOWER],x+offset,y-offset,d);break;
  case 12:plate(findings[MALLET],x,y,d*3/2);break;
  case 13:token(13,x-14,y-8,d*3/4);plate(icons[53],x+offset,y+offset,d*2/3);break;
  case 14:plate(icons[50],x,y,d*4/5);break;
  case 15:
   plate(vellum,x,y,d*4/3);
   if(d>100){center(9,x,y-16,"June",0x351210);center(9,x,y+12,"June",0x641717);}
   break;
  case 16:plate(findings[ALE_LETTER],x,y,d*3/4);break;
  case 17:plate(exhibit[16],x-offset,y,d);plate(exhibit[3],x+offset,y+8,d*3/4);break;
  case 18:plate(shades[5],x-offset,y-10,d);plate(findings[WOOD_SHIELD],x+offset,y+10,d*2/3);break;
  case 20:token(20,x-18,y,d*4/5);firelight(x+offset,y+6,d);break;
  case 21:plate(exhibit[13],x,y+d/5,d*3/4);plate(icons[36],x,y-d/5,d*2/3);break;
  case 22:plate(findings[BAND],x,y+10,d*2/3);plate(findings[WISP],x+offset,y-offset+6*sinf(now*3),d);break;
  case 23:plate(icons[74],x,y+offset,d*2/3);for(int p=0;p<3;p++)plate(shades[5],x+(p-1)*d/3,y-20+6*sinf(p+now*2),d/2);break;
  case 27:plate(exhibit[0],x-12,y,d);plate(shades[IMPOSTOR],x+offset,y-6,d*3/4);break;
  case 28:plate(exhibit[13],x-10,y,d*4/5);plate(exhibit[3],x+offset,y+d/5,d*2/3);break;
  case 31:plate(findings[ANVIL],x-8,y,d*3/2);plate(exhibit[3],x+offset,y+d/5,d*2/3);break;
  case 33:token(33,x-offset,y,d*2/3);token(33,x+offset,y+7,d*3/4);break;
  case 34:token(34,x-18,y,d*3/4);firelight(x+offset,y,d);break;
  case 35:plate(shades[5],x,y-9,d);plate(findings[IRON_CAGE],x,y,d*6/5);break;
  case 41:case 42:plate(exhibit[16],x-10,y,d);token(i,x+offset,y+8,d*3/5);break;
  case 44:case 45:plate(ford,x,y,d*4/3);token(i,x+offset,y+offset,d/2);break;
  case 46:plate(findings[COFFER],x-8,y,d*6/5);plate(lots[373],x+offset,y+10,d/2);break;
  case 47:plate(shades[FATHER],x,y,d);break;
  default:token(i,x,y,d*4/5);
 }
}
static void petition(){
 int lift=phase==LIFT;
 glow(300,290,320,0xeca950,54);
 if(lift){
  title(3,576,104,"Talven's heir",MILK);rule(576,151,366);
  doll(334,335,284);
  wrap(23,553,252,"A milk tooth rattles inside the head. The wax on the ribbon bears the royal seal.",390,34,CREAM,1);
  text(1,553,405,"E    Lift the head and break the seal",GOLD);
  rule(576,519,366);title(0,576,566,"Esc    Leave it where it lies",SILVER);
 }else{
  float t=smooth((now-visionStart)*2.6f);
  token(3,264,277-32*t,209);plate(lots[373],269,386,147);
  int x=714;
  sprite(vellum,x-360,75,720,454,0,0,vellum.w,vellum.h,0,0);
  center(10,x,181,"A petition to Omnia",0x742817);
  center(9,x,271,"Give my son another morning.",0x37190e);
  center(9,x,318,"Take a soul from each house.",0x37190e);
  center(9,x,359,"Start with mine.",0x37190e);
  int w=len(9,"Start with mine.")/2+6;
  line(x-w,362,x+w,356,0x722312,3);line(x-w+3,356,x+w-6,363,0x742516,1);
  center(10,x,429,"Talven",0x53200d);
  title(0,576,555,*whisper?whisper:"Hall    /    West bench",GOLD);
  title(0,576,602,"E    Continue        Esc    Close",CREAM);
 }
}
static void traceDraw(){
 if(menu==5&&phase==MEMORY){
  if(readingId==47){fordVision();return;}
  if(readingId==16||readingId==32||(!readingId&&g.moth)){riverMemory(readingId);return;}
 }
 defocus();box(0,0,W,H,0x080b18,164);
 if(menu==7){stonePanel();return;}
 if(menu==5&&readingId==3){petition();return;}
 char b[130];
 if(menu==6){
  ribbon(46,36,1060,576,244);
  title(3,575,87,"The Book of Souls",MILK);
  rule(576,127,486);
  if(!traceCount()){
   petal(576,260,36,MINT);
   title(2,576,363,"The pages are blank.",CREAM);
   title(0,576,420,"The things you find will be written here.",SILVER);
   title(0,576,576,"J    Close",CREAM);return;
  }
  title(1,280,165,thresholds[leaf].title,GOLD);
  int other=0;for(int p=0;p<6;p++)if(p!=leaf&&entryAt(p,0)>=0)other=1;
  if(other){text(1,89,165,"<",MINT);text(1,455,165,">",MINT);}
  for(int l=0;l<8;l++){
   int r=entryAt(leaf,l);if(r<0)break;
   int i=indexInBook(leaf,r),y=211+l*39;
   if(r==row)ribbon(83,y-19,393,38,255);
   token(i,110,y,34);text(0,141,y,traces[i].title,r==row?GOLD:MILK);
  }
  int i=indexInBook(leaf,row);
  title(0,790,155,"E    Recall June's words",SILVER);
  box(496,157,1,353,GOLD,77);
  discovery(i,791,206,73);title(2,791,266,traces[i].title,MILK);
  wrap(1,545,308,memoryText(i),501,30,CREAM,1);
  const char *laws[]={"Awaiting a choice","Bind the spirits","Sever the threads","Share the watch"};
  if(leaf==5&&sealed(leaf))sprintf(b,"The ford    /    %s",laws[g.soulLaw]);
  else if(sealed(leaf))sprintf(b,"June    /    %s",gifts[leaf]);
  else strcpy(b,traces[i].hint);
  title(0,790,514,b,GOLD);
  rule(576,543,435);
  if(other)title(0,240,576,"Left    Previous page",CREAM);
  if(other)title(0,576,576,"Right    Next page",CREAM);
  title(0,902,576,"J    Close",CREAM);
  return;
 }
 int i=readingId,k=groupId(i);
 ribbon(129,76,894,498,244);
 title(0,576,116,places[g.zone],GOLD);
 title(3,576,167,phase==KNOCK?"The last knock":phase==CONFIRM_LAW?"Give your word":traces[i].title,CREAM);
 rule(576,203,367);
 glow(260,318,110,0x46bda2,38);
 discovery(i,260,314,154);
 wrap(1,381,246,phase==KNOCK?"Something shifts under the hide. I remember the watchman's warning. Two knocks, a pause, then one. A spirit cannot bear the wait.":phase==CONFIRM_LAW?terms[choice]:memoryText(i),584,32,MILK,1);
 if(phase==KNOCK){
  for(int j=0;j<3;j++)petal(498+j*60+(j==2?35:0),425,15,j<played?MINT:0x635962);
  title(1,576,481,played==2&&now-knockAt<.62?"Wait...":"E    Knock",GOLD);
  title(0,576,534,*whisper?whisper:"Esc    Leave",CREAM);
 }else if(phase==TRIAL){
  if(k==4){
   for(int j=0;j<4;j++){ribbon(393+j*96,404,78,56,246);sprintf(b,"%d",j+1);title(2,432+j*96,432,b,j<played?MINT:CREAM);}
   title(0,576,538,*whisper?whisper:"Use number keys 1 to 4     /     Esc to leave",GOLD);
  }else{
   for(int j=0;j<3;j++){
    if(choice==j)ribbon(343,381+43*j,466,40,249);
    title(1,576,401+43*j,trialOptions[k][j],choice==j?GOLD:MILK);
   }
   title(0,576,538,*whisper?whisper:"Up / Down    Choose          E    Answer          Esc    Leave",GOLD);
  }
 }else{
  rule(576,403,289);
  title(1,576,453,phase==CONFIRM_LAW?"You cannot take this oath back.":*whisper?whisper:"A page from the Book of Souls",MINT);
  title(0,576,525,phase==CONFIRM_LAW?"E    Swear the oath         Esc    Think again":"E    Continue        Esc    Close",CREAM);
 }
}
