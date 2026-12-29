// Chapter II. A copy of an inscription is not a translation. Each floor has
// one piece of physical evidence that can disambiguate its repeated word.
#include "deep_plan.h"
enum {EXAMINE=8,CHART,DECIPHER,LAST_DOOR,CAVE_HELP,RECORD};
enum {GATE_VOW=15,GATE_ANSWER,BESTIARY};
static float parting;
typedef struct {
 const char *roman,*enemy,*find,*secret,*word,*etching,*body,*hidden;
 const char *question,*reply[3],*reading;
 int answer,hp,reach;
 float tell,speed;
} Below;
static const Below below[]={
 {"I","Vesara","Brindle cow","Ore tub","CALL",
 "No mason in Melior writes this way. One mark occurs twice, once at a man's open mouth and once at the mouth of a well.",
 "Mara cut this notch in Brindle's ear. Her ribs are stripped, yet her legs are sound. No drag marks. She walked down here. From the well comes Mara's whistle, down to the little break in the last note.",
 "A tally under the false bottom lists twelve beasts, all paid for in advance. The buyer signed with a thumb dipped in blue wax. A flask lies under the coins.",
 "What passed from the man's mouth to the well?",{"His breath","His call","His blood"},
 "CALL. The hill heard the drovers and learnt their calls. Brindle came to a voice she trusted.",1,26,62,.86,73},
 {"II","Nimora","The piebald bull","Red glass","BIND",
 "Two hands cross above the same sign. The lower hand grips a loop. There is no picture of the thing inside it.",
 "The bull's hocks were tied before the spiders reached him. Under the silk is a miller's knot. Someone cut the rope to length and burnt both ends.",
 "A lens from a surveyor's chain. Hold it against the silk and a line of blue wax shows through. Two men came this far, one limping. Only the limping man went back.",
 "What were those hands doing?",{"Tying a bond","Breaking a seal","Offering a gift"},
 "BIND. The voice led the herd as far as the weir. Men bound their legs here. The spiders only took what was left.",0,38,76,.73,59},
 {"III","Goramad","The cut skull","Tarred chest","DRAIN",
 "A horned head hangs above three strokes. At the far end the strokes join to form a single channel.",
 "The skull is old and smooth. The blood beneath it is fresh. June lifts the jaw. A narrow gutter runs under the bone, sloping away from the river. The water is running clear.",
 "A drowned clerk's book, sealed in pitch. 'No meat for the city. No hides for the tanner. They pay by the pint.' Six pages have been torn out.",
 "What is the channel for?",{"Washing hides","Watering cattle","Draining blood"},
 "DRAIN. The blood went one way, the river another. June follows the gutter and hears a slow beat under the stone.",2,54,89,.84,50},
 {"IV","Olinara","A buried knife","Bowl of the dead","FEED",
 "A kneeling figure pours from a bowl. The lines below it split and split again. June traces them to the living roots at his feet.",
 "The blade is set across a split root. Blood still beads on the steel. Where the root was cut, the flowers are grey. The rest turn towards the blood on June's glove.",
 "Six teeth rattle in the cup. Five are worn flat. The last is a man's back tooth, filled with gold. Inside the rim a name is scratched in the common tongue. 'Edric, master of the drove.'",
 "Why pour blood into the roots?",{"To poison them","To feed them","To wash them"},
 "FEED. Something deep below has put out roots. The men of Mondu have been tending it like a crop.",1,70,110,.96,0},
 {"V","Toragund","Suspended cage","Spirit spar","WAKE",
 "One figure lies still. The same figure stands beneath a stream of pale spirits. Between them lies a sign cut so deep that June's finger fits inside.",
 "A man's shape in the dust. A hair runs from the cage to a human tooth. June breaks it. A soul tears free and every blind thing in the pit opens its eyes.",
 "The spar holds an echo. 'Edric, get out. It knows your voice now.' The next words come in the same voice, spoken by a mouth full of water. 'I am out.'",
 "What did the freed soul do?",{"Wake the sleepers","Bury the dead","Still the pit"},
 "WAKE. They fed a soul to the dark to rouse what slept below. June can feel its hunger in his teeth.",0,91,98,1.02,44},
 {"VI","Agaroth","Horned effigy","A watchman's votive","KEEP",
 "The last carving shows a man braced against a gate. The hinges are on his side. Behind him, women lead their children away.",
 "The horns are hollow. Through one comes the sound of the village well. Through the other, the murmur of sleepers. A bronze bolt runs across both mouths. It can only be drawn from this side.",
 "A watchman's oath is cut into the base. 'I'll never give it my name. Even if I hear my own child begging.' The stone is warm.",
 "What was the watchman sworn to do?",{"Bring the herd","Let the voice out","Keep the gate shut"},
 "KEEP. These are a gaoler's orders. The first five signs describe how to wake the prisoner. The last tells the watch what to do if someone tries.",2,120,112,.83,78}
};
static U hue[]={0x81ffda,0xff9a69,0x77dfff,0xc1f677,0xd5a1ff,0xffc265};
static struct {
 float x,y,shock,rumble,snare,cold;
 int view,fighting,reply,impact,whispered,specimen;
} pit;
static int bitCount6(unsigned v){int n=0;for(int j=0;j<6;j++)n+=(v>>j)&1;return n;}
static float skillFlash;
static int raisedSchool;
static void practice(int k,int reward){
 int was=gradeOf(k);g.practice[k]=lo(54,g.practice[k]+reward);
 if(gradeOf(k)>was){raisedSchool=k;skillFlash=2.1f;}
}
static int clearedCount(int i){
 int n=0;for(unsigned v=g.cleared[i];v;v&=v-1)n++;return n;
}
static int caveXP(){int kills=0;for(int j=0;j<6;j++)kills+=clearedCount(j);
 return g.huntXP+kills*2+10*(bitCount6(g.glyphs)+bitCount6(g.bones))+20*bitCount6(g.hoard)+50*bitCount6(g.slain)+30*bitCount6(g.solved);}
