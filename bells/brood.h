// The two otherwise unused bytes at the end of the Build 5 record hold
// the pending sack and its bounty. The old slain mask means first victory.
_Static_assert(offsetof(Save,hunted)==544,"Preserve Chapter II records");
typedef struct {float x,y,wait,wind,u,v,shock,dead;int hp,art;float heading,gait,release,chant;int moving;float arrival;} Minion;
enum {PACK_MAX=5};
static Minion pack[PACK_MAX];
static int levelAt(int i){return 2+2*i;}
static int escortCount(int i){return 1+i/2;}
static int packSize(int i){return PACK_MAX;}
static int guardHP(int i){return 3+i;}
static const char *species[]={"Duraki","Kharu","Oradan","Velkar","Meradu","Sivana","Agorath","Tor","Goblin elite","Hobgoblin","Ember ant","Hob archer"};
static int ally(int i,int j){
 const int retinue[6][PACK_MAX]={{0,1,4,8,2},{2,8,4,1,9},{1,4,10,0,3},{3,5,1,11,2},{9,3,4,5,8},{8,11,5,3,1}};
 return retinue[i][j];
}
static void startPack(int i){
 memset(pack,0,sizeof pack);
 for(int j=0;j<escortCount(i);j++){
  pack[j]=(Minion){.x=(int[]){-63,75,19}[j],.y=(int[]){-98,106,142}[j],
   .wait=1.78f+1.34f*j,.art=ally(i,j),.hp=guardHP(i),.heading=2.25};
 }
}
static int missiles(int art){return art==4||art==5||art==11;}
static int gaitBonus(int art){return (int[]){6,19,-6,0,2,-5,0,0,11,4,17,5}[art];}
static int fieldSize(int art){return (int[]){220,229,192,222,212,214,345,297,230,216,215,212}[art];}
// Fill vacant positions around the guardian. A survivor keeps its wounds and orders.
static void callGuard(int i,float x,float y,int reprise){
 float t=atan2f(y,x);
 int n=0;
 for(int j=0;j<PACK_MAX;j++){
  if(pack[j].hp)continue;
  float angle=t+PI+(j-2)*1.11f;
  pack[j]=(Minion){.x=187*cosf(angle),.y=187*sinf(angle),.art=ally(i,j),.heading=angle+PI,
     .wait=.48f+n*.48f,.hp=guardHP(i),.arrival=.28f+.20f*n};n++;
 }
}
static int spoilsAt(int i){return (int[]){RUBY,BUCKLER,LONGBOW,JADE,PLATE,GLAIVE}[i];}
static void takeSpoils(int i){
 if(g.spoils!=i+1)return;
 int id=spoilsAt(i),duplicate=owns(id),coins=g.bounty+4+i+(duplicate?item(id).cost:0);
 int potion=g.potion<3;
 g.copper=lo(9999,g.copper+coins);g.potion+=potion;
 g.owned|=1u<<id;
 g.spoils=g.bounty=0;
 snprintf(toast,sizeof toast,"+%d copper%s%s%s",coins,potion?"    Cordial":"",duplicate?"":"    ",duplicate?"":item(id).name);
 notice=3.4;sound(39,.34);save(1);
}
