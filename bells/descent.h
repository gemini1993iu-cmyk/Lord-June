// Chapter II. A copy of an inscription is not a translation. Each floor has
// one piece of physical evidence that can disambiguate its repeated word.
#include "deep_plan.h"
enum {EXAMINE=8,CHART,DECIPHER,LAST_DOOR,CAVE_HELP};
typedef struct {
 const char *roman,*enemy,*find,*secret,*word,*etching,*body,*hidden;
 const char *question,*reply[3],*reading;
 int answer,hp,reach;
 float tell,speed;
} Below;
static const Below below[]={
 {"I","Pallid bat","Brindle cow","Ore tub","CALL",
 "No mason in Melior writes this way. One mark occurs twice, once at a man's open mouth and once at the mouth of a well.",
 "Mara cut this notch in Brindle's ear. Her ribs are stripped, yet her legs are sound. No drag marks. She walked down here. From the well comes Mara's whistle, down to the little break in the last note.",
 "A tally under the false bottom lists twelve beasts, all paid for in advance. The buyer signed with a thumb dipped in blue wax. A flask lies under the coins.",
 "What passed from the man's mouth to the well?",{"His breath","His call","His blood"},
 "CALL. The hill heard the drovers and learnt their calls. Brindle came to a voice she trusted.",1,8,62,.86,73},
 {"II","Spindle widow","The piebald bull","Red glass","BIND",
 "Two hands cross above the same sign. The lower hand grips a loop. There is no picture of the thing inside it.",
 "The bull's hocks were tied before the spiders reached him. Under the silk is a miller's knot. Someone cut the rope to length and burnt both ends.",
 "A lens from a surveyor's chain. Hold it against the silk and a line of blue wax shows through. Two men came this far, one limping. Only the limping man went back.",
 "What were those hands doing?",{"Tying a bond","Breaking a seal","Offering a gift"},
 "BIND. The voice led the herd as far as the weir. Men bound their legs here. The spiders only took what was left.",0,11,76,.73,59},
 {"III","Sump worm","The cut skull","Tarred chest","DRAIN",
 "A horned head hangs above three strokes. At the far end the strokes join to form a single channel.",
 "The skull is old and smooth. The blood beneath it is fresh. June lifts the jaw. A narrow gutter runs under the bone, sloping away from the river. The water is running clear.",
 "A drowned clerk's book, sealed in pitch. 'No meat for the city. No hides for the tanner. They pay by the pint.' Six pages have been torn out.",
 "What is the channel for?",{"Washing hides","Watering cattle","Draining blood"},
 "DRAIN. The blood went one way, the river another. June follows the gutter and hears a slow beat under the stone.",2,14,89,.84,50},
 {"IV","Thorn maw","A buried knife","Bowl of the dead","FEED",
 "A kneeling figure pours from a bowl. The lines below it split and split again. June traces them to the living roots at his feet.",
 "The blade is set across a split root. Blood still beads on the steel. Where the root was cut, the flowers are grey. The rest turn towards the blood on June's glove.",
 "Six teeth rattle in the cup. Five are worn flat. The last is a man's back tooth, filled with gold. Inside the rim a name is scratched in the common tongue. 'Edric, master of the drove.'",
 "Why pour blood into the roots?",{"To poison them","To feed them","To wash them"},
 "FEED. Something deep below has put out roots. The men of Mondu have been tending it like a crop.",1,17,110,.96,0},
 {"V","Slate sentinel","Suspended cage","Singing spar","WAKE",
 "One figure lies still. The same figure stands beneath a peal of six strokes. Between them lies a sign cut so deep that June's finger fits inside.",
 "A man's shape in the dust. A wire runs from the cage to a bronze tongue. June touches it. The cage sounds once, and every blind thing in the pit opens its eyes.",
 "The spar holds an echo. 'Edric, get out. It knows your voice now.' The next words come in the same voice, spoken by a mouth full of water. 'I am out.'",
 "What did the stroke of bronze do?",{"Wake the sleepers","Bury the dead","Still the pit"},
 "WAKE. They rang the cage to rouse what fed below. The answering note was louder. June can feel it in his teeth.",0,21,98,1.02,44},
 {"VI","Blind drake","Horned effigy","A watchman's votive","KEEP",
 "The last carving shows a man braced against a gate. The hinges are on his side. Behind him, women lead their children away.",
 "The horns are hollow. Through one comes the sound of the village well. Through the other, the murmur of sleepers. A bronze bolt runs across both mouths. It can only be drawn from this side.",
 "A watchman's oath is cut into the base. 'I shall never give it my name, even if it speaks with the voice of my own child.' The stone is warm.",
 "What was the watchman sworn to do?",{"Bring the herd","Let the voice out","Keep the gate shut"},
 "KEEP. These are a gaoler's orders. The first five signs describe how to wake the prisoner. The last tells the watch what to do if someone tries.",2,28,112,.83,78}
};
static U hue[]={0x81ffda,0xff9a69,0x77dfff,0xc1f677,0xd5a1ff,0xffc265};
static struct {
 float x,y,aimX,aimY,timer,wind,open,shock,debris,rumble,snare;
 int view,fighting,pattern,reply,impact;
} pit;
static int bitCount6(unsigned v){int n=0;for(int j=0;j<6;j++)n+=(v>>j)&1;return n;}
static int caveXP(){return 10*(bitCount6(g.glyphs)+bitCount6(g.bones))+20*bitCount6(g.hoard)+50*bitCount6(g.slain)+30*bitCount6(g.solved);}
static int caveRank(){return 1+caveXP()/100;}
static float landmark(int i,int j){return dist(g.x,g.y,deepSites[i][j][0],deepSites[i][j][1]);}
static void resetDeep(){
 int i=g.zone-34;
 memset(&pit,0,sizeof pit);
 pit.x=deepSites[i][4][0];pit.y=deepSites[i][4][1];pit.timer=.51f;pit.rumble=4;
 if(!g.beastHP&&!(g.slain>>i&1))g.beastHP=below[i].hp;
 else g.beastHP=lo(g.beastHP,below[i].hp);
 if(!g.briefed&&g.zone==34)menu=CAVE_HELP;
}
static void enterDeep(int i,int back){
 dialog=menu=choice=0;g.beastHP=0;
 const int *s=deepSites[i][back?5:0];
 zone(34+i,s[0],s[1]+(back?26:-32),back?2:0);
 sound(back?158:159,.55);
}
static void startDeep(){
 confirmDeep=0;play(1);
 g.watch=g.toll=1;g.mission=3;g.guard=2;g.gear=6;g.potion=2;
 g.owned=1u<<SHORTBOW;g.fit[BOW]=SHORTBOW;
 enterDeep(0,0);
}
static int deepNear(int i){
 float best=78;int closest=-1;
 for(int j=0;j<6;j++){
  if(j==4)continue;
  float r=landmark(i,j);
  if(j==1&&fabsf(g.x-deepSites[i][j][0])<114&&fabsf(g.y-deepSites[i][j][1])<54)r=36;
  if(j==5&&i==5&&fabsf(g.x-600)<210&&fabsf(g.y-356)<56)r=42;
  if(r<best){closest=j;best=r;}
 }
 return closest;
}
static const char *deepGoal(int i){
 unsigned bit=1u<<i;
 if(g.solved&bit)return i==5?"The carved door remains shut.":"Take the northern descent.";
 if(!(g.bones&bit))return "Follow the amber light. Examine the evidence.";
 if(!(g.glyphs&bit))return "Copy the strange marks on the wall.";
 if(!(g.slain&bit))return "Hunt the guardian marked in red.";
 return i==5?"Read the great door.":"Interpret the marks at the descent.";
}
static void deepClick(int x,int y){
 if(menu==DECIPHER&&!pit.reply){
  if(x>=267&&x<885&&y>=342&&y<489){choice=(y-342)/49;key[ACT]=1;}
 }else key[ACT]=1;
}
static void deepInspect(int i,int j){
 unsigned bit=1u<<i;
 if(j==0){
  if(i)enterDeep(i-1,1);
  else{g.beastHP=0;zone(3,401,265,2);sound(158,.4);}
  return;
 }
 if(j==5){
  if(g.solved&bit){
   if(i==5){menu=LAST_DOOR;g.x=600;g.y=358;g.face=0;}
   else enterDeep(i+1,0);
  }else if((g.glyphs&g.bones&g.slain)&bit){
   menu=DECIPHER;choice=pit.reply=0;sound(160,.25);
  }else say((char*)deepGoal(i));
  return;
 }
 if(j==1)g.glyphs|=bit;
 if(j==2)g.bones|=bit;
 if(j==3&&!(g.hoard&bit)){
  g.hoard|=bit;g.gold=lo(9999,g.gold+5+i);g.potion=lo(3,g.potion+1);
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
 }else if(menu==EXAMINE||menu==LAST_DOOR){
  if(ok||cancel){menu=0;sound(18,.12);}
 }else if(menu==DECIPHER){
  if(pit.reply==2){
   if(ok||cancel){menu=0;if(i==5){g.finished=1;menu=LAST_DOOR;sound(162,.59);save(1);}else enterDeep(i+1,0);}
  }else if(cancel)menu=0;
  else if(pit.reply){if(ok)pit.reply=0;}
  else{
   cursor(3);
   if(ok){
    if(choice==below[i].answer){
     pit.reply=2;g.solved|=bit;g.hp=g.maxhp;
     if(i==5){g.finished=1;g.x=600;g.y=358;g.face=0;}
     save(1);sound(160,.47);
    }else{pit.reply=1;sound(158,.49);}
   }
  }
 }
}
static int clearShot(float x,float y,float a,float b){
 int n=(int)(dist(x,y,a,b)/6)+1;
 for(int j=1;j<n;j++)if(solid(x+(a-x)*j/n,y+(b-y)*j/n))return 0;
 return 1;
}
// Breath spreads in a line from the drake. All impact tests use the very
// same centres and radii as the ground indicators, even during a dodge.
static int dangerSpots(int i){return i==5?3:1;}
static float dangerRadius(int i,int j){
 if(i==5)return j?35:47;
 return i==4||(i>=2&&pit.pattern%3==(pit.wind>0?2:0))?65:46;
}
static void dangerPoint(int j,float *x,float *y){
 float d=hi(1,dist(pit.aimX,pit.aimY,pit.x,pit.y));
 *x=pit.aimX+j*55*(pit.aimX-pit.x)/d;
 *y=pit.aimY+j*55*(pit.aimY-pit.y)/d;
}
static void deepFight(int i){
 const Below *m=&below[i];int h=g.beastHP;
 float d=dist(pit.x,pit.y,g.x,g.y);
 int sight=h>0&&d<248&&clearShot(g.x,g.y,pit.x,pit.y);
 int range=i==3?174:218;
 if(sight&&d<range&&!pit.fighting){
  pit.fighting=1;soundAt(152+i,.38,clamp((pit.x-g.x)/205,-.65,.65));
 }
 if(!sight){pit.wind=0;pit.fighting=0;pit.timer=.44;}
 if(key[PARRY]&&blade<=0&&lockout<=0){
  parry=.34+.065*(fitted(GUARDIAN)==BUCKLER)+.08*(fitted(CHARM)==STAR)+.06*sealed(1);
  lockout=.57;sound(13,.2);if(sight)g.face=direction(pit.x-g.x,pit.y-g.y);
 }
 if(key[SHOOT]&&!fitted(BOW))say("Equip a bow in your inventory first.");
 if((key[HIT]||(key[SHOOT]&&fitted(BOW)))&&blade<=0&&post<=0&&stun<=0){
  shooting=key[SHOOT]&&fitted(BOW);
  if(sight)g.face=direction(pit.x-g.x,pit.y-g.y);
  blade=.39;post=shooting?1.26-.1*item(fitted(BOW)).speed:.66-.06*item(fitted(HAND)).speed;
  parry=struck=walking=0;sound(21+(stepid++&1),.36);
 }
 if(blade>0){
  blade-=dt;
  if(blade<.2&&!struck){
   struck=1;
   int id=fitted(shooting?BOW:HAND);
   float reach=shooting?item(id).reach*48:45+item(id).reach*7;
   if(sight&&i==2&&pit.wind>.25){
    say("Burrowed! Wait for it to surface.");notice=.62;
   }else if(sight&&d<=reach){
    int damage=powerOf(id)+(caveRank()-1)/2+(pit.open>.5?2:0);
    hit(pit.x,pit.y);pit.shock=.14;g.beastHP=hi(0,h-damage);
    if(!g.beastHP){
     g.slain|=1u<<i;pit.fighting=0;pit.wind=0;
     sound(39,.31);g.gold=lo(9999,g.gold+4+i);
     say("The way is clear.    +50 XP");save(1);return;
    }
   }else if(shooting)say("No clear shot.");
  }
 }
 if(!pit.fighting||pit.open>0||!h)return;
 if(pit.wind>0){
  pit.wind-=dt;
  if(pit.wind<=0){
   int heavy=(pit.pattern%3==2&&i>=2)||i==4;
   pit.pattern++;pit.timer=1.12f;pit.debris=.29;
   int caught=0;
   for(int j=0;j<dangerSpots(i);j++){
    float a,b;dangerPoint(j,&a,&b);
    caught|=dist(g.x,g.y,a,b)<dangerRadius(i,j)&&inv<=0;
   }
   if(!caught){pit.open=.54;sound(158,.29);}
   else if(parry>0){
    hit(g.x,g.y);pit.open=1.56;pit.timer=.4;say("Turned aside. Strike now!");notice=1.3;
   }else if(!heavy&&down[PARRY]&&fitted(GUARDIAN)){
    sound(13,.36);pit.open=.54;
   }else{
    hit(g.x,g.y);inv=1.22;stun=fitted(COAT)?.08:.21;
    if(i==1||i==3)pit.snare=1.25f;
    g.hp-=heavy&&!fitted(COAT)?2:1;
    if(g.hp<=0){
     g.hp=g.maxhp;enterDeep(i,0);say("You wake on the landing. Your notes are safe.");notice=4;
    }
   }
  }
  return;
 }
 pit.timer-=dt;
 if(d<m->reach&&pit.timer<=0){
  if(i==2)sound(158,.28);
  pit.aimX=g.x;pit.aimY=g.y;pit.wind=m->tell;soundAt(152+i,.25,.18);return;
 }
 if(d>40&&m->speed>0){
  float v=m->speed*dt/d;
  float x=pit.x+(g.x-pit.x)*v,y=pit.y+(g.y-pit.y)*v;
  if(dist(x,y,deepSites[i][4][0],deepSites[i][4][1])<153&&!solid(x,y)){pit.x=x;pit.y=y;}
 }
}
static void deepStep(int i){
 // Source recordings use separate buses for pitched score and location beds.
 int music=i==2||i==4;
 loop(0,music?146+i:0,music?(menu?.18:.31):0);
 loop(1,music?5:146+i,music?0:(menu?.19:i==3?.27:.35));
 voices[4].target=0;
 if(menu==1){pauseInput();return;}
 if(menu==2){packInput();return;}
 if(menu){deepRead(i);return;}
 if(key[TAB]||key[ESC]){pauseOpen(0);return;}
 if(key[PACK]){toPack(0);return;}
 if(key[JOURNAL]){menu=CHART;sound(15,.16);return;}
 fade=hi(0,fade-dt);notice-=dt;headtime-=dt;since+=dt;clockgame+=dt;
 inv-=dt;parry-=dt;post-=dt;lockout-=dt;roll-=dt;stun-=dt;flash-=dt;
 pit.snare-=dt;pit.open-=dt;pit.shock-=dt;pit.debris-=dt;pit.rumble-=dt;
 if(pit.rumble<0){
  pit.rumble=9+rng((int)now)*8;soundAt(i==2||i==0?161:i==5?162:158,.14,sinf(now)*.56);
 }
 if(fade>.39)return;
 if(key[SKIP])drink();
 float x=down[RIGHT]-down[LEFT],y=down[DOWN]-down[UP];
 float s=x&&y?.7071:1;
 walking=0;
 if((x||y)&&blade<=0&&stun<=0){
  float speed=dt*s*(pit.snare>0?.5:1)*(down[DASH]?(fitted(CLOAK)?198:176):111);
  if(pit.fighting&&key[DASH]&&roll<=0){speed+=42*s;pit.snare=0;inv=hi(inv,.29);roll=fitted(CHARM)==JADE?.72:1.04;sound(21,.18);}
  float ox=g.x,oy=g.y;
  g.face=direction(x,y);moveby(x*speed,y*speed);
  float stride=dist(ox,oy,g.x,g.y);
  if(stride>0){
   walking=1;walkTime+=stride/8;walkbeat-=stride;
   if(walkbeat<=0){stepid++;soundAt(79+stepid%4,.41,(stepid&1)?.12:-.12);walkbeat=31;}
  }
 }
 deepFight(i);
 int j=deepNear(i);
 if(key[ACT]&&j>=0&&blade<=0&&fade<=0){
  if(pit.wind>0||(pit.fighting&&dist(g.x,g.y,pit.x,pit.y)<100))say("Break away or finish the fight first.");
  else deepInspect(i,j);
 }
}
