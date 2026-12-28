#include "whispers.h"
#include "monuments.h"
_Static_assert(countof(traces)==48&&countof(thresholds)==6,"Book layout");
static int hudX(int),hudY(int);
static void mark(int,int,const char*);
static int leaf,row,readingId,phase,played;
enum {MEMORY,TRIAL,CONFIRM_LAW,KNOCK};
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
 "The first words were gifts. Then came a king who could not bear to lose his child. In the glass of the clock I see six small petals at every hidden door.",
 "Two blows. A breath. One blow. In the space between them I hear the smith lay down his hammer. Now I know how long a blade can wait.",
 "A wet boot lands on the floor above. Someone laughs, then starts to cry. I take a deep breath. The river keeps it for me.",
 "The hound presses his nose into my palm. Now the tree is begging in my voice. We leave it there. The dog teaches me the quick way out.",
 "At the last note a hand comes over mine. 'Go to bed, lad. It is my turn.' For the first time in years I sleep till the sun is up.",
 "I leave the rope in place. Lights move across the ford. On the far bank a woman waits to take her husband's hand and lead him to a house he knew yesterday.",
 "I cut the rope. All across Melior people turn towards home. Out on the river a boat loses its way. I take off my cloak and run for a torch.",
 "I take the first watch. Mara takes the next. At dawn we stop. No stolen voices. No lost boats. Tomorrow we must choose to come back and do it all again."
};
static const char *trialOptions[][3]={
 {"The King alone","Those who wished to help","The men who were lost"},
 {"Three quick blows","One, wait, then two","Two, wait, then one"},
 {"Back to their first home","To the royal mint","Into the sea"},
 {"Call louder","Show him my hand","Throw him my cloak"},
 {0},
 {"Keep the bell ringing","Cut the rope","Share the watch"}
};
static const char *terms[]={
 "Keep the old law. The boats will come in safely. Each time the bell steals a voice, a family loses another memory of home.",
 "Let every stolen word go home. Without the bell, some of the boats out in the fog may never reach land.",
 "Stand watch in turns. Each voice is freely given for one night. If no one comes tomorrow the boats must face the fog alone."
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
 g.finds[i/32]|=1u<<(i%32);
 int k=groupId(i),award=i<24&&unlocked(k)?8:0;
 if(i>=24&&i%4==3)award=12;
 if(fullBook()){award+=48;g.hp=g.maxhp;g.potion=3;}
 g.copper=lo(9999,g.copper+award);
 if(award)sprintf(whisper,"+%d copper     /     %s",award,fullBook()?"The eighth voice    /    Try the white rug":i<24?"Four outer secrets found":gifts[k]);
 else sprintf(whisper,"Kept in the book     /     %d of 48",traceCount());
 sound(award?46:15,award?.36:.19);save(1);
}
static void bookSelect(int i){
 leaf=groupId(i);row=i%4+(i>=24?4:0);
}
static void openBook(){
 if(bookmarkZone!=g.zone){
  if(g.zone>=28){
   leaf=g.zone-28;row=4;
   for(int j=4;j<8;j++)if(!foundTrace(indexInBook(leaf,j))){row=j;break;}
  }else{
   each(i,thresholds)if(thresholds[i].z==g.zone){leaf=i;row=0;}
   each(i,traces)if(traces[i].z==g.zone&&!foundTrace(i)){bookSelect(i);break;}
  }
 }
 bookmarkZone=g.zone;menu=6;walking=0;sound(15,.2);
}
static void traceClick(int x,int y){
 if(menu==7){key[ACT]=1;return;}
 if(menu==6){
  if(y>=192&&y<504&&x>=83&&x<=476){row=(y-192)/39;sound(16,.10);}
  if(y>=142&&y<=186&&x>=80&&x<=478)key[x<280?LEFT:RIGHT]=1;
  if(y>=553&&y<=598){
   if(x<391)key[LEFT]=1;else if(x>750)key[ESC]=1;else key[RIGHT]=1;
  }
  return;
 }
 if(phase==MEMORY){key[ACT]=1;return;}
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
 if(menu==7){if(key[ACT])menu=0;return;}
 if(menu==6){
  if(key[LEFT]||key[RIGHT]){leaf=(leaf+6+key[RIGHT]-key[LEFT])%6;row=0;sound(15,.18);}
  if(key[UP]||key[DOWN]){row=(row+8+key[DOWN]-key[UP])%8;sound(16,.11);}
  if(key[ACT])menu=0;
  return;
 }
 int k=groupId(readingId);
 if(phase==MEMORY){if(key[ACT])menu=choice=0;return;}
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
  g.bellLaw=choice+1;
 }else if(k==4){
  static const int melody[]={1,3,2,1};
  int i=0;while(i<4&&!key[NOTE+i])i++;
  if(i==4)return;
  chime(i*2);
  if(melody[played]!=i+1){played=0;strcpy(whisper,"The sleeper stirs. Read the wooden beds again.");return;}
  whisper[0]=0;if(++played<4)return;
 }else{
  cursor(3);
  if(!key[ACT])return;
  if(k==5){
   if(!canShare()&&choice==2){strcpy(whisper,"Find the white thread and win all five gifts first.");return;}
   phase=CONFIRM_LAW;return;
  }
  if(choice!=((int[]){1,2,0,1})[k]){
   strcpy(whisper,((const char*[]){"The west desk tells a different tale.","The blue ore bears a smith's mark.","Read the jar beside the steps.","Read the words on the fallen log."})[k]);
   sound(21,.18);return;
  }
 }
 remember(readingId);phase=MEMORY;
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
  Trace a=thresholds[g.zone-28];
  zone(a.z,a.x,a.y,2);sound(56,.25);return 1;
 }
 int i=nearestTrace();
 if(i<0)return 0;
 if(i>=FIRST_STONE){
  menu=7;carving=i-FIRST_STONE;walking=choice=0;
  soundAt(144,.12f,stonesOfMelior[carving].x<g.x?-.24f:.24f);return 1;
 }
 if(i>=48){
  g.hollows|=1u<<(i-48);zone(i-20,320,331,0);sound(56,.37);soundAt(42,.21,-.33);
  return 1;
 }
 bookmarkZone=g.zone;readingId=i;bookSelect(i);choice=played=walking=0;menu=5;phase=MEMORY;whisper[0]=0;
 if(!i&&fullBook()&&!g.moth)phase=KNOCK;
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
 each(i,traces)if(traces[i].z==z&&(!foundTrace(i)||(!i&&fullBook()&&!g.moth))){
  Trace a=traces[i];
  int x=hudX(a.x),y=hudY(a.y)-19;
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
 if(i==0&&g.moth)return "A letter under the rug. 'Pip, I gave the bell my voice to bring you back. I forgot the sound of your name. So I wrote it here. Read it to me when I get home. Father.'";
 if(i==36&&g.meals[5]){
  snprintf(b,sizeof b,"A drop of milk vanishes. A familiar paw print. %s has followed me all the way from Aster. I know that purr even in the dark.",petTitle(5));return b;
 }
 if(i>=24&&i%4==3&&foundTrace(i))return results[groupId(i)+(i==47&&g.bellLaw?g.bellLaw-1:0)];
 return traces[i].story;
}
static void traceDraw(){
 defocus();box(0,0,W,H,0x080b18,164);
 if(menu==7){stonePanel();return;}
 char b[130];
 if(menu==6){
  ribbon(46,36,1060,576,244);
  title(3,575,87,"The Book of Lost Things",MILK);
  snprintf(b,sizeof b,"%d   /   48",traceCount());text(2,937,86,b,GOLD);
  rule(576,127,486);
  sprintf(b,"%s    /    %d of 6",thresholds[leaf].title,leaf+1);
  title(1,280,165,b,GOLD);text(1,89,165,"<",MINT);text(1,455,165,">",MINT);
  for(int r=0;r<8;r++){
   int i=indexInBook(leaf,r),y=211+r*39;
   if(r==row)ribbon(83,y-19,393,38,255);
   if(foundTrace(i))token(i,110,y,34);else petal(109,y,7,r==row?GOLD:0x596869);
   text(0,141,y,foundTrace(i)?traces[i].title:r<4?"Outside the door":r==7?"The trial":"Inside the door",r==row?GOLD:foundTrace(i)?MILK:0xb2b6b2);
  }
  int i=indexInBook(leaf,row);
  box(496,157,1,353,GOLD,77);
  if(foundTrace(i))token(i,791,210,88);else petal(791,210,27,GOLD);
  title(2,791,280,foundTrace(i)?traces[i].title:"A loose thread",MILK);
  wrap(1,545,328,foundTrace(i)?memoryText(i):traces[i].hint,501,31,CREAM,1);
  if(!foundTrace(i)){
   text(0,545,398,"Look for six petals at the hidden door",MINT);
   wrap(1,545,438,thresholds[leaf].hint,498,30,MILK,1);
  }
  const char *laws[]={"Awaiting a choice","Keep the bell","Cut the rope","Share the watch"};
  if(leaf==5&&sealed(leaf))sprintf(b,"The ford    /    %s",laws[g.bellLaw]);
  else if(sealed(leaf))sprintf(b,"June    /    %s",gifts[leaf]);
  else strcpy(b,unlocked(leaf)?"June earned 8 copper for this door":"Four outer finds earn June 8 copper");
  title(0,790,514,b,GOLD);
  rule(576,543,435);
  title(0,240,576,"Left    Previous door",CREAM);
  title(0,576,576,"Right    Next door",CREAM);
  title(0,902,576,"J    Close",CREAM);
  return;
 }
 int i=readingId,k=groupId(i);
 ribbon(129,76,894,498,244);
 title(0,576,116,places[g.zone],GOLD);
 title(3,576,167,phase==KNOCK?"The last knock":phase==CONFIRM_LAW?"Give your word":traces[i].title,CREAM);
 rule(576,203,367);
 glow(260,318,110,0x46bda2,38);
 token(i,260,314,132);
 wrap(1,381,246,phase==KNOCK?"There is a door in the rug. I remember the watchman at the gate. The way he told his girl to let him in. Two knocks, a pause, then one.":phase==CONFIRM_LAW?terms[choice]:memoryText(i),584,32,MILK,1);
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
  title(1,576,453,phase==CONFIRM_LAW?"You cannot take this oath back.":*whisper?whisper:"A page from the Book of Lost Things",MINT);
  title(0,576,525,phase==CONFIRM_LAW?"E    Swear the oath         Esc    Think again":"E    Return",CREAM);
 }
}
