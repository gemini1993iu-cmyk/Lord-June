// Zero in a slot means nothing beyond the original outfit. The three
// old equipment bits keep the court gifts and older saves compatible.
enum {HAND,COAT,BOW,GUARDIAN,CLOAK,CHARM,PROVISION,STORY};
typedef struct {int art,slot,cost,power,speed,reach;const char *name,*story;} Item;
enum {OAK=1,OLDSTEEL,MANTLE,CUSTOM,SCIMITAR,SHORTBOW,MAIL,KITE,RUBY,GREAT,AXE,
      ESTOC,LONGBOW,PLATE,BUCKLER,JADE,GLAIVE,HIDE,STAR,STAFF,CORDIAL,LOGBOOK,HYMN,SEAL,PEAR,CHEESE,GRAPES,APPLE,FISH,GRAIN};
static const Item stock[]={
 {0},
 {2,GUARDIAN,9,1,3,4,"OAK SHIELD","Bound in iron by the royal wheelwright. Hold F to turn aside a light cut."},
 {1,HAND,0,3,3,3,"TEMPERED SWORD","A faithful blade from the old forge. Keep its edge dry."},
 {3,CLOAK,6,1,5,1,"AMBER MANTLE","Silk lined with down. Hold Shift to run faster on the road."},
 {0,HAND},
 {36,HAND,10,3,4,3,"RIVER SABRE","A ferryman's blade with a single curved edge. Quick on the return."},
 {33,BOW,8,2,4,4,"YEW BOW","Bend the knee and shoot with B when the foe's guard is broken."},
 {37,COAT,11,1,4,3,"RING MAIL","A thousand rivets. A heavy blow costs only one heart."},
 {40,GUARDIAN,12,2,2,5,"KITE SHIELD","Hold F against a light cut. The deep rim gives time for a second stroke."},
 {48,CHARM,7,1,3,2,"EMBER RUBY","A coal from the first forge. Adds one damage to close strikes."},
 {45,HAND,16,4,2,5,"GREAT SWORD","The sword of the eastern host. Its long reach rewards a patient hand."},
 {42,HAND,7,3,5,2,"BOARDING AXE","Favoured by the bargemen of Aster. Short reach and a swift recovery."},
 {44,HAND,12,3,5,3,"THORN RAPIER","Made to slip between the rings of a hauberk. A swift counter."},
 {34,BOW,13,3,2,5,"ASH LONGBOW","Press B during an opening. A slow draw carries across the clearing."},
 {38,COAT,17,2,2,4,"SUN PLATE","Turns a heavy blow into a light one and shortens the stagger."},
 {41,GUARDIAN,8,1,5,2,"SUN BUCKLER","Hold F to block cuts. Its light rim extends the timing of a parry."},
 {50,CHARM,5,1,5,2,"JADE LEAF","Carved by a shepherd. The wearer recovers sooner after a roll."},
 {43,HAND,14,4,1,6,"MILITIA GLAIVE","A pruning hook remade for the village watch. The longest reach."},
 {39,COAT,6,1,5,2,"TANNED HIDE","Stiff leather at the shoulder shortens the stagger from a blow."},
 {51,CHARM,9,1,4,3,"FROST STAR","A glass star from the high passes. Widens the moment to parry."},
 {7,HAND,0,2,3,3,"ASH STAFF","From the old ash beside the chapel. Ready whenever a weapon is stowed."},
 {0,PROVISION,4,2,0,0,"RED CORDIAL","A draught of dog rose and honey. Drink to mend wounds."},
 {71,STORY,0,0,0,0,"FIELD JOURNAL","June's own account of the road. Choose Journal in the pause menu to read your tasks."},
 {67,STORY,0,0,0,0,"CHAPEL AIR","A tune remembered by ear. Press P by the chapel organ to play it again."},
 {54,STORY,0,0,0,0,"KING'S WRIT","The king sends you to Mondu. Seek Kirodu and learn what became of the cattle."},
 {56,PROVISION,1,1,0,0,"ORCHARD PEAR","A juicy pear from the north market in Aster. Restores one health."},
 {57,PROVISION,2,2,0,0,"CAVE CHEESE","A wedge of sharp cheese from the castle kitchen. Restores two health."},
 {58,PROVISION,1,1,0,0,"BLACK GRAPES","A small bunch from Mondu's vineyard. Restores one health."},
 {72,PROVISION,1,0,0,0,"APPLE SLICES","A treat for a horse, cow, ewe or pig. Approach the animal and press E."},
 {73,PROVISION,1,0,0,0,"COOKED FISH","Boned and wrapped in a leaf for the hound or cat. Press E beside them."},
 {74,PROVISION,1,0,0,0,"GRAIN","Scatter a pinch for the hens or wild birds. Press E beside them."}
};
static const int capital[]={SCIMITAR,SHORTBOW,MAIL,KITE,RUBY,GREAT,AXE,OAK,STAR};
static const int village[]={ESTOC,LONGBOW,PLATE,BUCKLER,JADE,GLAIVE,HIDE};
static const char *forms[]={"Sword","Hammer","Axe"},*ores[]={"Iron","Steel","Sun ore"},*marks[]={"Flame","Gale","Tide"};
static Item customItem(int pattern){
 static char name[48];
 int form=pattern%3,ore=pattern/3%3,mark=pattern/9;
 sprintf(name,"%s %s",ores[ore],forms[form]);
 return (Item){(int[]){59,35,46,62,60,61,64,47,42}[ore*3+form],HAND,18+ore*7+form*2,
   3+(form==1)+(ore==2)+(mark==0),3+(form==2)-(form==1)+(mark==1)*2+(ore==1),
   3+(form==0)+(mark==2)*2,name,(const char*[]){"Flame adds one damage. The smith cuts a coal-red groove into the haft.","Gale hastens recovery. Fine wire winds about a lighter grip.","Tide adds reach. A longer haft bears a curling silver wave."}[mark]};
}
static Item item(int id){return id==CUSTOM?customItem(g.pattern):stock[id];}
static int bitFor(int id){return id==OAK?4:id==OLDSTEEL?2:id==MANTLE?8:0;}
static int owns(int id){
 if(id<=0||id>=(int)countof(stock))return 0;
 switch(id){
 case APPLE:case FISH:case GRAIN:return g.feed[id-APPLE]>0;
 case PEAR:case CHEESE:case GRAPES:return g.snacks[id-PEAR]>0;
 case STAFF:case LOGBOOK:return 1;
 case CORDIAL:return g.potion>0;
 case HYMN:return g.notes>0;
 case SEAL:return g.mission>0;
 default:return !!((g.gear|g.stowed)&bitFor(id))||!!(g.owned&(1u<<id));
 }
}
static int fitted(int slot){
 if(slot==HAND)return g.gear&2?OLDSTEEL:g.fit[HAND]?g.fit[HAND]:STAFF;
 if(slot==GUARDIAN&&g.gear&4)return OAK;
 if(slot==CLOAK&&g.gear&8)return MANTLE;
 return g.fit[slot];
}
static int readyItem(int id){return id>0&&id<countof(stock)&&stock[id].slot<6&&fitted(stock[id].slot)==id;}
static void equipItem(int id){
 if(!owns(id)||stock[id].slot>=6)return;
 int slot=stock[id].slot,old=fitted(slot);
 g.gear&=~bitFor(old);g.stowed|=bitFor(old);g.fit[slot]=0;
 if(old==id||id==STAFF)return;
 if(bitFor(id)){g.gear|=bitFor(id);g.stowed&=~bitFor(id);}
 else g.fit[slot]=id;
}
// Story awards must respect an explicitly stowed shield and a paid upgrade.
static void grantKit(int id,int wear){
 int bit=bitFor(id),slot=stock[id].slot;
 if(owns(id))return;
 if(bit)g.stowed|=bit;else g.owned|=1u<<id;
 if(wear||!fitted(slot)||(slot==HAND&&fitted(slot)==STAFF))equipItem(id);
}
static int powerOf(int id){return item(id).power+!!(g.runes&(1u<<id))+(stock[id].slot==HAND&&fitted(CHARM)==RUBY);}
static int heldArt(){return item(fitted(HAND)).art;}
static int shieldArt(){int i=fitted(GUARDIAN);return i?stock[i].art:-1;}

static int shooting;
enum {EDGES,HAFTS,ARCHERY,WARD};
static const char *schoolName[]={"Blades","Hafts","Archery","Guard"};
static int school(int id){
 if(stock[id].slot==BOW)return ARCHERY;
 if(stock[id].slot==GUARDIAN)return WARD;
 if(id==STAFF||id==AXE||id==GLAIVE||(id==CUSTOM&&g.pattern%3))return HAFTS;
 return EDGES;
}
static void trainOnce(Save *s){
 if(s->practice[EDGES]<8)s->practice[EDGES]=8;
 if(s->practice[WARD]<8)s->practice[WARD]=8;
}
static int gradeOf(int k){
 int v=g.practice[k];return (v>=8)+(v>=26)+(v>=54);
}
static int nextGrade(int k){return (int[]){8,26,54,54}[gradeOf(k)];}
static float recovery(int id){return 1-.03f*gradeOf(school(id));}
static float wardBonus(void){return gradeOf(WARD)*.009f;}
static int attackPower(int id){return lo(6,powerOf(id));}
static int fieldArm,fieldPower;