static int caveRank(){return 1+caveXP()/100;}
static float landmark(int i,int j){return dist(g.x,g.y,deepSites[i][j][0],deepSites[i][j][1]);}
#include "brood.h"
#include "trophies.h"
#include "trial.h"
static int clearShot(float,float,float,float);
#include "patrol.h"
static void resetDeep(){
 memset(&fight,0,sizeof fight);
 int i=g.zone-34;
 memset(&pit,0,sizeof pit);parting=0;
 pit.x=deepSites[i][4][0];pit.y=deepSites[i][4][1];pit.rumble=4;
 if(!g.beastHP&&!(g.slain>>i&1))g.beastHP=below[i].hp;
 else g.beastHP=lo(g.beastHP,below[i].hp);
 if(solid(g.x,g.y)){
  // Old saves can predate the new bends in the rock.
  int ok=0;
  for(int r=2;r<=130&&!ok;r+=2)for(int k=0;k<24;k++){
   float x=g.x+r*cosf(k*PI/12),y=g.y+r*sinf(k*PI/12);
   if(!solid(x,y)){g.x=x;g.y=y;ok=1;break;}
  }
  if(!ok){g.x=deepSites[i][0][0];g.y=deepSites[i][0][1]-32;}
 }
 scatterScouts(i);
 if(!g.briefed&&g.zone==34)menu=CAVE_HELP;
}
static void enterDeep(int i,int back){
 if(g.spoils)takeSpoils(g.spoils-1);
 g.hunted=g.cleared[i];
 dialog=menu=choice=0;g.beastHP=below[i].hp;
 const int *s=deepSites[i][back?5:0];
 zone(34+i,s[0],s[1]+(back?26:-32),back?2:0);
 sound(back?158:159,back?.15:.37);
}
static void startDeep(){
 confirmDeep=0;play(1);
 g.watch=g.toll=1;g.mission=3;g.guard=2;trainOnce(&g);skillFlash=0;g.gear=6;g.potion=2;
 g.owned=1u<<SHORTBOW;g.fit[BOW]=SHORTBOW;
 enterDeep(0,0);
}
static int deepNear(int i){
 float best=78;int closest=-1;
 for(int j=0;j<6;j++){
  if(j==4&&!g.spoils)continue;
  float r=landmark(i,j);
  if(j==1&&fabsf(g.x-deepSites[i][j][0])<114&&fabsf(g.y-deepSites[i][j][1])<54)r=36;
  if(j==5&&i==5){
   // The two door leaves end at the pillars, well before the side walls.
   if(fabsf(g.x-600)>119||g.y<320||g.y>417)continue;
   r=42;
  }
  if(r<best){closest=j;best=r;}
 }
 return closest;
}
static const char *deepGoal(int i){
 unsigned bit=1u<<i;
 if(i==5&&(g.solved&31)!=31)return "Return and read the earlier seals.";
 if(g.solved&bit)return i==5?(g.finished?"The watch is over. Return south.":"Face the voice at the door."):"Take the northern descent.";
 if(!(g.bones&bit))return "Follow the amber light. Examine the evidence.";
 if(!(g.glyphs&bit))return "Copy the strange marks on the wall.";
 if(!(g.slain&bit))return "Find the guardian of this depth.";
 return i==5?"Read the great door.":"Interpret the marks at the descent.";
}
static void deepClick(int x,int y){
 if(menu==BESTIARY){
  if(y>=430&&y<=525&&x>=588&&x<1016)pit.specimen=(x-588)/107;
  else key[AIM]=1;
 }else if(menu==CHART&&x>=470&&x<=819&&y>=574)key[AIM]=1;
 else if(menu==LAST_DOOR){
  if(y>=514&&y<600&&x>=181&&x<971){choice=(y-514)/43;key[ACT]=1;}
 }else if(menu==DECIPHER&&!pit.reply){
  if(x>=267&&x<885&&y>=342&&y<489){choice=(y-342)/49;key[ACT]=1;}
 }else key[ACT]=1;
}
static void faceGate(){
 menu=LAST_DOOR;choice=walking=0;parting=0;
 g.x=600;g.y=358;g.face=0;pit.reply=0;
 sound(162,.38f);save(1);
}
static void deepInspect(int i,int j){
 unsigned bit=1u<<i;
 if(j==4){takeSpoils(i);return;}
 if(j==0){
  if(g.spoils)takeSpoils(i);
  if(i)enterDeep(i-1,1);
  else{g.hunted=g.beastHP=0;zone(3,401,265,2);sound(158,.4);}
  return;
 }
 if(j==5){
  if(i==5&&(g.solved&31)!=31){say((char*)deepGoal(i));return;}
  if(g.solved&bit){
   if(i==5)faceGate();
   else enterDeep(i+1,0);
  }else if((g.glyphs&g.bones&g.slain)&bit){
   menu=DECIPHER;choice=pit.reply=0;sound(160,.25);
  }else say((char*)deepGoal(i));
  return;
 }
 if(j==1)g.glyphs|=bit;
 if(j==2)g.bones|=bit;
 if(j==3&&!(g.hoard&bit)){
  g.hoard|=bit;g.copper=lo(9999,g.copper+5+i);g.potion=lo(3,g.potion+1);
  if(g.hoard==63)g.maxhp=lo(6,g.maxhp+1);
  g.hp=g.maxhp;
 }
 pit.view=j;menu=EXAMINE;walking=0;
 sound(j==1?160:j==2?161:39,.32);save(1);
}
static void deepRead(int i){
 int ok=key[ACT],cancel=key[ESC]||key[TAB];
 unsigned bit=1u<<i;
 if(menu==CAVE_HELP){
  if(ok||cancel){menu=0;g.briefed=1;save(1);}
 }else if(menu==CHART){
  if(ok||cancel||key[JOURNAL])menu=0;
  else if(key[AIM]){menu=BESTIARY;sound(15,.16);}
 }else if(menu==BESTIARY){
  if(key[JOURNAL])menu=0;
  else if(ok||cancel||key[AIM])menu=CHART;
  else if(key[RIGHT]||key[LEFT]){
   pit.specimen=(pit.specimen+(key[RIGHT]?1:3))%4;sound(15,.16);
  }
 }else if(menu==EXAMINE||menu==RECORD){
  if(cancel)menu=0;
  else if(ok)reflect(menu==RECORD?scrapThought[pit.view]:deepThought[i][pit.view-1],0);
 }else if(menu==LAST_DOOR){
  if(cancel){menu=choice=0;return;}
  cursor(2);
  if(ok){menu=GATE_VOW;sound(56,.19);}
 }else if(menu==GATE_VOW){
  if(cancel){menu=LAST_DOOR;return;}
  if(ok){
   if(g.spoils)takeSpoils(i);
   g.finished=choice+1;menu=GATE_ANSWER;parting=0;save(1);
   soundAt(choice?159:160,.4,choice?.28:-.16)->speed=.71f;
  }
 }else if(menu==GATE_ANSWER){
  parting+=dt;
  if(parting>.8f&&(ok||cancel)){mode=ENDING;age=0;menu=choice=0;}

 }else if(menu==DECIPHER){
  if(pit.reply==2){
   if(ok||cancel){menu=0;if(i==5)faceGate();else enterDeep(i+1,0);}
  }else if(cancel)menu=0;
  else if(pit.reply){if(ok)pit.reply=0;}
  else{
   cursor(3);
   if(ok){
    if(choice==below[i].answer){
     pit.reply=2;g.solved|=bit;g.hp=g.maxhp;
     save(1);sound(160,.47);
    }else{pit.reply=1;sound(158,.15);}
   }
  }
 }
}
static int clearShot(float x,float y,float a,float b){
 int n=(int)(dist(x,y,a,b)/6)+1;
 for(int j=1;j<n;j++)if(solid(x+(a-x)*j/n,y+(b-y)*j/n))return 0;
 return 1;
}
#include "cavern.h"
static void deepStep(int i){
 cavernMix(i);
 if(menu==1){pauseInput();return;}
 if(menu==2){if(viewCargo())counterKeys();else packInput();return;}
 if(menu){deepRead(i);return;}
 if(key[TAB]||key[ESC]){pauseOpen(0);return;}
 if(key[PACK]){toPack(0);return;}
 if(key[JOURNAL]){menu=CHART;sound(15,.16);return;}
 fade=hi(0,fade-dt);notice-=dt;headtime-=dt;since+=dt;clockgame+=dt;
 inv-=dt;parry-=dt;post-=dt;lockout-=dt;roll-=dt;stun-=dt;flash-=dt;
 skillFlash-=dt;pit.snare-=dt;pit.shock-=dt;pit.rumble-=dt;pit.cold-=dt;
 if(pit.fighting){trialStep(i);return;}
 if(pit.rumble<0){
  pit.rumble=9+rng((int)now)*8;soundAt(i==2||i==0?161:i==5?162:158,.094,sinf(now)*.56);
 }
 if(fade>.39)return;
 if(key[SKIP])drink();
 unsigned wasHunted=g.hunted;patrolStep(i);if(g.hunted!=wasHunted)save(1);if(fade>.39)return;
 if(key[ACT]&&cacheNear(i)>=0&&blade<=0){searchStore(i,cacheNear(i));return;}
 float x=down[RIGHT]-down[LEFT],y=down[DOWN]-down[UP];
 float s=x&&y?.7071:1;
 walking=0;
 if((x||y)&&blade<=0&&stun<=0){
  float speed=dt*s*(pit.snare>0?.5:1)*(down[DASH]?(fitted(CLOAK)?198:176):111);
  float ox=g.x,oy=g.y;
  g.face=direction(x,y);moveby(x*speed,y*speed);
  float stride=dist(ox,oy,g.x,g.y);
  if(stride>0){
   walking=1;walkTime+=stride/8;walkbeat-=stride;
   if(walkbeat<=0){stepid++;soundAt(79+stepid%4,.41,(stepid&1)?.12:-.12);walkbeat=31;}
  }
 }
 if(!pit.whispered&&landmark(i,0)>98&&landmark(i,4)>190){
  // The first echo on each floor answers a detail from the previous one.
  pit.whispered=1;pit.cold=3.7;
  soundAt(42+i%4,.18,-.56)->speed=.54;
 }
 int nearDen=g.beastHP&&landmark(i,4)<(i==3?124:146)&&clearShot(g.x,g.y,pit.x,pit.y);
 if(nearDen&&(!(g.slain>>i&1)||(key[ACT]&&deepNear(i)<0))){
  engage(i);return;
 }
 int j=deepNear(i);
 if(key[ACT]&&j>=0&&blade<=0){
  deepInspect(i,j);
 }
}
